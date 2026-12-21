#include "VisualTreatment.h"
#include "../generated/attribsys/classes/visuallookeffect.h"
#include "../misc/Timer.hpp"
#include "../interfaces/simactivities/INIS.h"
#include "../interfaces/simactivities/IGameState.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IAI.h"
#include "../interfaces/simables/Iengine.h"
#include "../ecstasy/Ecstasy.hpp"
#include <cstring>
#include <new>
#include "../../bware/inc/bware.hpp"

// Actual PC byte911054; its original name and wider producer role are unproved.
extern bool gCinematicMomementCamera;

float GetValueFromSpline(float value,bMatrix4* curve)
{
    const float tm1 = 1.0f - value;
    float middle = tm1 * curve->v1.y + value * curve->v2.y;
    middle *= tm1;
    middle *= value;
    middle *= 3.0f;
    middle += curve->v0.y * (tm1 * (tm1 * tm1));
    return middle + curve->v3.y * (value * (value * value));
}

void SetMiddleGrayValue(float)
{
}

// These two original classes are local to VisualTreatment.cpp in PS2 debug.
class VisualLookEffect
{
    friend class IVisualTreatment;
public:
    // PC0073DB10. PC bool fields are single bytes at0C/0D/0E.
    VisualLookEffect(Attrib::Gen::visuallookeffect* attribEffect)
        : AttribEffect(attribEffect),StartTime(0.0f),PulseLength(0.0f)
    {
        StopIfHeatFalls = true;
        StopAfterLength = false;
        UseWorldTime = true;
    }
    float Update(float heatMeter)
    {
        if (IsActive()) return UpdateActive(heatMeter);
        return 0.0f;
    }
    // PC0073DB30.
    void Reset() { StartTime = 0.0f; PulseLength = 0.0f; }
    // PC0073DB40.
    void Trigger(float length,bool useWorldTime,bool stopIfHeatFalls,bool stopAfterLength)
    {
        if (length == 0.0f)
        {
            length = AttribEffect->length();
            if (length == 0.0f) return;
        }
        StartTime = useWorldTime ? WorldTimer.GetSeconds() : RealTimer.GetSeconds();
        UseWorldTime = useWorldTime;
        PulseLength = length;
        StopIfHeatFalls = stopIfHeatFalls;
        StopAfterLength = stopAfterLength;
    }
    // PC0073DBB0.
    Attrib::Gen::visuallookeffect* GetAttrib() { return AttribEffect; }
protected:
    // PC0073DBC0.
    bool IsActive() { return StartTime != 0.0f; }
    // PC0073DBE0.
    float UpdateActive(float heatMeter)
    {
        const double secondsElapsed = static_cast<double>(UseWorldTime ? WorldTimer.GetSeconds() : RealTimer.GetSeconds()) - StartTime;
        if (StopIfHeatFalls && heatMeter < AttribEffect->heattrigger()) StartTime = 0.0f;
        if (StopAfterLength && secondsElapsed >= PulseLength) StartTime = 0.0f;
        bMatrix4* curve = reinterpret_cast<bMatrix4*>(const_cast<UMath::Matrix4*>(&AttribEffect->graph()));
        if (secondsElapsed <= 0.0f) return AttribEffect->magnitude() * curve->v0.y;
        if (secondsElapsed >= PulseLength) return AttribEffect->magnitude() * curve->v3.y;
        return GetValueFromSpline(static_cast<float>(secondsElapsed / PulseLength),curve) * AttribEffect->magnitude();
    }
    Attrib::Gen::visuallookeffect* AttribEffect;
    float StartTime, PulseLength;
    bool UseWorldTime, StopIfHeatFalls, StopAfterLength;
};

