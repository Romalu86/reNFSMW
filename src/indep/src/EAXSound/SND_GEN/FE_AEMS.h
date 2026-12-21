#pragma once
#include <stddef.h>
#include "../CsisRuntime.hpp"


namespace Csis {

extern InterfaceId PlayCommonSampleId;
extern ClassHandle gPlayCommonSampleHandle;
struct PlayCommonSampleStruct {
    int id;
    int volume;
    int pitch;
    int azimuth;
};
class PlayCommonSample {
public:
    // PC 004AC440
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2000) {
            x = 2000;
        }
        mData.id = x;
    }
    // PC 004AC470
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004AC4A0
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }
    // PC 004AC4D0
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    int GetRefCount();
    // PC 004AC500
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004AC510
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004AC520
    PlayCommonSample(int id, int volume, int pitch, int azimuth) {
        SetId(id);
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        Result result = Class::CreateInstance(&gPlayCommonSampleHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gPlayCommonSampleHandle.Set(&PlayCommonSampleId);
            Class::CreateInstance(&gPlayCommonSampleHandle, &mData, &mpClass);
        }
    }
    // PC 004AC5D0
    ~PlayCommonSample() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    void CommitMemberData();
private:
    Class *mpClass;
    PlayCommonSampleStruct mData;
    PlayCommonSample(const PlayCommonSample &);
    PlayCommonSample &operator=(const PlayCommonSample &);
};

extern InterfaceId PlayFrontEndSampleId;
extern ClassHandle gPlayFrontEndSampleHandle;
struct PlayFrontEndSampleStruct {
    int id;
    int volume;
    int pitch;
    int azimuth;
};
class PlayFrontEndSample {
public:
    // PC 004AC5E0
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2000) {
            x = 2000;
        }
        mData.id = x;
    }
    // PC 004AC610
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004AC640
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }
    // PC 004AC670
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    int GetRefCount();
    // PC 004AC6C0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004AC6D0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004AC6E0
    PlayFrontEndSample(int id, int volume, int pitch, int azimuth) {
        SetId(id);
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        Result result = Class::CreateInstance(&gPlayFrontEndSampleHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gPlayFrontEndSampleHandle.Set(&PlayFrontEndSampleId);
            Class::CreateInstance(&gPlayFrontEndSampleHandle, &mData, &mpClass);
        }
    }
    // PC 004AC790
    ~PlayFrontEndSample() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    void CommitMemberData();
private:
    Class *mpClass;
    PlayFrontEndSampleStruct mData;
    PlayFrontEndSample(const PlayFrontEndSample &);
    PlayFrontEndSample &operator=(const PlayFrontEndSample &);
};


static_assert(sizeof(PlayCommonSampleStruct) == 16, "PC PlayCommonSample parameters");
static_assert(sizeof(PlayCommonSample) == 20, "PC PlayCommonSample allocation");
static_assert(sizeof(PlayFrontEndSampleStruct) == 16, "PC PlayFrontEndSample parameters");
static_assert(sizeof(PlayFrontEndSample) == 20, "PC PlayFrontEndSample allocation");
static_assert(sizeof(InterfaceId) == 8, "PC InterfaceId");
static_assert(sizeof(ClassHandle) == 8, "PC ClassHandle");
} // namespace Csis


inline int Csis::PlayFrontEndSample::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


// R26 PC-only companion identified by the InterfaceId string at 00897C40.
// Exact C++ spelling, header ownership and visibility are provisional; this is
// the observed 20-byte object at EAXFrontEnd +0x28. No PS2 identity is asserted.
namespace Csis {
extern InterfaceId gPcPlayFrontEndSampleRsId;
extern ClassHandle gPcPlayFrontEndSampleRsHandle;
class PcPlayFrontEndSampleRs {
public:
    Class* mPcClass;
    int mPcSampleId, mPcVolume, mPcPitch, mPcAzimuth;
    // Standalone PC class allocation/deallocation bodies 004AC870/004AC880.
    static void* operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    static void operator delete(void* pointer) { System::Free(pointer); }
    int GetId() { return mPcSampleId; }
    void SetId(int value) { if (value < 0) value = 0; else if (value > 500) value = 500; mPcSampleId = value; }
    void SetVolume(int value) { if (value < 0) value = 0; else if (value > 32767) value = 32767; mPcVolume = value; }
    void SetPitch(int value) { if (value < 0) value = 0; else if (value > 8191) value = 8191; mPcPitch = value; }
    void SetAzimuth(int value) { if (value < 0) value = 0; else if (value > 65535) value = 65535; mPcAzimuth = value; }
    PcPlayFrontEndSampleRs(int sampleId, int volume, int pitch, int azimuth)
    {
        if (sampleId < 0) sampleId = 0;
        else if (sampleId > 500) sampleId = 500;
        mPcSampleId = sampleId;
        if (volume < 0) volume = 0;
        else if (volume > 32767) volume = 32767;
        mPcVolume = volume;
        if (pitch < 0) pitch = 0;
        else if (pitch > 8191) pitch = 8191;
        mPcPitch = pitch;
        if (azimuth < 0) azimuth = 0;
        else if (azimuth > 65535) azimuth = 65535;
        mPcAzimuth = azimuth;
        if (Class::CreateInstance(&gPcPlayFrontEndSampleRsHandle, &mPcSampleId, &mPcClass) < RESULT_OK) {
            gPcPlayFrontEndSampleRsHandle.Set(&gPcPlayFrontEndSampleRsId);
            Class::CreateInstance(&gPcPlayFrontEndSampleRsHandle, &mPcSampleId, &mPcClass);
        }
    }
    ~PcPlayFrontEndSampleRs()
    {
        if (mPcClass) mPcClass->Release();
    }
};
static_assert(sizeof(PcPlayFrontEndSampleRs) == 20, "PC restricted frontend sample allocation");
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {
extern InterfaceId gPcFEDriveOnId;
extern ClassHandle gPcFEDriveOnHandle;
inline Result PcRegisterFrontEndBindings()
{
    int result = static_cast<int>(gPlayCommonSampleHandle.Set(&PlayCommonSampleId));
    result |= static_cast<int>(gPlayFrontEndSampleHandle.Set(&PlayFrontEndSampleId));
    result |= static_cast<int>(gPcPlayFrontEndSampleRsHandle.Set(&gPcPlayFrontEndSampleRsId));
    result |= static_cast<int>(gPcFEDriveOnHandle.Set(&gPcFEDriveOnId));
    return static_cast<Result>(result);
}
}
