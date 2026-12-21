#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../generated/attribsys/classes/visuallook.h"

class eView;
class VisualLookEffect;
class VisualLookEffectTarget;

// Original named PC layout plus the native trailing word at1E8.

class IVisualTreatment
{
public:
    enum eVisualLookState { HEAT_LOOK, COPCAM_LOOK, FE_LOOK };
    static IVisualTreatment* Get();
    void SetState(eVisualLookState state) { State = state; }
    void Update(eView* view);
    void SetPursuitBreakerTarget(float blendTarget);
    void SetNosEngaged(bool isNosEngaged);
    void SetDesaturationTarget(float setTarget) { DesaturationTarget = setTarget; }
    void SetColourBloomIntensityTarget(float setTarget) { ColourBloomIntensityTarget = setTarget; }
    float GetRadialBlur();
    float GetNosRadialBlur() const;
    float GetPursuitBreakerBlend();
    void TriggerPulse(float length);
    void Reset();
    void PrintValues();
protected:
    IVisualTreatment();
    ~IVisualTreatment();
    void UpdateVisualLook();
    void UpdateHeat(eView* view, float targetHeat);
    void PcTriggerHeatTransition();
    void PcUpdateHeat(eView* view, float targetHeat, bool isBeingPursued);
    void BlendVisualLookAttribute(bMatrix4& result,float defaultUves,float uves,
        const UMath::Matrix4& (Attrib::Gen::visuallook::*funcPtr)() const);
    void BlendVisualLookAttribute(float& result,float defaultUves,float uves,
        const float& (Attrib::Gen::visuallook::*funcPtr)() const);
    void BlendVisualLookAttribute(bVector4& result,float defaultUves,float uves,
        const UMath::Vector4& (Attrib::Gen::visuallook::*funcPtr)() const);
    void BlendVisualLookAttribute(bVector4& result,float defaultUves,float uves,
        const UMath::Vector4& (Attrib::Gen::visuallook::*funcPtr)() const,bVector4& value);

    eVisualLookState State;
    __declspec(align(16)) bMatrix4 BlackBloomCurve;
    bMatrix4 ColourBloomCurve;
    float BlackBloomIntensity, ColourBloomIntensity, Desaturation, CombinedBrightness;
    bVector4 ColourBloomTint;
    bMatrix4 DetailMapCurve;
    bVector4 vCurveCoeffs0, vCurveCoeffs1, vCurveCoeffs2, vCurveCoeffs3;
    bVector4 vCoeffs0, vCoeffs1, vCoeffs2, vCoeffs3;
    float DetailMapIntensity, PulseBrightness, RadialBlur, PursuitBreakerBlend, NosRadialBlurAmount;
    Attrib::Gen::visuallook MiddayVisualLook;
    // The PC constructor has no SunsetVisualLook subobject.
    Attrib::Gen::visuallook UvesVisualLook, CopCamVisualLook;
    VisualLookEffect *UvesPulse, *UvesRadialBlur, *UvesTransition, *CameraFlash;
    VisualLookEffectTarget *PursuitBreaker, *NosRadialBlur;
    float CurrentTarget, DesaturationTarget, ColourBloomIntensityTarget, HeatMeter;
    int LastPursuitState;
};
struct TextureInfo;
class GraphicsEffect;
class IVisualTreatmentPlat : public IVisualTreatment
{
public:
    IVisualTreatmentPlat();
    void RenderVisualLook(bool finish);
private:
    friend void __fastcall BindVisualTreatmentParameters(IVisualTreatmentPlat*);
    void ApplyVisualTreatmentParameters(GraphicsEffect*);
    void UpdateVisualLookTexture();
    TextureInfo* vignette;
    enum ParameterIndex
    {
        blackBloomHandle = 2,
        colourBloomHandle = 3,
        tintHandle = 4,
        desaturationHandle = 5,
        detailHandle = 7,
        brightnessHandle = 8,
        radialBlurHandle = 9,
        vignetteHandle = 10,
        offsetHandle = 11,
        blackBloomFirst = 12,
        blackBloomSecond = 13,
        desaturationFirst = 14,
        desaturationSecond = 15
    };
    const char* parameterHandles[desaturationSecond + 1];
};
static_assert(sizeof(IVisualTreatmentPlat) == 576, "Visual treatment allocation");
extern IVisualTreatmentPlat* pVisualTreatmentPlat;
float GetValueFromSpline(float value,bMatrix4* curve);
void SetMiddleGrayValue(float value);
void OpenVisualTreatment();
void CloseVisualTreatment();
