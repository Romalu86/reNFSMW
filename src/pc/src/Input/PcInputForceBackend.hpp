#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <windows.h>
#include <dinput.h>
#include <cstddef>

struct PcForceEffectGroup
{
    int active[16];
    IDirectInputEffect* effects[16];
    PcForceEffectGroup();
    ~PcForceEffectGroup();
    void Release();
    HRESULT Start(int port,int type,IDirectInputDevice8A** device);
    HRESULT Stop(int port,int type,IDirectInputDevice8A** device);
    HRESULT Unload(int port,int type,IDirectInputDevice8A** device);
    int IsPlaying(int port,int type);
    HRESULT CreateCondition(int port,int type,IDirectInputDevice8A** device,const DIEFFECT& parameters,const GUID& guid);
    HRESULT UpdateCondition(int port,int type,const DIEFFECT& parameters);
};

struct PcInputControllerState
{
    DIJOYSTATE2 current[2];
    int axisResponse[2][1024];
    unsigned int isJoystick[2];
    unsigned int isWheel[2];
    unsigned int isGamepad[2];
    unsigned int specialWheelModel[2];
    unsigned int wheelForceDisabled[2];
    IDirectInputDevice8A* devices[2];
    unsigned int forceAxisCount[2];
    DIJOYSTATE2 previous[2];
    unsigned int forceDeviceReady[2];
    PcInputControllerState();
    ~PcInputControllerState();
    void Release();
    HRESULT Initialize();
    HRESULT ConfigureWindow(HWND hwnd);
    HRESULT Poll(int timeout);
    void BuildAxisResponse(int axisIndex,int axisValue);
};

class PcInputForceBackend
{
public:
    explicit PcInputForceBackend(HWND window);
    ~PcInputForceBackend();
    void PollDevices();
    void SetAxisResponse(int port,int curve);
    int HasDevice(int port);
    unsigned int GetPortProperty(int port, int property);
    unsigned int GetWheelForceDisabled(int port) const;
    int WasButtonPressed(int port, int button);
    int WasButtonReleased(int port, int button);
    unsigned int GetButtonState(int port, int button);
    int MatchesSpringForce(int port, int value, int attack, int fade);
    int MatchesConstantForce(int port, int value);
    int MatchesDamperCoefficient(int port, int value);
    int MatchesSecondaryConstantForce(int port, int value);
    int MatchesSquareWaveForce(int port, int value);
    int MatchesSineWaveForce(int port, int value);
    int MatchesAlternateSquareWaveForce(int port, int value);
    int MatchesOverrideDamperCoefficient(int port, int value);
    void StopEffectTypeZero(int port);
    void StopEffectGroupZero(int port);
    void StopEffectGroupOne(int port);
    void StopEffectGroupTwo(int port);
    void StopEffectGroupThree(int port);
    void StopEffectTypeTwo(int port);
    void ResumeDeferredEffects(int port);
    void RestoreInterruptedEffects(int port);
    void SetSpringForce(int port, int value, int attack, int fade);
    void SetDamperCoefficient(int port, int value);
    void SetDirectionalConstantForce(int port, int value, int angle);
    void SetSquareWaveForce(int port, int value);
    void SetSineWaveForce(int port, int value);
    void SetAlternateSquareWaveForce(int port, int value);
    void SetOverrideDamperCoefficient(int port, int value);
    void SetSurfaceForce(int port, int type, int value, int period);
    bool IsEffectTypePlaying(int port,int type);
    void SuspendForceEffects(int port);
    void SetSecondaryDirectionalConstantForce(int port,int value,int angle);
private:
    friend class PcSteeringWheel;
    void SetConstantForce(int port,int value);
    void SetSecondaryConstantForce(int port,int value);
    void ConfigureDevices(HWND window);
    void InitializeForceState();
    void BuildSineLookup();
    void StopEffectType(int port, int type);
    void RestoreInterruptedEffectsUnchecked(int port, bool clearPendingFirst);
    void ResumeDeferredEffectsUnchecked(int port);

    DIJOYSTATE2 joystickSnapshot[2];
    int axisResponseSnapshot[2][1024];
    int deferredForceActive[2];
    PcInputControllerState controller;

    struct EffectSlot {
        int active[16];
        IDirectInputEffect* effects[16];
        PcForceEffectGroup& group() { return *reinterpret_cast<PcForceEffectGroup*>(this); }
    };

    EffectSlot effectGroups[5];
    int interruptedForce[2];
    int pendingForceRestore[2];
    int deferredEffects[2][10];
    int sineLookup[360];
    unsigned int forceTimeCache[6][2];
    struct SpringSettings { int value,attack,fade; } spring[2];
    struct DirectionalSettings { int value,angle; } constant[2];
    int damper[2];
    DirectionalSettings secondaryConstant[2];
    int squareWave[2];
    int sineWave[2];
    int alternateSquareWave[2];
    int overrideDamper[2];
    struct SurfaceSettings { int type,value,period; } surface[2];
};
extern PcInputForceBackend* pcInputForceBackend;
