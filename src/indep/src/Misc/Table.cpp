#include "../Misc/Table.hpp"
#include "../../libs/support/utility/FastMem.h"
#include <cmath>
#include <cstring>

float Table::GetValue(float arg)
{
    int count = GetNumEntries();
    float index;
    int lower = static_cast<int>(index = GetIndex(arg));
    if (lower < 0 || index < 0.0f) return pTable[0];
    if (lower >= count - 1) return pTable[count - 1];
    float integral = static_cast<float>(lower);
    if (integral > index) integral -= 1.0f;
    float fraction = index - integral;
    return (1.0f - fraction) * pTable[lower] + fraction * pTable[lower + 1];
}

float Table::InverseLookup(float value)
{
    if (std::fabs(value - pTable[0]) < 0.000001f)
        return pTable[0];
    bool below = pTable[0] < value;
    for (int i = 1; i < NumEntries; ++i)
    {
        if (std::fabs(value - pTable[i]) < 0.000001f)
            return static_cast<float>(i) / IndexMultiplier + MinArg;
        bool next_below = pTable[i] < value;
        if (next_below != below)
        {
            float fraction = (value - pTable[i - 1]) / (pTable[i] - pTable[i - 1]);
            return (fraction + static_cast<float>(i - 1)) / IndexMultiplier + MinArg;
        }
        below = next_below;
    }
    return static_cast<float>(NumEntries - 1) / IndexMultiplier + MinArg;
}

Graph::Graph(bVector2* points, int num_points)
{
    Points = points;
    NumPoints = num_points;
}

float Graph::GetValue(float x)
{
    if (NumPoints > 1)
    {
        if (x <= Points[0].x)
            return Points[0].y;
        if (x >= Points[NumPoints - 1].x)
            return Points[NumPoints - 1].y;
        for (int i = 0; i < NumPoints - 1; ++i)
        {
            if (x >= Points[i].x && x < Points[i + 1].x)
            {
                float delta_y = Points[i + 1].y - Points[i].y;
                float delta_x = Points[i + 1].x - Points[i].x;
                if (std::fabs(delta_x) > 0.000001f)
                    return ((x - Points[i].x) / delta_x) * delta_y + Points[i].y;
                return 0.5f * delta_y + Points[i].y;
            }
        }
    }
    return Points[0].y;
}

float Graph::GetInverse(float y)
{
    if (NumPoints > 1)
    {
        if (y <= Points[0].y)
            return Points[0].x;
        if (y >= Points[NumPoints - 1].y)
            return Points[NumPoints - 1].x;
        for (int i = 0; i < NumPoints - 1; ++i)
        {
            if (y >= Points[i].y && y < Points[i + 1].y)
            {
                float delta_x = Points[i + 1].x - Points[i].x;
                float delta_y = Points[i + 1].y - Points[i].y;
                if (std::fabs(delta_y) > 0.000001f)
                    return ((y - Points[i].y) / delta_y) * delta_x + Points[i].x;
                return 0.5f * delta_x + Points[i].x;
            }
        }
    }
    return Points[0].x;
}

void* AverageBase::Allocate(unsigned int size, const char* name)
{
    return gFastMem.Alloc(size, name);
}

void AverageBase::DeAllocate(void* ptr, unsigned int size, const char* name)
{
    if (ptr)
        gFastMem.Free(ptr, size, name);
}

AverageBase::AverageBase(int size, int slots)
    : nSize(static_cast<unsigned char>(size)),
      nSlots(static_cast<unsigned char>(slots)), nSamples(0), nCurrentSlot(0)
{
}

Average::Average()
    : AverageBase(4, 0), fTotal(0.0f), fAverage(0.0f), pData(0)
{
}

Average::Average(int slots)
    : AverageBase(4, slots), fTotal(0.0f), fAverage(0.0f), pData(0)
{
    Init(slots);
}

void Average::Init(int slots)
{
    if (pData && pData != SmallDataBuffer)
    {
        DeAllocate(pData, static_cast<unsigned int>(nSlots) * 4, "Average::pData");
        pData = 0;
    }
    nSlots = static_cast<unsigned char>(slots);
    pData = SmallDataBuffer;
    if (slots > 5)
        pData = static_cast<float*>(Allocate(static_cast<unsigned int>(nSlots) * 4, "Average::pData"));
    std::memset(pData, 0, static_cast<unsigned int>(slots) * 4);
}

Average::~Average()
{
    if (pData != SmallDataBuffer)
        DeAllocate(pData, static_cast<unsigned int>(nSlots) * 4, "Average::pData");
}

void Average::Recalculate()
{
    fTotal *= 0.0f;
    for (int i = 0; i < nSlots; ++i)
        fTotal += pData[i];
    const int samples = nSamples;
    int count = 1;
    if (samples >= 1) count = samples;
    float reciprocal = 1.0f / static_cast<float>(count);
    fAverage = fTotal * reciprocal;
}

void Average::Record(float fValue)
{
    if (nSamples < nSlots)
        ++nSamples;
    fTotal += fValue;
    fTotal -= pData[nCurrentSlot];
    pData[nCurrentSlot] = fValue;
    fAverage = fTotal / static_cast<int>(nSamples);
    ++nCurrentSlot;
    if (nCurrentSlot >= nSlots)
        nCurrentSlot = 0;
}