class VisualLookEffectTarget
{
    friend class IVisualTreatment;
public:
    // PC0073DC80.
    VisualLookEffectTarget(Attrib::Gen::visuallookeffect* attribEffect) : AttribEffect(attribEffect)
    {
        Target = 0.0f;
        Current = 0.0f;
        StartWorldTime = 0.0f;
    }
    // PC0073DCA0.
    void Reset() { Target = 0.0f; Current = 0.0f; StartWorldTime = 0.0f; }
    // PC0073DCB0.
    float Update()
    {
        if (StartWorldTime != 0.0f)
        {
            const float secondsElapsed = WorldTimeSeconds - StartWorldTime;
            if (secondsElapsed > AttribEffect->length())
            {
                Current = Target;
                StartWorldTime = 0.0f;
            }
            else if (secondsElapsed >= 0.0f)
            {
                float value = secondsElapsed / AttribEffect->length();
                bMatrix4* curve = reinterpret_cast<bMatrix4*>(const_cast<UMath::Matrix4*>(&AttribEffect->graph()));
                if (Current > Target) value = 1.0f - value;
                Current = GetValueFromSpline(value,curve);
            }
        }
        return Current;
    }
    // PC0073DD40.
    void SetTarget(float target)
    {
        if (Target == target) return;
        Target = target;
        StartWorldTime = WorldTimeSeconds;
    }
    // PC0073DD70.
    void SetCurrent(float value) { Current = value; Target = value; StartWorldTime = 0.0f; }
    // PC0073DD90.
    Attrib::Gen::visuallookeffect* GetAttrib() { return AttribEffect; }
private:
    Attrib::Gen::visuallookeffect* AttribEffect;
    float StartWorldTime, Current, Target;
};
static_assert(sizeof(VisualLookEffect) == 16,"PC VisualLookEffect");
static_assert(sizeof(VisualLookEffectTarget) == 16,"PC VisualLookEffectTarget");

// R26: complete PC cleanup. The three generated attributes are destroyed
// automatically in reverse member order after the six owned effects.
IVisualTreatment::~IVisualTreatment()
{
    delete UvesPulse;
    delete UvesRadialBlur;
    delete UvesTransition;
    delete NosRadialBlur;
    delete CameraFlash;
    delete PursuitBreaker;
}

void IVisualTreatment::BlendVisualLookAttribute(bMatrix4& result,float defaultUves,float uves,
    const UMath::Matrix4& (Attrib::Gen::visuallook::*funcPtr)() const)
{
    std::memset(&result,0,sizeof(result));
    if (defaultUves != 0.0f)
        PcAccumulateMatrixXY(&result,reinterpret_cast<const bMatrix4*>(&(MiddayVisualLook.*funcPtr)()),defaultUves);
    if (uves != 0.0f)
        PcAccumulateMatrixXY(&result,reinterpret_cast<const bMatrix4*>(&(UvesVisualLook.*funcPtr)()),uves);
}

void IVisualTreatment::UpdateVisualLook()
{
    Attrib::Gen::visuallook* currVisualLook = 0;
    if (State == COPCAM_LOOK)
    {
        currVisualLook = &CopCamVisualLook;
        PulseBrightness = 0.0f;
        RadialBlur = 0.0f;
    }
    else if (State == FE_LOOK)
    {
        currVisualLook = &MiddayVisualLook;
        PursuitBreakerBlend = 0.0f;
        PulseBrightness = 0.0f;
        RadialBlur = 0.0f;
    }
    PcCopyMatrix4(&BlackBloomCurve,reinterpret_cast<const bMatrix4*>(&currVisualLook->BlackBloomCurve()));
    PcCopyMatrix4(&ColourBloomCurve,reinterpret_cast<const bMatrix4*>(&currVisualLook->ColourBloomCurve()));
    PcCopyMatrix4(&DetailMapCurve,reinterpret_cast<const bMatrix4*>(&currVisualLook->DetailMapCurve()));
    bVector4& dest=ColourBloomTint;
    const UMath::Vector4& tint = currVisualLook->ColourBloomTint();
    const float tint_x = tint.x;
    const float tint_y = tint.y;
    const float tint_z = tint.z;
    const float tint_w = tint.w;
    dest.x = tint_x;
    dest.y = tint_y;
    dest.z = tint_z;
    dest.w = tint_w;
    BlackBloomIntensity = currVisualLook->BlackBloomIntensity();
    ColourBloomIntensity = currVisualLook->ColourBloomIntensity();
    Desaturation = currVisualLook->Desaturation();
    DetailMapIntensity = currVisualLook->DetailMapIntensity();
}

