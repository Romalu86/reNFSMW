#pragma once
#include "../Misc/Table.hpp"
#include <cstddef>
enum eAdaptationRule { eMIT_RULE=0, eNORMALIZED_MIT_RULE=1, eSIGN_ERROR_RULE=2,
    eSIGN_DATA_RULE=3, eSIGN_SIGN_RULE=4, eLYAPUNOV_RULE=5, NUM_ADAPTATION_RULES=6 };
enum ePIDTerm { eP_TERM=0, eI_TERM=1, eD_TERM=2, NUM_PID_TERMS=3 };
enum eRecordingInstruction { eINSTRUCTION_NONE=0, eINSTRUCTION_IGNORE_DERIVATIVE_TERM=1,
    eINSTRUCTION_IGNORE_INTEGRAL_TERM=2, eINSTRUCTION_IGNORE_INTEGRAL_AND_DERIVATIVE_TERMS=3,
    NUM_RECORDING_INSTRUCTIONS=4 };
class AdaptivePIDControllerBase {
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
    AdaptivePIDControllerBase(eAdaptationRule adaptation_rule, float coefficient_derivative_window);
    virtual ~AdaptivePIDControllerBase();
    void ForceCoefficient(ePIDTerm term, float new_coefficient);
    float GetCoefficient(ePIDTerm term);
    virtual float GetTerm(ePIDTerm term)=0;
    float GetClampedTerm(ePIDTerm term);
    float GetOutput();
    void SetTimeSlice(float timeslice);
    void SetCoefficientClamp(ePIDTerm term, float min_value, float max_value);
    void SetTermClamp(ePIDTerm term, float min_value, float max_value);
    void SetTuningThreshold(ePIDTerm term, float min_value);
    void SetAdaptationGain(ePIDTerm term, float adaptation_gain);
    void SetAlpha(float alpha);
protected:
    float TermClamp[NUM_PID_TERMS][2];
    void UpdateBase(float model_error, float timestep, float desired_process_value);
private:
    float GetSensitivityDerivative(ePIDTerm term);
    float GetSensitivityDerivative(float coefficient_derivative);
    float GetNewCoefficientDerivative(ePIDTerm term, float model_error, float desired_process_value);
    float Sign(float value);
    eAdaptationRule AdaptationRule;
    float TimeSlice;
    float CoefficientClamp[NUM_PID_TERMS][2];
    float TuningThreshold[NUM_PID_TERMS];
    float AdaptationGain[NUM_PID_TERMS];
    float Alpha;
    float Coefficient[NUM_PID_TERMS];
    AverageWindow* pCoefficientDerivative[NUM_PID_TERMS];
    float ModelError;
    AverageWindow ModelErrorDerivative;
};
class AdaptivePIDControllerSimple : public AdaptivePIDControllerBase {
public:
    AdaptivePIDControllerSimple(eAdaptationRule adaptation_rule, float coefficient_derivative_window,
        int integral_history, int derivative_history);
    virtual ~AdaptivePIDControllerSimple();
    void Update(float desired_process_value, float actual_process_value, float model_behaviour_value,
        float timestep, eRecordingInstruction recording_instruction);
    virtual float GetTerm(ePIDTerm term);
private:
    PidError PIDController;
};
class AdaptivePIDControllerComplicated : public AdaptivePIDControllerBase {
public:
    AdaptivePIDControllerComplicated(eAdaptationRule adaptation_rule, float coefficient_derivative_window);
    virtual ~AdaptivePIDControllerComplicated();
    void Update(float model_behaviour_value, float actual_behaviour_value, float timestep, float desired_process_value);
    void SetTerm(ePIDTerm term, float value);
    virtual float GetTerm(ePIDTerm term);
private:
    float CurrentTermValue[3];
};

inline AdaptivePIDControllerSimple::~AdaptivePIDControllerSimple()
{

}

inline AdaptivePIDControllerComplicated::~AdaptivePIDControllerComplicated()
{

}

inline float AdaptivePIDControllerComplicated::GetTerm(ePIDTerm term)
{
    return CurrentTermValue[term];
}

inline void AdaptivePIDControllerBase::ForceCoefficient(ePIDTerm term, float new_coefficient)
{
    Coefficient[term] = new_coefficient;
}

inline float AdaptivePIDControllerBase::GetCoefficient(ePIDTerm term)
{
    return Coefficient[term];
}

inline float AdaptivePIDControllerBase::GetClampedTerm(ePIDTerm term)
{
    float minimum = TermClamp[term][0];
    float maximum = TermClamp[term][1];
    float value = GetTerm(term);
    if (!(value > minimum))
        value = minimum;
    if (maximum < value)
        value = maximum;
    return value;
}

inline void AdaptivePIDControllerBase::SetTimeSlice(float timeslice)
{
    TimeSlice = timeslice;
}

inline void AdaptivePIDControllerBase::SetCoefficientClamp(ePIDTerm term, float min_value, float max_value)
{
    CoefficientClamp[term][0] = min_value;
    CoefficientClamp[term][1] = max_value;
}

inline void AdaptivePIDControllerBase::SetTuningThreshold(ePIDTerm term, float min_value)
{
    TuningThreshold[term] = min_value;
}

inline void AdaptivePIDControllerBase::SetAdaptationGain(ePIDTerm term, float adaptation_gain)
{
    AdaptationGain[term] = adaptation_gain;
}

inline float AdaptivePIDControllerBase::GetSensitivityDerivative(ePIDTerm term)
{
    return GetSensitivityDerivative(pCoefficientDerivative[term]->GetValue());
}

inline void* AdaptivePIDControllerBase::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

inline void AdaptivePIDControllerBase::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

inline void AdaptivePIDControllerComplicated::SetTerm(ePIDTerm term, float value)
{
    CurrentTermValue[term] = value;
}

inline AdaptivePIDControllerComplicated::AdaptivePIDControllerComplicated(eAdaptationRule adaptation_rule, float coefficient_derivative_window)
    : AdaptivePIDControllerBase(adaptation_rule, coefficient_derivative_window)
{
    for (int i = 0; i < NUM_PID_TERMS; ++i)
        CurrentTermValue[i] = 0.0f;
}
