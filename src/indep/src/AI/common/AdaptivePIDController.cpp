#include "../AdaptivePIDController.h"
#include "../../misc/Timer.hpp"
#include <cmath>


AdaptivePIDControllerBase::AdaptivePIDControllerBase(eAdaptationRule adaptation_rule, float coefficient_derivative_window)
    : ModelErrorDerivative(coefficient_derivative_window, 45.0f)
{
    AdaptationRule = adaptation_rule;
    TimeSlice = 0.2f;
    Alpha = 1.0f;
    for (int i = 0; i < NUM_PID_TERMS; ++i) {
        pCoefficientDerivative[i] = new AverageWindow(coefficient_derivative_window, 45.0f);
        CoefficientClamp[i][0] = 0.0f;
        CoefficientClamp[i][1] = 1.0f;
        TermClamp[i][0] = -99999.0f;
        TermClamp[i][1] = 99999.0f;
        TuningThreshold[i] = 0.01f;
        AdaptationGain[i] = 0.00005f;
        Coefficient[i] = 0.0f;
    }
    ModelError = 0.0f;
}


AdaptivePIDControllerBase::~AdaptivePIDControllerBase()
{
    for (int i = 0; i < NUM_PID_TERMS; ++i)
        delete pCoefficientDerivative[i];
}


AdaptivePIDControllerSimple::AdaptivePIDControllerSimple(eAdaptationRule adaptation_rule, float coefficient_derivative_window, int integral_history, int derivative_history)
    : AdaptivePIDControllerBase(adaptation_rule, coefficient_derivative_window),
      PIDController(integral_history, derivative_history, 30.0f)
{

}



float AdaptivePIDControllerSimple::GetTerm(ePIDTerm term)
{
    float term_value=0.0f;
    switch (term) {
    case eP_TERM: term_value=PIDController.GetError(); break;
    case eI_TERM: term_value=PIDController.GetErrorIntegral(); break;
    case eD_TERM: term_value=PIDController.GetErrorDerivative(); break;
    }
    return term_value;
}


float AdaptivePIDControllerBase::GetOutput()
{
    float pCoefficient = GetCoefficient(eP_TERM);
    float pTerm = GetClampedTerm(eP_TERM);
    float iCoefficient = GetCoefficient(eI_TERM);
    float iTerm = GetClampedTerm(eI_TERM);
    float dCoefficient = GetCoefficient(eD_TERM);
    float dTerm = GetClampedTerm(eD_TERM);
    return (dTerm * dCoefficient + iTerm * iCoefficient) + pTerm * pCoefficient;
}


float AdaptivePIDControllerBase::GetSensitivityDerivative(float coefficient_derivative)
{
    float model_error_derivative = ModelErrorDerivative.GetValue();
    if (!(std::fabs(coefficient_derivative) <= 1.0e-9f)) {
        float result = model_error_derivative / coefficient_derivative;
        if (!(result > -1000.0f))
            return -1000.0f;
        if (1000.0f < result)
            result = 1000.0f;
        return result;
    }
    if (!(std::fabs(model_error_derivative) <= 0.001f)) return model_error_derivative > 0.0f ? 1.0f : -1.0f;
    return 0.0f;
}


float AdaptivePIDControllerBase::Sign(float v)
{
    if (v == 0.0f)
        return 0.0f;
    return v > 0.0f ? 1.0f : -1.0f;
}


float AdaptivePIDControllerBase::GetNewCoefficientDerivative(ePIDTerm term, float model_error, float desired_process_value)
{
    float gain = AdaptationGain[term];
    float sensitivity = GetSensitivityDerivative(term);
    switch (AdaptationRule) {
    case eMIT_RULE:
        return -(sensitivity * gain * model_error);
    case eNORMALIZED_MIT_RULE:
        return -(sensitivity * gain * model_error) / (sensitivity * sensitivity + Alpha);
    case eSIGN_ERROR_RULE:
        return -(Sign(model_error) * sensitivity * gain);
    case eSIGN_DATA_RULE:
        return -(Sign(sensitivity) * gain * model_error);
    case eSIGN_SIGN_RULE: {
        float signSensitivity = Sign(sensitivity);
        return -(Sign(model_error) * signSensitivity * gain);
    }
    case eLYAPUNOV_RULE:
        return -(gain * model_error * desired_process_value);
    default:
        return 0.0f;
    }
}


#pragma inline_depth(0)
void AdaptivePIDControllerBase::UpdateBase(float model_error, float timestep, float desired_process_value)
{
    float phase = (static_cast<float>(WorldTimer.GetPackedTime()) / TimeSlice) * 0.00025f;
    ePIDTerm term = static_cast<ePIDTerm>(static_cast<int>(phase) % NUM_PID_TERMS);
    float coefficient_derivative = 0.0f;
    if (std::fabs(GetTerm(term)) >= TuningThreshold[term]) {
        coefficient_derivative = GetNewCoefficientDerivative(term, model_error, desired_process_value);
        float value = coefficient_derivative * timestep + Coefficient[term];
        if (!(value > CoefficientClamp[term][0]))
            value = CoefficientClamp[term][0];
        if (CoefficientClamp[term][1] < value)
            value = CoefficientClamp[term][1];
        Coefficient[term] = value;
    }
    float time_now = WorldTimer.GetSeconds();
    pCoefficientDerivative[term]->Record(coefficient_derivative, time_now);
    for (int i = 0; i < NUM_PID_TERMS; ++i)
        if (i != term)
            pCoefficientDerivative[i]->Record(0.0f, time_now);
    float denominator = timestep > 0.001f ? timestep : 0.001f;
    ModelErrorDerivative.Record((model_error - ModelError) / denominator, time_now);
    ModelError = model_error;
}
#pragma inline_depth()


void AdaptivePIDControllerSimple::Update(float desired_process_value, float actual_process_value, float model_behaviour_value, float timestep, eRecordingInstruction recording_instruction)
{
    float error = actual_process_value - desired_process_value;
    bool zeroIntegral = recording_instruction == eINSTRUCTION_IGNORE_INTEGRAL_TERM ||
                        recording_instruction == eINSTRUCTION_IGNORE_INTEGRAL_AND_DERIVATIVE_TERMS;
    bool zeroDerivative = recording_instruction == eINSTRUCTION_IGNORE_DERIVATIVE_TERM ||
                          recording_instruction == eINSTRUCTION_IGNORE_INTEGRAL_AND_DERIVATIVE_TERMS;
    PIDController.Record(error, timestep, zeroDerivative, zeroIntegral);
    UpdateBase(PIDController.GetErrorDerivative() - model_behaviour_value, timestep, desired_process_value);
}


void AdaptivePIDControllerComplicated::Update(float model_behaviour_value, float actual_behaviour_value, float timestep, float desired_process_value)
{
    UpdateBase(actual_behaviour_value - model_behaviour_value, timestep, desired_process_value);
}