// R26: actual PC-only transition boundary at73E3E0. The repeated first length
// read is retained by passing the fetched value to the original Trigger method.
void IVisualTreatment::PcTriggerHeatTransition()
{
    UvesTransition->Trigger(UvesTransition->GetAttrib()->length(),true,true,false);
    UvesRadialBlur->Trigger(0.0f,true,true,false);
    UvesPulse->Trigger(0.0f,false,true,false);
}

// PC 0074BEC0..0074BEFA and 0074BF3B..0074BF73. Local name for the
// inlined two-stage comparison, with unordered inputs falling back to zero.
static __forceinline float ClampBlur(float value,float maximum)
{
    const float lowerBounded = value > 0.0f ? value : 0.0f;
    return maximum < lowerBounded ? maximum : lowerBounded;
}

// Native74BC20 takes a third bool argument absent from the PS2 declaration.
void IVisualTreatment::PcUpdateHeat(eView* view ,float targetHeat,bool isBeingPursued)
{
    targetHeat = static_cast<float>(static_cast<int>(static_cast<long long>(targetHeat)));
    if (INIS::Exists())
    {
        LastPursuitState = -1;
        CurrentTarget = -1.0f;
        UvesPulse->Reset();
        UvesTransition->Reset();
    }
    if ((targetHeat > CurrentTarget && CurrentTarget != -1.0f)
        || (LastPursuitState == 0 && isBeingPursued))
        PcTriggerHeatTransition();
    CurrentTarget = targetHeat;
    LastPursuitState = static_cast<unsigned char>(isBeingPursued);

    const float uves = UvesTransition->Update(targetHeat);
    const float defaultUves = 1.0f - uves;
    BlendVisualLookAttribute(BlackBloomCurve,defaultUves,uves,&Attrib::Gen::visuallook::BlackBloomCurve);
    BlendVisualLookAttribute(ColourBloomCurve,defaultUves,uves,&Attrib::Gen::visuallook::ColourBloomCurve);
    BlendVisualLookAttribute(BlackBloomIntensity,defaultUves,uves,&Attrib::Gen::visuallook::BlackBloomIntensity);
    BlendVisualLookAttribute(ColourBloomIntensity,defaultUves,uves,&Attrib::Gen::visuallook::ColourBloomIntensity);
    BlendVisualLookAttribute(ColourBloomTint,defaultUves,uves,&Attrib::Gen::visuallook::ColourBloomTint);
    BlendVisualLookAttribute(Desaturation,defaultUves,uves,&Attrib::Gen::visuallook::Desaturation);
    BlendVisualLookAttribute(DetailMapCurve,defaultUves,uves,&Attrib::Gen::visuallook::DetailMapCurve);
    BlendVisualLookAttribute(DetailMapIntensity,defaultUves,uves,&Attrib::Gen::visuallook::DetailMapIntensity);

    PulseBrightness = UvesPulse->Update(CurrentTarget);
    PulseBrightness += CameraFlash->Update(CurrentTarget);
    const float uvesBlur = UvesRadialBlur->Update(CurrentTarget);
    PursuitBreakerBlend = PursuitBreaker->Update();
    const float nosBlurBlend = NosRadialBlur->Update();
    // PC 0074BE81 and 0074BE8F. Round each result to a float before
    // choosing the maximum; the NOS member is written after its local.
    volatile float pursuitBreakerBlur = 0.0f;
    volatile float nosBlur = 0.0f;
    if (PursuitBreakerBlend > 0.0f)
    {
        pursuitBreakerBlur = ClampBlur(PursuitBreakerBlend * PursuitBreaker->GetAttrib()->radialblur_scale(), 1.0f);
    }
    NosRadialBlurAmount = 0.0f;
    if (nosBlurBlend > 0.0f)
    {
        const float scaledNos = ClampBlur(nosBlurBlend * NosRadialBlur->GetAttrib()->radialblur_scale(), 2.0f);
        nosBlur = scaledNos;
        NosRadialBlurAmount = scaledNos;
    }
    const float strongerBlur = nosBlur > pursuitBreakerBlur ? nosBlur : pursuitBreakerBlur;
    RadialBlur = uvesBlur > strongerBlur ? uvesBlur : strongerBlur;
    if (DesaturationTarget >= 0.0f) Desaturation = DesaturationTarget;
    if (ColourBloomIntensityTarget >= 0.0f) ColourBloomIntensity = ColourBloomIntensityTarget;
}

