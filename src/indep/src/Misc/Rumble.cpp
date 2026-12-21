#include <cmath>
#include "../../bware/inc/bMath.hpp"
#include "../ecstasy/eMath.hpp"
#include "../Sim/Simulation.h"

// Original CPP-local types: FDR20 records 01302020, 013020E0,
// 013027D0 and 01302EF0. Native PC strides are 8, 8, 48 and 32.
struct sEnvelopePoint
{
    float fTime;
    float fValue;
};

class tEnvelope
{
    sEnvelopePoint* pPoints;
    int nPoints;
    float GetSlope(int nIndex);
    int GetIndex(float t);
public:
    tEnvelope(sEnvelopePoint* points,int count) : pPoints(points),nPoints(count) {}
    
    bool OutOfRange(float t);
    float GetValue(float t);
    float GetSlope(float t);
    float GetIntegral(float t0, float t1);
};

class tRumbler
{
    tEnvelope* pEnvelope[3];
    float fTime[3];
    float fAmplitude[3];
    signed char iPriority[3];
    int nValue;
    int nValuePrevious;
public:
    bool StartRumble(tEnvelope* envelope, float amplitude, signed char priority);
    bool Update(float fElapsed);
    int GetEnvelopeValue(int index);
};

class tShaker
{
    bVector3 vShake;
    tEnvelope* pAmplitude;
    float fTime;
    float fDuration;
    float fFrequency;
public:
    // Exact native659850: the fourth vector word is intentionally untouched.
    tShaker() : pAmplitude(0),fTime(0.0f),fDuration(1.0f),fFrequency(11.74265003204345703125f)
    { vShake.x=0.0f;vShake.y=0.0f;vShake.z=0.0f; }
    
    void Reset();
    void StartShaking(bVector3* pV, float fDur, float fFreq);
    bool IsShaking() { return pAmplitude!=0; }
    void Update(float fDeltaTime);
    void GetValue(bVector3* pV);
    float GetAmplitude();
};

// Original globals: ShakeAmplitudeEnvelope 0130214C; CameraShakers
// 013038B0. The PC stores the envelope at 008F83D0 and the two shakers
// at 00925AA0/00925AC0. Definitions/initialisation remain separate work.
sEnvelopePoint ShakeAmplitudePoints[5]={
    {0.0f,1.0f},{0.100000001490116119384765625f,0.699999988079071044921875f},
    {0.300000011920928955078125f,0.5f},{0.5f,0.4000000059604644775390625f},{1.0f,0.0f}
};
tEnvelope ShakeAmplitudeEnvelope(ShakeAmplitudePoints,5);
#pragma bss_seg(push, ".bss$X15")
tShaker CameraShakers[2];
#pragma bss_seg(pop)
static_assert(sizeof(tEnvelope)==8 && sizeof(tShaker)==32,"Native camera shake objects");

// Original static variable 01355708; the original PC 008F8370 tuple is
// used by the X/Y/Z rotations below. Values are from speed.exe.
#pragma data_seg(push, ".data$AC$008F8370")
static bVector3 vShakeRotation(-1200.0f, 2000.0f, 0.0f, 0.0f);
#pragma data_seg(pop)

int tEnvelope::GetIndex(float t)
{
    int i = 0;
    for (; i < nPoints; ++i)
        if (t < pPoints[i].fTime)
            break;
    if (i > 0)
        --i;
    return i;
}

bool tEnvelope::OutOfRange(float t)
{
    return t < pPoints[0].fTime || t >= pPoints[nPoints - 1].fTime;
}

float tEnvelope::GetSlope(int nIndex)
{
    if (nIndex < 0 || nIndex > nPoints - 2)
        return 0.0f;
    return (pPoints[nIndex + 1].fValue - pPoints[nIndex].fValue) /
           (pPoints[nIndex + 1].fTime - pPoints[nIndex].fTime);
}

float tEnvelope::GetSlope(float t)
{
    if (OutOfRange(t))
        return 0.0f;
    return GetSlope(GetIndex(t));
}