void Average::Reset(float fValue)
{
    for (int i = 0; i < nSlots; ++i)
        pData[i] = fValue;
    nSamples = 0;
    fTotal = fValue * static_cast<int>(nSlots);
}

void Average::Flush(float fValue)
{
    for (int i = 0; i < nSlots; ++i)
        pData[i] = fValue;
    fTotal = fValue * static_cast<int>(nSlots);
    nSamples = nSlots;
    fAverage = fValue;
}

float Average::GetLastRecordedValue() const
{
    if (nSamples > 0)
    {
        int last_slot = nCurrentSlot - 1;
        if (last_slot < 0)
            last_slot = nSlots - 1;
        return pData[last_slot];
    }
    return 0.0f;
}

AverageWindow::AverageWindow(float f_timewindow, float f_frequency)
    : Average(static_cast<int>(f_timewindow * f_frequency + 0.5f))
{
    AllocSize = static_cast<unsigned int>(nSlots) * 4;
    iOldestValue = 0;
    fTimeWindow = f_timewindow;
    pTimeData = static_cast<float*>(Allocate(AllocSize, "AverageWindow::TimeData"));
    std::memset(pTimeData, 0, static_cast<unsigned int>(nSlots) * 4);
}

AverageWindow::~AverageWindow()
{
    DeAllocate(pTimeData, AllocSize, "AverageWindow::TimeData");
}

void AverageWindow::Reset(float fValue)
{
    for (int i = 0; i < nSlots; ++i)
    {
        pData[i] = fValue;
        pTimeData[i] = 0.0f;
    }
    fTotal = fValue * static_cast<int>(nSlots);
    fAverage = 0.0f;
    nSamples = 0;
    iOldestValue = 0;
    nCurrentSlot = 0;
}

float AverageWindow::GetOldestValue()
{
    return pData[iOldestValue];
}

float AverageWindow::GetOldestTime()
{
    return pTimeData[iOldestValue];
}

void AverageWindow::Record(float fValue, float fTimeNow)
{
    if (pData[nCurrentSlot] == 0.0f && pTimeData[nCurrentSlot] == 0.0f)
        ++nSamples;
    else
        fTotal -= pData[nCurrentSlot];
    fTotal += fValue;
    pData[nCurrentSlot] = fValue;
    pTimeData[nCurrentSlot] = fTimeNow;
    while (fTimeNow - pTimeData[iOldestValue] > fTimeWindow)
    {
        if (pTimeData[iOldestValue] > 0.0f)
        {
            fTotal -= pData[iOldestValue];
            pData[iOldestValue] = 0.0f;
            pTimeData[iOldestValue] = 0.0f;
            --nSamples;
        }
        ++iOldestValue;
        if (iOldestValue >= nSlots)
            iOldestValue = 0;
    }
    fAverage = fTotal / static_cast<int>(nSamples);
    ++nCurrentSlot;
    if (nCurrentSlot >= nSlots)
        nCurrentSlot = 0;
}

void PidError::Record(float fError, float fTime, bool bZeroDerivative, bool bZeroIntegral)
{
    fPreviousError = fCurrentError;
    fCurrentError = fError;
    float delta = fCurrentError - fPreviousError;
    float integral = bZeroIntegral ? 0.0f : fTime * (0.5f * delta + fPreviousError);
    float derivative = bZeroDerivative ? 0.0f : delta / fTime;
    aTimes.Record(fTime);
    aIntegral.Record(integral);
    aDerivative.Record(derivative);
}

void PidError::ResetIntegral(float fCalibrate)
{
    fCurrentError = 0.0f;
    fPreviousError = fCalibrate;
    aIntegral.Reset(fCalibrate);
}

void PidError::ResetDerivative(float fCalibrate)
{
    fCurrentError = 0.0f;
    fPreviousError = fCalibrate;
    aDerivative.Reset(fCalibrate);
}

void Linear::Init(float x0, float y0, float x1, float y1)
{
    m = (y1 - y0) / (x1 - x0);
    b = y0 - m * x0;
}

float Linear::GetValue(float x)
{
    return x * m + b;
}

float Linear::GetInverse(float y)
{
    if (std::fabs(m) <= 0.001f)
        return b;
    return (y - b) / m;
}

template<> void tTable<bVector2>::Blend(bVector2* dest,bVector2* a,bVector2* b,float blend_a)
{
    float ay=a->y;
    dest->x=static_cast<float>(static_cast<float>(blend_a)*a->x);
    dest->y=static_cast<float>(ay*blend_a);
    bScaleAdd(dest,dest,b,static_cast<float>(1.0f-blend_a));
}

template<> void tTable<float>::Blend(float* dest,float* a,float* b,float blend_a)
{
    *dest=static_cast<float>((1.0f-blend_a)*(*b)+static_cast<float>(blend_a)*(*a));
}

template<> void tGraph<float>::Blend(float* dest,float* a,float* b,float blend_a)
{
    *dest=static_cast<float>((1.0f-blend_a)*(*b)+static_cast<float>(blend_a)*(*a));
}