void IVisualTreatment::Update(eView* view)
{
    IGameState* gameState = IGameState::Get();
    const bool in_pursuit_breaker = gameState && gameState->InGameBreaker();
    IPerpetrator* iperp = 0;
    IEngine* iengine = 0;
    IPlayer::List& players = IPlayer::GetList(PLAYER_LOCAL);
    for (IPlayer** iter=players.begin();iter!=players.end();++iter)
    {
        IPlayer* ip = *iter;
        const int viewID = view->GetID();
        if (ip->GetRenderPort() == viewID)
        {
            ISimable* simable = ip->GetSimable();
            if (simable)
            {
                simable->PcQueryInterface(&iperp);
                simable->PcQueryInterface(&iengine);
            }
            break;
        }
    }
    if (INIS::Exists())
    {
        VisualLookEffectTarget* effect = PursuitBreaker;
        if (effect)
        {
            effect->Current = 0.0f;
            effect->Target = 0.0f;
            effect->StartWorldTime = 0.0f;
        }
    }
    else if (in_pursuit_breaker || gCinematicMomementCamera)
        PursuitBreaker->SetTarget(1.0f);
    else
        PursuitBreaker->SetTarget(0.0f);

    if (State == HEAT_LOOK)
    {
        float heatMeter = 0.0f;
        bool isBeingPursued = false;
        if (iperp)
        {
            heatMeter = iperp->GetHeat();
            isBeingPursued = iperp->IsBeingPursued();
        }
        PcUpdateHeat(view,heatMeter,isBeingPursued);
        HeatMeter = heatMeter;
    }
    else
        UpdateVisualLook();
    if (iengine) SetNosEngaged(iengine->IsNOSEngaged());
}

