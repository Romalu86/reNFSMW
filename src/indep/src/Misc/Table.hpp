#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>

class ReplaySnapshot;

class TableBase
{
public:
    TableBase(int entries, float minimum, float maximum);
    int GetNumEntries();
    void SetMinMax(float minimum, float maximum);
    void SetMinArg(float minimum);
    void SetMaxArg(float maximum);
    float GetIndex(float argument);
    float GetMinArg();
    float GetMaxArg();
protected:
    void CalcIndexMultiplier();
    int NumEntries;
    float MinArg, MaxArg, IndexMultiplier;
};
class Table : public TableBase
{
public:
    Table();
    Table(const float* data, int entries, float minimum, float maximum);
    float GetValue(float argument);
    float InverseLookup(float argument);
    const float* GetData() const;
    void SetData(const float* data, int entries);
private:
    const float* pTable;
};

inline TableBase::TableBase(int entries, float minimum, float maximum)
{
    NumEntries = entries;
    SetMinMax(minimum, maximum);
}

inline Table::Table(const float* data, int entries, float minimum, float maximum)
    : TableBase(entries, minimum, maximum)
{
    pTable = data;
}

inline int TableBase::GetNumEntries()
{
    return NumEntries;
}

inline float TableBase::GetIndex(float argument)
{
    return (argument - MinArg) * IndexMultiplier;
}

inline void TableBase::SetMinMax(float minimum, float maximum)
{
    MinArg = minimum;
    MaxArg = maximum;
    CalcIndexMultiplier();
}

inline void TableBase::CalcIndexMultiplier()
{
    IndexMultiplier = static_cast<float>(NumEntries - 1) / (MaxArg - MinArg);
}

class Graph
{
public:
    Graph(bVector2* points, int num_points);
    float GetValue(float x);
    float GetInverse(float y);
    bVector2* GetData();
private:
    bVector2* Points;
    int NumPoints;
};

class AverageBase
{
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* pointer, std::size_t size)
    {
        if (pointer)
            gFastMem.Free(pointer, static_cast<unsigned int>(size), 0);
    }
    AverageBase(int size, int slots);
    virtual ~AverageBase() {}
    void DoSnapshot(ReplaySnapshot* snapshot, void* pData);
    bool FullySampled();
    unsigned char GetNumSamples() { return nSamples; }
    virtual void Recalculate() {}
protected:
    static void* Allocate(unsigned int size, const char* name);
    static void DeAllocate(void* pointer, unsigned int size, const char* name);
    unsigned char nSize;
    unsigned char nSlots;
    unsigned char nSamples;
    unsigned char nCurrentSlot;
};

class Average : public AverageBase
{
public:
    Average();
    Average(int slots);
    ~Average() ;
    void Init(int slots);
    void Reset(float fValue);
    void Record(float fValue);
    float GetValue() const;
    float GetTotal() const;
    void Flush(float fValue);
    void Recalculate() ;
    float GetLastRecordedValue() const;
    void DoSnapshot(ReplaySnapshot* snapshot);
protected:
    float fTotal;
    float fAverage;
    float* pData;
private:
    float SmallDataBuffer[5];
};

class AverageWindow : public Average
{
public:
    AverageWindow(float f_timewindow, float f_frequency);
    ~AverageWindow() ;
    void Record(float fValue, float fTimeNow);
    void Reset(float fValue);
    void DoSnapshot(ReplaySnapshot* snapshot);
    float GetOldestValue();
    float GetOldestTime();
protected:
    float fTimeWindow;
    int iOldestValue;
    float* pTimeData;
    unsigned int AllocSize;
};

class Linear
{
public:
    Linear();
    ~Linear();
    void Init(float x0, float y0, float x1, float y1);
    float GetValue(float x);
    float GetInverse(float y);
    float GetDerivative();
private:
    float m, b;
};

class PidError
{
public:

    static void* operator new(std::size_t size)
    {

        return gFastMem.Alloc(static_cast<unsigned int>(size),0);
    }
    static void operator delete(void* pointer, std::size_t size)
    {
        if (pointer)
            gFastMem.Free(pointer, static_cast<unsigned int>(size), 0);
    }
    PidError(int integral_terms, int derivative_terms, float frequency);
    ~PidError() {}
    float GetError();
    float GetErrorIntegral();
    float GetErrorDerivative();
    float GetErrorInstaneousDerivative();
    void Reset(float fCalibrate);
    void ResetIntegral(float fCalibrate);
    void ResetDerivative(float fCalibrate);
    void Record(float error, float time, bool zero_derivative, bool zero_integral);
    void DoSnapshot(ReplaySnapshot* snapshot);
private:
    Average aTimes;
    Average aIntegral;
    Average aDerivative;
    float fFrequency;
    float fCurrentError;
    float fPreviousError;
};

inline float Average::GetValue() const
{
    return fAverage;
}

inline float Average::GetTotal() const
{
    return fTotal;
}

inline PidError::PidError(int integral_terms, int derivative_terms, float frequency)
    : aTimes(integral_terms), aIntegral(integral_terms), aDerivative(derivative_terms),
      fFrequency(frequency), fCurrentError(0.0f), fPreviousError(0.0f)
{
}

inline float PidError::GetError()
{
    return fCurrentError;
}

inline float PidError::GetErrorIntegral()
{ unsigned char samples=static_cast<unsigned char>(aIntegral.GetNumSamples()); if(samples) return (aIntegral.GetTotal()*static_cast<float>(samples))/(fFrequency*aTimes.GetTotal()); return 0.0f; }

inline float PidError::GetErrorDerivative()
{
    return aDerivative.GetValue();
}

inline void* AverageBase::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

#include <cstring>

template<class T> class tTable : public TableBase {
public:
    tTable(T* samples,int sampleCount,float minimum,float maximum);
    void Blend(T* dest,T* a,T* b,float blendWeight);
    void GetValue(T* destination,float argument);
private:
    T* pTable;
};
template<class T> struct GraphEntry;
template<> struct GraphEntry<float> { float x,y; };
template<class T> class tGraph {
public:
    tGraph(GraphEntry<T>* entries,int entryCount);
    GraphEntry<T>* GetData();
    void Blend(T* dest,T* a,T* b,float blendWeight);
    T GetValue(float argument);
    void GetValue(T* destination,float argument);
private:
    GraphEntry<T>* GraphData;
    int NumEntries;
};
template<> void tTable<bVector2>::Blend(bVector2* dest,bVector2* a,bVector2* b,float blend_a);
template<> void tTable<bVector4>::Blend(bVector4* result,bVector4* a,bVector4* current,float amount);
template<> void tTable<float>::Blend(float* dest,float* a,float* b,float blend_a);
template<> void tGraph<float>::Blend(float* dest,float* a,float* b,float blend_a);

template<class T> tGraph<T>::tGraph(GraphEntry<T>* data,int entries)
    : GraphData(data),NumEntries(entries) {}

template<class T> void tTable<T>::GetValue(T* p,float arg)
{
    int entries=NumEntries;
    long double exact=(static_cast<long double>(arg)-MinArg)*IndexMultiplier;
    float normarg=static_cast<float>(exact);
    int index=static_cast<int>(static_cast<long long>(exact));
    if (index<0) std::memcpy(p,&pTable[0],sizeof(T));
    else if (index>=entries-1) std::memcpy(p,&pTable[entries-1],sizeof(T));
    else {
        long double lowerIndex=static_cast<long double>(index);
        if (lowerIndex>normarg) lowerIndex-=1.0f;
        float a=static_cast<float>(static_cast<long double>(normarg)-lowerIndex);
        Blend(p,&pTable[index+1],&pTable[index],a);
    }
}

template<class T> void tGraph<T>::GetValue(T* pValue,float x)
{
    if (NumEntries>1) {
        if (x<=GraphData[0].x) std::memcpy(pValue,&GraphData[0].y,sizeof(T));
        else if (x>=GraphData[NumEntries-1].x) std::memcpy(pValue,&GraphData[NumEntries-1].y,sizeof(T));
        else {
            for (int i=0;i<NumEntries-1;++i) {
                if (x>=GraphData[i].x && x<GraphData[i+1].x) {
                    float blend=static_cast<float>((static_cast<long double>(x)-GraphData[i].x)/
                        (static_cast<long double>(GraphData[i+1].x)-GraphData[i].x));
                    Blend(pValue,&GraphData[i+1].y,&GraphData[i].y,blend);
                    return;
                }
            }
        }
    } else if (NumEntries>0) std::memcpy(pValue,&GraphData[0].y,sizeof(T));
}

