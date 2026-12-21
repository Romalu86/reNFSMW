#include "bMath.hpp"
#include "Timer.hpp"
#include <cstdlib>
#include <cstring>
#include <new>

// Original CPP-owned declarations: FDR20 0132CDF4, 0132CE0C, 0132D478.
enum eStomper
{
    eSTOMPER_NONE = 0,
    eSTOMPER_CARTOON = 1,
    eSTOMPER_WIRE_ORANGE = 2,
    eSTOMPER_NEGATIVE_BLUE_FOG = 3,
    eSTOMPER_NEGATIVE_CREAM_FOG = 4,
    eSTOMPER_FLAT_ORANGE = 5,
    eSTOMPER_BLUE_NIGHT = 6,
    eSTOMPER_HOT_MAGENTA = 7,
    eSTOMPER_MOTION_BLUR = 8,
    eSTOMPER_BLACK_AND_WHITE = 9,
    eSTOMPER_COOL_FOG = 10,
    eSTOMPER_CUTIE_PETOOTIE = 11,
    eSTOMPER_CHROME_CARS = 12
};

struct StompEntry
{
    int nType;
    union
    {
        void* pData;
        int (*pFuncInt)(bool, int);
        float (*pFuncFloat)(int, float);
    };
    union
    {
        int nData;
        float fData;
    };
    StompEntry(int type,void* target,int value) : nType(type),pData(target),nData(value) {}
    StompEntry(int (*function)(bool,int),int value) : nType(4),pFuncInt(function),nData(value) {}
    StompEntry(float* target,float value) : nType(3),pData(target),fData(value) {}
    void* Set(void* p);
    void* Clear(void* p);
    void* SetAll(void* pStack);
    void* ClearAll(void* pStack);
};

class Stomper
{
    bool bEnabled;
    char* pStack;
    eStomper nCurrent;
public:
    Stomper();
    ~Stomper();
    static void operator delete(void* pointer) { std::free(pointer); }
    void Clear();
    void Set(eStomper nStomper);
    void ClearSet(eStomper nStomper);
    void Suspend();
    void Resume();
    bool Active();
    void Enable();
    void Disable();
    bool IsEnabled();
};

extern StompEntry* StomperTable[7];
extern eStomper StomperRenderEggs[6];
extern Stomper* pStomper;
extern Timer tRenderEggTimer;

void* StompEntry::Set(void* p)
{
    switch (nType)
    {
    case 0:
        std::memcpy(p, pData, 1);
        std::memcpy(pData, &nData, 1);
        break;
    case 1:
        std::memcpy(p, pData, 2);
        std::memcpy(pData, &nData, 2);
        break;
    case 2:
    case 3:
        std::memcpy(p, pData, 4);
        std::memcpy(pData, &nData, 4);
        break;
    case 4:
        *static_cast<int*>(p) = pFuncInt(1, nData);
        break;
    case 5:
        *static_cast<float*>(p) = pFuncFloat(1, fData);
        break;
    case 6:
        return static_cast<StompEntry*>(pData)->SetAll(p);
    default:
        return p;
    }
    return static_cast<char*>(p) + 4;
}

void* StompEntry::Clear(void* p)
{
    switch (nType)
    {
    case 0:
        std::memcpy(pData, p, 1);
        break;
    case 1:
        std::memcpy(pData, p, 2);
        break;
    case 2:
    case 3:
        std::memcpy(pData, p, 4);
        break;
    case 4:
        pFuncInt(0, *static_cast<int*>(p));
        break;
    case 5:
        pFuncFloat(0, *static_cast<float*>(p));
        break;
    case 6:
        return static_cast<StompEntry*>(pData)->ClearAll(p);
    default:
        return p;
    }
    return static_cast<char*>(p) + 4;
}

void* StompEntry::SetAll(void* pStack)
{
    StompEntry* pStompEntry = this;
    while (pStompEntry->nType != 7)
    {
        pStack = pStompEntry->Set(pStack);
        ++pStompEntry;
    }
    return pStack;
}

void* StompEntry::ClearAll(void* pStack)
{
    StompEntry* pStompEntry = this;
    while (pStompEntry->nType != 7)
    {
        pStack = pStompEntry->Clear(pStack);
        ++pStompEntry;
    }
    return pStack;
}

Stomper::Stomper()
{
    bEnabled = true;
    pStack = static_cast<char*>(std::malloc(0x400));
    nCurrent = eSTOMPER_NONE;
}

Stomper::~Stomper()
{
    std::free(pStack);
}

void Stomper::Clear()
{
    if (nCurrent > 0 && nCurrent < 7)
        StomperTable[nCurrent]->ClearAll(pStack);
    nCurrent = eSTOMPER_NONE;
}

void Stomper::Set(eStomper nStomper)
{
    if (nStomper > 0 && nStomper < 7)
    {
        StomperTable[nStomper]->SetAll(pStack);
        nCurrent = nStomper;
    }
}

void Stomper::ClearSet(eStomper nStomper)
{
    Clear();
    Set(nStomper);
}