// PC0073DEF0.
void IVisualTreatment::TriggerPulse(float length)
{
    CameraFlash->Trigger(length,false,false,true);
}
// PC0073DF50.
void IVisualTreatment::SetNosEngaged(bool isNosEngaged)
{
    if (isNosEngaged) NosRadialBlur->SetCurrent(1.0f);
    NosRadialBlur->SetTarget(isNosEngaged ? 1.0f : 0.0f);
}
// PC0073DFB0.
void IVisualTreatment::SetPursuitBreakerTarget(float blendTarget)
{
    PursuitBreaker->SetTarget(blendTarget);
}
// PC0073E110. PC has no time-of-day selection; first named subobject is MiddayVisualLook.
void IVisualTreatment::BlendVisualLookAttribute(float& result,float defaultUves,float uves,
    const float& (Attrib::Gen::visuallook::*funcPtr)() const)
{
    result = 0.0f;
    if (defaultUves != 0.0f) result += defaultUves * (MiddayVisualLook.*funcPtr)();
    if (uves != 0.0f) result += uves * (UvesVisualLook.*funcPtr)();
}
// PC0073E180. Component operations are inline in this PC function.
void IVisualTreatment::BlendVisualLookAttribute(bVector4& result,float defaultUves,float uves,
    const UMath::Vector4& (Attrib::Gen::visuallook::*funcPtr)() const)
{
    result.x = result.y = result.z = result.w = 0.0f;
    if (defaultUves != 0.0f)
    {
        const UMath::Vector4& value = (MiddayVisualLook.*funcPtr)();
        result.x += defaultUves * value.x;
        result.y += defaultUves * value.y;
        result.z += defaultUves * value.z;
        result.w += defaultUves * value.w;
    }
    if (uves != 0.0f)
    {
        const UMath::Vector4& value = (UvesVisualLook.*funcPtr)();
        result.x += uves * value.x;
        result.y += uves * value.y;
        result.z += uves * value.z;
        result.w += uves * value.w;
    }
}
// PC0073E240.
void IVisualTreatment::BlendVisualLookAttribute(bVector4& result,float defaultUves,float uves,
    const UMath::Vector4& (Attrib::Gen::visuallook::*funcPtr)() const,bVector4& value)
{
    result.x = result.y = result.z = result.w = 0.0f;
    if (defaultUves != 0.0f)
    {
        const UMath::Vector4& base = (MiddayVisualLook.*funcPtr)();
        result.x += defaultUves * base.x;
        result.y += defaultUves * base.y;
        result.z += defaultUves * base.z;
        result.w += defaultUves * base.w;
    }
    if (uves != 0.0f)
    {
        result.x += uves * value.x;
        result.y += uves * value.y;
        result.z += uves * value.z;
        result.w += uves * value.w;
    }
}

// PC0073DE50. The colour-bloom intensity target is deliberately not reset here.
void IVisualTreatment::Reset()
{
    PulseBrightness=1.0f;
    RadialBlur=0.0f;
    NosRadialBlurAmount=0.0f;
    PursuitBreakerBlend=0.0f;
    State=HEAT_LOOK;
    LastPursuitState=-1;
    CurrentTarget=-1.0f;
    DesaturationTarget=-1.0f;
    PursuitBreaker->Reset();
    UvesPulse->Reset();
    UvesRadialBlur->Reset();
    UvesTransition->Reset();
    CameraFlash->Reset();
    NosRadialBlur->Reset();
}

// R26: native constructor74B8B0. Keep each nullable allocation and its matching
// constructor-failure cleanup; previously stored raw effect pointers are not
// released by a later allocation failure in this PC body.
IVisualTreatment::IVisualTreatment()
    : MiddayVisualLook(0xEEC2271Au,0,0),
      UvesVisualLook(0x681BEF75u,0,0),
      CopCamVisualLook(0xEE6074A3u,0,0)
{
    UvesPulse = new ("VisualLookEffect",0) VisualLookEffect(new Attrib::Gen::visuallookeffect(0x334F1E4Du,0,0));
    UvesRadialBlur = new ("VisualLookEffect",0) VisualLookEffect(new Attrib::Gen::visuallookeffect(0xBFA7B6ACu,0,0));
    UvesTransition = new ("VisualLookEffect",0) VisualLookEffect(new Attrib::Gen::visuallookeffect(0x15746132u,0,0));
    CameraFlash = new ("VisualLookEffect",0) VisualLookEffect(new Attrib::Gen::visuallookeffect(0x30656612u,0,0));
    PursuitBreaker = new ("VisualLookEffectTarget",0) VisualLookEffectTarget(new Attrib::Gen::visuallookeffect(0x90D06C71u,0,0));
    NosRadialBlur = new ("VisualLookEffectTarget",0) VisualLookEffectTarget(new Attrib::Gen::visuallookeffect(0x6B40EB80u,0,0));
    CurrentTarget = -1.0f;
    DesaturationTarget = -1.0f;
    RadialBlur = 0.0f;
    NosRadialBlurAmount = 0.0f;
    PursuitBreakerBlend = 0.0f;
    State = HEAT_LOOK;
    HeatMeter = 0.0f;
    PulseBrightness = 1.0f;
    LastPursuitState = -1;
}
