#pragma once
#include "FE_AEMS.h"

namespace Csis {

extern InterfaceId FX_TURBO_01Id;
extern ClassHandle gFX_TURBO_01Handle;
struct FX_TURBO_01Struct {
    int id;
    int volume;
    int pSI;
    int azimuth;
    int rotation;
    int rPM;
};
class FX_TURBO_01 {
public:
    // PC 004D85D0
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 5) {
            x = 5;
        }
        mData.id = x;
    }
    // PC 004D85F0
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D8620
    void SetPSI(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.pSI = x;
    }
    // PC 004D8650
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D8680
    void SetRotation(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.rotation = x;
    }
    // PC 004D86B0
    void SetRPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.rPM = x;
    }
    int GetId();
    int GetVolume();
    int GetPSI();
    int GetAzimuth();
    int GetRotation();
    int GetRPM();
    int GetRefCount();
    // PC 004D8700
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D8710
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D8720
    FX_TURBO_01(int id, int volume, int pSI, int azimuth, int rotation, int rPM) {
        SetId(id);
        SetVolume(volume);
        SetPSI(pSI);
        SetAzimuth(azimuth);
        SetRotation(rotation);
        SetRPM(rPM);
        Result result = Class::CreateInstance(&gFX_TURBO_01Handle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_TURBO_01Handle.Set(&FX_TURBO_01Id);
            Class::CreateInstance(&gFX_TURBO_01Handle, &mData, &mpClass);
        }
    }
    // PC 004D8800
    ~FX_TURBO_01() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D8810
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_TURBO_01Struct mData;
    FX_TURBO_01(const FX_TURBO_01 &);
    FX_TURBO_01 &operator=(const FX_TURBO_01 &);
};


static_assert(sizeof(FX_TURBO_01Struct) == 24, "PC FX_TURBO_01 parameters");
static_assert(sizeof(FX_TURBO_01) == 28, "PC FX_TURBO_01 allocation");
} // namespace Csis


inline int Csis::FX_TURBO_01::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {

inline Result PcRegisterTurboBindings()
{
    return gFX_TURBO_01Handle.Set(&FX_TURBO_01Id);
}
}