float tEnvelope::GetValue(float t)
{
    if (OutOfRange(t))
        return 0.0f;
    int i = GetIndex(t);
    return GetSlope(i) * (t - pPoints[i].fTime) + pPoints[i].fValue;
}

float tEnvelope::GetIntegral(float t0, float t1)
{
    if (t1 < t0)
    {
        float fTemp = t0;
        t0 = t1;
        t1 = fTemp;
    }
    if (t0 < pPoints[0].fTime)
        t0 = pPoints[0].fTime;
    if (t1 > pPoints[nPoints - 1].fTime)
        t1 = pPoints[nPoints - 1].fTime;
    float fArea = 0.0f;
    float tLo = t0;
    float tHi;
    int i = GetIndex(t0) + 1;
    do
    {
        tHi = pPoints[i].fTime;
        if (tHi > t1)
            tHi = t1;
        float v0 = GetValue(tLo);
        fArea += (v0 + (GetValue(tHi) - v0) * 0.5f) * (tHi - tLo);
        tLo = tHi;
        ++i;
    } while (tHi < t1 && i < nPoints);
    return fArea;
}

int tRumbler::GetEnvelopeValue(int index)
{
    float temp = pEnvelope[index]->GetValue(fTime[index]) * fAmplitude[index];
    return static_cast<int>(temp);
}

bool tRumbler::StartRumble(tEnvelope* envelope, float amplitude, signed char priority)
{
    int index = -1;
    for (int i = 0; i < 3; ++i)
    {
        if (iPriority[i] > priority)
            continue;
        if (!pEnvelope[i])
        {
            index = i;
            break;
        }
        if (index > -1)
        {
            if (iPriority[i] > iPriority[index])
                continue;
            if (iPriority[i] == iPriority[index] &&
                GetEnvelopeValue(i) > GetEnvelopeValue(index))
                continue;
        }
        if (iPriority[i] < priority || fAmplitude[i] < amplitude)
            index = i;
    }
    if (index > -1)
    {
        pEnvelope[index] = envelope;
        fAmplitude[index] = amplitude;
        fTime[index] = 0.0f;
        iPriority[index] = priority;
        return true;
    }
    return false;
}

bool tRumbler::Update(float fElapsed)
{
    nValuePrevious = nValue;
    nValue = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (!pEnvelope[i])
            continue;
        if (pEnvelope[i]->OutOfRange(fTime[i]))
        {
            pEnvelope[i] = 0;
            iPriority[i] = -1;
        }
        else
        {
            int a = GetEnvelopeValue(i);
            int b = nValue;
            nValue = a > b ? a : b;
            fTime[i] += fElapsed / fAmplitude[i];
        }
    }
    if (nValue < 0)
        nValue = 0;
    if (nValue > 255)
        nValue = 255;
    return nValue != nValuePrevious;
}

void tShaker::Reset()
{
    vShake.x = 0.0f;
    vShake.y = 0.0f;
    vShake.z = 0.0f;
    pAmplitude = 0;
    fTime = 0.0f;
    fDuration = 1.0f;
    fFrequency = 11.74265003204345703125f;
}

float tShaker::GetAmplitude()
{
    return pAmplitude ? pAmplitude->GetValue(fTime) : 0.0f;
}

void tShaker::StartShaking(bVector3* pV, float fDur, float fFreq)
{
    const float y = pV->y;
    const float z = pV->z;
    const float x = pV->x;
    pAmplitude = &ShakeAmplitudeEnvelope;
    fTime = 0.0f;
    fDuration = fDur;
    vShake.x = x * -1.0f;
    fFrequency = fFreq;
    vShake.y = y * -1.0f;
    vShake.z = z * -1.0f;
}

void tShaker::Update(float fDeltaTime)
{
    if (pAmplitude)
    {
        fTime += fDeltaTime / fDuration;
        if (pAmplitude->OutOfRange(fTime))
            pAmplitude = 0;
    }
}