template<class T> tTable<T>::tTable(T* table,int entries,float minimum,float maximum)
    : TableBase(entries,minimum,maximum),pTable(table) {}

template<class T> T tGraph<T>::GetValue(float x)
{
    T ret;
    GetValue(&ret,x);
    return ret;
}

template<class T> class tAverage : public AverageBase {
public:
    explicit tAverage(int sampleCount);
    ~tAverage() ;
    void Reset(); void Reset(T* initialValue); void Record(T* fValue);
    void DoSnapshot(ReplaySnapshot* replaySnapshot);
    void Recalculate() ;
    void GetLastRecordedValue(T* destination); T GetLastRecordedValue();
    T* GetValue(); T* GetTotal();
private:
    T* pData;
    __declspec(align(16)) T Total;
    T Average;
};

template<class T> void tAverage<T>::Recalculate()
{
    Total.x=static_cast<float>(static_cast<long double>(Total.x)*0.0f);
    Total.y=static_cast<float>(static_cast<long double>(Total.y)*0.0f);
    Total.z=static_cast<float>(static_cast<long double>(Total.z)*0.0f);
    for (int i=0;i<nSamples;++i) {
        long double y=pData[i].y,z=pData[i].z;
        Total.x=static_cast<float>(static_cast<long double>(Total.x)+pData[i].x);
        Total.y=static_cast<float>(y+Total.y);
        Total.z=static_cast<float>(z+Total.z);
    }
    long double fRecip=1.0L/(nSamples<1?1:static_cast<int>(nSamples));
    long double x=fRecip*Total.x,y=fRecip*Total.y;
    Average.z=static_cast<float>(fRecip*Total.z);
    Average.x=static_cast<float>(x);
    Average.y=static_cast<float>(y);
}

template<class T> void tAverage<T>::Record(T* value)
{
    if (nSamples<nSlots) ++nSamples;
    T* previous=&pData[nCurrentSlot];
    long double y=previous->y,z=previous->z;
    Total.x=static_cast<float>(static_cast<long double>(Total.x)-previous->x);
    Total.y=static_cast<float>(static_cast<long double>(Total.y)-y);
    Total.z=static_cast<float>(static_cast<long double>(Total.z)-z);
    y=value->y; z=value->z;
    Total.x=static_cast<float>(static_cast<long double>(value->x)+Total.x);
    Total.y=static_cast<float>(y+Total.y);
    Total.z=static_cast<float>(z+Total.z);
    y=value->y; z=value->z;
    float x=value->x;
    pData[nCurrentSlot].x=x;
    pData[nCurrentSlot].y=static_cast<float>(y);
    pData[nCurrentSlot].z=static_cast<float>(z);
    long double reciprocal=1.0L/static_cast<int>(nSamples);
    long double average_x=reciprocal*Total.x,average_y=reciprocal*Total.y;
    Average.z=static_cast<float>(reciprocal*Total.z);
    Average.x=static_cast<float>(average_x);
    Average.y=static_cast<float>(average_y);
    ++nCurrentSlot;
    if (nCurrentSlot>=nSlots) nCurrentSlot=0;
}

template<class T> T* tAverage<T>::GetValue()
{
    return &Average;
}

template<class T> tAverage<T>::tAverage(int slots)
    : AverageBase(sizeof(T),slots)
{
    pData=new T[slots];
    std::memset(pData,0,slots*sizeof(T));
    Average.x=pData[0].x;
    Average.y=pData[0].y;
    Average.z=pData[0].z;
    Total.x=pData[0].x;
    Total.y=pData[0].y;
    Total.z=pData[0].z;
}

template<class T> tAverage<T>::~tAverage()
{
    delete[] pData;
}
