#pragma once
#include "../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "../../bware/inc/bMath.hpp"

class cPathLine
{
public:
    cPathLine();
    ~cPathLine();
    void Initialize(float start, float finish, int length);
    void ClearStages();
    int AddStage(float start, float finish, int length, eCURVETYPE curve);
    int AddLinkedStage(float finish, int length, eCURVETYPE curve);
    void Reset();
    float GetValue() { return CurValue; }
    int iGetValue();
    void Update(float delta_time);
    void Update(float delta_time, float finish);
    bool IsFinished() { return bComplete; }
    int GetStageNumber();
private:
    float ElapsedTime;
    float Length[6];
    float Start[6];
    float Finish[6];
    bool IsLinked[6];
    eCURVETYPE CurveTypes[6];
    int num_stages;
    int cur_stage;
    float CurValue;
    bool bComplete;
};
class cInterpLine
{
public:
    cInterpLine();
    ~cInterpLine();
    void Initialize(float start, float finish, int length, eCURVETYPE curve);
    void Reset();
    float GetValue();
    int iGetValue();
    void Update(float delta_time);
    void Update(float delta_time, float finish);
    bool IsFinished();
private:
    float ElapsedTime, Length, Start, Finish;
    eCURVETYPE CurveTypes;
    float CurValue;
    bool bComplete;
};
struct RotatingCircle
{
    RotatingCircle() { Theta=Vol=Az=0.0f; }
    float Theta, Vol, Az;
    bVector2 Position, StartPos;
};
class Oscillator
{
public:
    Oscillator();
    Oscillator(float separation, float rolloff);
    ~Oscillator();
    void Reset();
    float GetVol(int item);
    float GetAz(int item);
    void Update(float t);
    float RotSpeed;
    int Seperation;
    float Rolloff, Radius, Distance;
    RotatingCircle Circle[3];
};
enum eFADE_TYPE { FADE_NONE=0, FADE_UP=1, FADE_DOWN=2 };
struct PanSoundObj
{
    PanSoundObj()
    {
        iFadeVol=0;
        Az=0;
        Vol=0;
        FADE_TYPE=FADE_NONE;
        IsPanRight=false;
        Pitch=4096;
    }
    int Vol, Az, Pitch;
    eFADE_TYPE FADE_TYPE;
    int iFadeVol;
    bool IsPanRight;
};
struct sCreatePanEffect
{
    sCreatePanEffect();
    int MaxSeperation, MinSeperation, MaxPitch, MinPitch;
    float Vel_VolBegin, Vel_VolEnd, Vel_SepBegin, Vel_SepEnd, tOscillation;
};
class PanEffect
{
public:
    PanEffect();
    ~PanEffect();
    void Initialize(sCreatePanEffect parameters);
    void ReInit(sCreatePanEffect parameters);
    void Update(float t, float velocity);
    int GetAz(int item);
    int GetVol(int item);
    int GetPitch(int item);
    void FlipSamples();
    int MaxSeperation, MinSeperation, MaxPitch, MinPitch;
    float Vel_VolBegin, Vel_VolEnd, Vel_SepBegin, Vel_SepEnd;
    bool IsInitialized;
    float tOscillation, tCurOscillation;
    int Seperation;
    PanSoundObj SndObject[3];
};
class Slope
{
public:
    // Host-only initialization of the two original initialized-data
    // objects. Runtime Initialize changes equal endpoints, so it cannot be
    // used to recreate their already stored fields. No fields are added.
    enum StoredState { PreserveFields };
    Slope(StoredState,float minimum,float maximum,float start,float finish,
                    float lastInput,float lastOutput,bool regenerate)
        : Min(minimum),Max(maximum),Start(start),Finish(finish),LastInput(lastInput),
          LastOutput(lastOutput),bNeedsRegenerate(regenerate) {}
    Slope();
    Slope(float minimum, float maximum, float start, float finish);
    ~Slope();
    float GetValue();
    float GetValue(float input);
    float GetInputScale(float input);
    void Update(float input);
    void Regenerate();
    void Initialize(float minimum, float maximum, float start, float finish);
    float Min, Max, Start, Finish, LastInput, LastOutput;
    bool bNeedsRegenerate;
};
int CrossFadeVol(int volume, int fade);

// Original mixer declarations needed by this original consumer. The defining
// historical NFSMixerDefines.hpp/NFSMixShape.hpp paths are absent from the
// supplied owner tree; declaration placement remains explicit in pending data.
enum eMIXTABLEID
{
    SHAPE_DWN_EQPWR=0, SHAPE_UP_EQPWR=1, SHAPE_DWN_EQPWR_SQ=2, SHAPE_UP_EQPWR_SQ=3,
    SHAPE_DWN_ONE_MIN_EQPWR=4, SHAPE_UP_ONE_MIN_EQPWR=5,
    SHAPE_DWN_ONE_MIN_EQPWR_SQ=6, SHAPE_UP_ONE_MIN_EQPWR_SQ=7,
    SHAPE_DWN_LINEAR=8, SHAPE_UP_LINEAR=9, MAX_SHAPE_TYPES=10
};
namespace NFSMixShape
{
    int GetCentsFromPitchMult(float ratio);
    int GetIntPitchMultFromCents(int cents);
    float GetPitchMultFromCents(int cents);
    int GetQ15FromHundredthsdB(int dB);
    int GetdBFromQ15(int q15);
    float GetFloatFromHundredthsdB(int dB);
    int GetQ15FromQ7(int q7);
    int GetCurveOutput(eMIXTABLEID table, int ratio, bool dBOut);
    int GetAzimShapeOutput(eMIXTABLEID table1, eMIXTABLEID table2, int* distances, int ratio);
}
extern int g_nArrayCosTable[513];

static_assert(sizeof(cPathLine)==0x7C, "PC cPathLine bool-array layout");
static_assert(sizeof(cInterpLine)==0x1C, "PC cInterpLine");
static_assert(sizeof(RotatingCircle)==0x1C, "PC rotating circle");
static_assert(sizeof(Oscillator)==0x68, "PC oscillator");
static_assert(sizeof(PanSoundObj)==0x18, "PC pan sound object");
static_assert(sizeof(sCreatePanEffect)==0x24, "PC pan parameters");
static_assert(sizeof(PanEffect)==0x78, "PC pan effect");
static_assert(sizeof(Slope)==0x1C, "PC slope");

class EAXCar;
class EAX_CarState;
EAXCar* GetPlayerCarInRadius(bVector3& objectpos, float distance);

EAX_CarState* GetClosestPlayerCar(const bVector3* vPosition);
EAX_CarState* GetClosestPlayerCar(const bVector3* vPosition,bool CameraRelative,int& CarID);

EAX_CarState* GetClosestCopCarToCamera();
// PC 004B0950; original identity confirmed through the Enviro update chain.
bool IsCarInRadius(EAX_CarState* pCar, const bVector3* vPos, float fRadius);


inline float cInterpLine::GetValue()
{
    return CurValue;
}


inline bool cInterpLine::IsFinished()
{
    return bComplete;
}


inline int cPathLine::iGetValue()
{
    return static_cast<int>(CurValue);
}


inline cInterpLine::~cInterpLine()
{

}