void tShaker::GetValue(bVector3* pV)
{
    const bool bShake = (static_cast<int>(fFrequency * fTime) & 1) == 0;
    const float fShake = bShake ? GetAmplitude() : 0.0f;
    const float y = vShake.y;
    const float z = vShake.z;
    pV->x = vShake.x * fShake;
    pV->y = y * fShake;
    pV->z = z * fShake;
}

void UpdateCameraShakers(float dT)
{
    for (int i = 0; i < 2; ++i)
        CameraShakers[i].Update(dT);
}

void ResetCameraShakers()
{
    for (int i = 0; i < 2; ++i)
        CameraShakers[i].Reset();
}

void GetShake(int nPlayer, bVector3* pV)
{
    CameraShakers[nPlayer].GetValue(pV);
}

bool IsShakeActive(int nPlayer)
{
    return CameraShakers[nPlayer].IsShaking();
}

void ApplyCameraShake(int nViewID, bMatrix4* pMatrix)
{
    if (Sim::GetSpeed() < 1.0f)
        return;
    int nPlayer;
    switch (nViewID)
    {
    case 1:
    case 3:
        nPlayer = 0;
        break;
    case 2:
        nPlayer = 1;
        break;
    default:
        return;
    }
    __declspec(align(16)) bVector4 vShake;
    GetShake(nPlayer, reinterpret_cast<bVector3*>(&vShake));
    vShake.w = 0.0f;
    __declspec(align(16)) bMatrix4 m = {{1.0f, 0.0f, 0.0f, 0.0f},
                  {0.0f, 1.0f, 0.0f, 0.0f},
                  {0.0f, 0.0f, 1.0f, 0.0f},
                  {0.0f, 0.0f, 0.0f, 1.0f}};
    eMulVector(&m.v3, pMatrix, &vShake);
    m.v3.w = 1.0f;
    double angleX = m.v3.y;
    angleX += m.v3.z;
    eRotateX(&m, &m, static_cast<unsigned short>(static_cast<int>(angleX * vShakeRotation.x)));
    double angleY = vShakeRotation.y;
    eRotateY(&m, &m, static_cast<unsigned short>(static_cast<int>(angleY * m.v3.x)));
    double angleZ = m.v3.x;
    angleZ += m.v3.y;
    eRotateZ(&m, &m, static_cast<unsigned short>(static_cast<int>(angleZ * vShakeRotation.z)));
    eMulMatrix(pMatrix, pMatrix, &m);
}

void ForceCameraShake(int nPlayer, bVector3* pShake)
{
    CameraShakers[nPlayer].StartShaking(pShake, 0.6f, 11.74265003204345703125f);
}

#pragma data_seg(push, ".data$AC$008F8370")
static bVector3 vShakeAccelBias(0.7f, 0.7f, 1.0f, 0.0f);
#pragma data_seg(pop)

#pragma inline_depth(1)
void MaybeCameraShake(int player, bVector3* acceleration)
{
    __declspec(align(16)) bVector3 shake;
    shake.x = acceleration->x * vShakeAccelBias.x;
    shake.y = acceleration->y * vShakeAccelBias.y;
    shake.z = acceleration->z * vShakeAccelBias.z;
    float magnitude = std::sqrt((shake.z * shake.z + shake.x * shake.x) + shake.y * shake.y);
    if (magnitude < 100.0f)
        return;
    if (magnitude > 600.0f)
        magnitude = 600.0f;
    const float amount = (magnitude - 100.0f) * 0.002f;
    const float amplitude = amount * 0.3f + 0.1f;
    if (!(amplitude > CameraShakers[player].GetAmplitude()))
        return;

    __declspec(align(16)) bVector3 normalized;
    PcNormalizeVector3Scaled(&normalized, &shake, amplitude);
    void (tShaker::*startShaking)(bVector3*, float, float) = &tShaker::StartShaking;
    (CameraShakers[player].*startShaking)(&normalized, amount * 0.3999999761581421f + 0.3f, 11.74265003204345703125f);
}
#pragma inline_depth()