void Stomper::Suspend()
{
    eStomper nStomper = nCurrent;
    Clear();
    nCurrent = nStomper;
}

void Stomper::Resume()
{
    Set(nCurrent);
}

void InitStomper()
{
    void* memory = std::malloc(sizeof(Stomper));
    Stomper* instance = memory ? new (memory) Stomper : 0;
    pStomper = instance;
}

void CloseStomper()
{
    Stomper* instance = pStomper;
    if (pStomper)
    {
        pStomper->~Stomper();
        std::free(instance);
    }
    pStomper = 0;
}

void ResetRenderEggs()
{
    if (pStomper)
        pStomper->Clear();
}

void ActivateAnyRenderEggs()
{
}

void SuspendRenderEggs()
{
    if (pStomper)
        pStomper->Suspend();
}

void ResumeRenderEggs()
{
    if (pStomper)
        pStomper->Resume();
}

void DisableRenderEggs()
{
    if (pStomper)
        pStomper->Disable();
}

void EnableRenderEggs()
{
    if (pStomper)
        pStomper->Enable();
}

void RandomRenderEgg()
{
    if (!pStomper || !pStomper->IsEnabled())
        return;
    if (tRenderEggTimer.IsSet() && tRenderEggTimer > RealTimer)
        return;
    if (bRandom(100) >= 90.0f)
    {
        tRenderEggTimer = RealTimer + Timer(4000);
        pStomper->ClearSet(StomperRenderEggs[bRandom(6)]);
    }
    else if (pStomper->Active())
    {
        tRenderEggTimer = RealTimer + Timer(8000);
        pStomper->Clear();
    }
}

#pragma bss_seg(".bss$342")
Stomper* pStomper;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$X16")
Timer tRenderEggTimer;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$X17")
eStomper StomperRenderEggs[6]={eSTOMPER_WIRE_ORANGE,eSTOMPER_NEGATIVE_BLUE_FOG,
    eSTOMPER_NEGATIVE_CREAM_FOG,eSTOMPER_FLAT_ORANGE,eSTOMPER_BLUE_NIGHT,eSTOMPER_HOT_MAGENTA};
#pragma data_seg(pop)

bool Stomper::Active()
{
    return nCurrent!=eSTOMPER_NONE;
}

void Stomper::Enable()
{
    bEnabled=true;
}

void Stomper::Disable()
{
    if (nCurrent>0 && nCurrent<7) StomperTable[nCurrent]->ClearAll(pStack);
    bEnabled=false;
    nCurrent=eSTOMPER_NONE;
}

bool Stomper::IsEnabled()
{
    return bEnabled;
}

extern int DrawSky,DrawWireframe,EnableTexturing,WeatherUseCoolFogValues;
extern int egAlphaA,egAlphaB,egAlphaC,egAlphaD,egAlphaF;
extern bMatrix4 CarScaleMatrix;
int eClampTopLeft(bool,int);
int bCartoonMode=0;

StompEntry sWireFrame[3]={
    StompEntry(2,&DrawSky,0),
    StompEntry(2,&DrawWireframe,1),
    StompEntry(7,0,0)
};
StompEntry sPixelClamp[2]={
    StompEntry(eClampTopLeft,1),
    StompEntry(7,0,0)
};
StompEntry sFlatShaded[2]={
    StompEntry(2,&EnableTexturing,0),
    StompEntry(7,0,0)
};
StompEntry sFlatOrange[2]={
    StompEntry(6,sFlatShaded,0),
    StompEntry(7,0,0)
};
StompEntry sWireOrange[3]={
    StompEntry(6,sFlatShaded,0),
    StompEntry(6,sWireFrame,0),
    StompEntry(7,0,0)
};
StompEntry sBigHead[1]={StompEntry(7,0,0)};
StompEntry sCutiePetootie[5]={
    StompEntry(&CarScaleMatrix.v0.x,0.5f),
    StompEntry(&CarScaleMatrix.v1.y,0.5f),
    StompEntry(&CarScaleMatrix.v2.z,0.5f),
    StompEntry(6,sBigHead,0),
    StompEntry(7,0,0)
};
StompEntry sCartoonMode[5]={
    StompEntry(6,sCutiePetootie,0),
    StompEntry(6,sPixelClamp,0),
    StompEntry(2,&bCartoonMode,1),
    StompEntry(6,sBigHead,0),
    StompEntry(7,0,0)
};
StompEntry sCoolFog[2]={
    StompEntry(2,&WeatherUseCoolFogValues,1),
    StompEntry(7,0,0)
};
StompEntry sChromeCars[6]={
    StompEntry(2,&egAlphaA,2),
    StompEntry(2,&egAlphaB,2),
    StompEntry(2,&egAlphaC,1),
    StompEntry(2,&egAlphaD,0),
    StompEntry(2,&egAlphaF,128),
    StompEntry(7,0,0)
};
#pragma data_seg(".data$058")
StompEntry* StomperTable[7]={0,sCartoonMode,sWireOrange,sFlatOrange,sCoolFog,sCutiePetootie,sChromeCars};
#pragma data_seg()
