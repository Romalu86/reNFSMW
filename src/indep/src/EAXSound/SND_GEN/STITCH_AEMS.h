#pragma once
#include "FE_AEMS.h"

namespace Csis {

extern InterfaceId AEMS_StichCollisionId;
extern ClassHandle gAEMS_StichCollisionHandle;
struct AEMS_StichCollisionStruct {
    int type;
    int iD;
    int vol;
    int pitch;
    int az;
    int offset;
    int filter_DryFX;
    int filter_WetFX;
    int filter_LoPass;
    int filter_HiPass;
};
class AEMS_StichCollision {
public:
    // PC 004AD690
    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }
    // PC 004AD6B0
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }
    // PC 004AD6E0
    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }
    // PC 004AD710
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }
    // PC 004AD740
    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }
    // PC 004AD770
    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }
    // PC 004AD7A0
    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }
    // PC 004AD7D0
    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }
    // PC 004AD800
    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }
    // PC 004AD830
    void SetFilter_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_HiPass = x;
    }
    int GetType();
    int GetID();
    int GetVol();
    int GetPitch();
    int GetAz();
    int GetOffset();
    int GetFilter_DryFX();
    int GetFilter_WetFX();
    int GetFilter_LoPass();
    int GetFilter_HiPass();
    int GetRefCount();
    // PC 004AD880
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004AD890
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004AD8A0
    AEMS_StichCollision(int type, int iD, int vol, int pitch, int az, int offset, int filter_DryFX, int filter_WetFX, int filter_LoPass, int filter_HiPass) {
        SetType(type);
        SetID(iD);
        SetVol(vol);
        SetPitch(pitch);
        SetAz(az);
        SetOffset(offset);
        SetFilter_DryFX(filter_DryFX);
        SetFilter_WetFX(filter_WetFX);
        SetFilter_LoPass(filter_LoPass);
        SetFilter_HiPass(filter_HiPass);
        Result result = Class::CreateInstance(&gAEMS_StichCollisionHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gAEMS_StichCollisionHandle.Set(&AEMS_StichCollisionId);
            Class::CreateInstance(&gAEMS_StichCollisionHandle, &mData, &mpClass);
        }
    }
    // PC 004AD9F0
    ~AEMS_StichCollision() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004ADA00
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichCollisionStruct mData;
    AEMS_StichCollision(const AEMS_StichCollision &);
    AEMS_StichCollision &operator=(const AEMS_StichCollision &);
};

extern InterfaceId AEMS_StichWooshId;
extern ClassHandle gAEMS_StichWooshHandle;
struct AEMS_StichWooshStruct {
    int type;
    int iD;
    int vol;
    int pitch;
    int az;
    int offset;
    int filter_DryFX;
    int filter_WetFX;
    int filter_LoPass;
    int filter_HiPass;
};
class AEMS_StichWoosh {
public:
    // PC 004ADA20
    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }
    // PC 004ADA40
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }
    // PC 004ADA70
    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }
    // PC 004ADAA0
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }
    // PC 004ADAD0
    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }
    // PC 004ADB00
    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }
    // PC 004ADB30
    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }
    // PC 004ADB60
    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }
    // PC 004ADB90
    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }
    // PC 004ADBC0
    void SetFilter_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_HiPass = x;
    }
    int GetType();
    int GetID();
    int GetVol();
    int GetPitch();
    int GetAz();
    int GetOffset();
    int GetFilter_DryFX();
    int GetFilter_WetFX();
    int GetFilter_LoPass();
    int GetFilter_HiPass();
    int GetRefCount();
    // PC 004ADC10
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004ADC20
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004ADC30
    AEMS_StichWoosh(int type, int iD, int vol, int pitch, int az, int offset, int filter_DryFX, int filter_WetFX, int filter_LoPass, int filter_HiPass) {
        SetType(type);
        SetID(iD);
        SetVol(vol);
        SetPitch(pitch);
        SetAz(az);
        SetOffset(offset);
        SetFilter_DryFX(filter_DryFX);
        SetFilter_WetFX(filter_WetFX);
        SetFilter_LoPass(filter_LoPass);
        SetFilter_HiPass(filter_HiPass);
        Result result = Class::CreateInstance(&gAEMS_StichWooshHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gAEMS_StichWooshHandle.Set(&AEMS_StichWooshId);
            Class::CreateInstance(&gAEMS_StichWooshHandle, &mData, &mpClass);
        }
    }
    // PC 004ADD80
    ~AEMS_StichWoosh() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004ADD90
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichWooshStruct mData;
    AEMS_StichWoosh(const AEMS_StichWoosh &);
    AEMS_StichWoosh &operator=(const AEMS_StichWoosh &);
};

extern InterfaceId AEMS_StichStaticId;
extern ClassHandle gAEMS_StichStaticHandle;
struct AEMS_StichStaticStruct {
    int type;
    int iD;
    int vol;
    int pitch;
    int az;
    int offset;
    int filter_DryFX;
    int filter_WetFX;
    int filter_LoPass;
    int filter_HiPass;
};
class AEMS_StichStatic {
public:
    // PC 004ADDB0
    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }
    // PC 004ADDD0
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }
    // PC 004ADE00
    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }
    // PC 004ADE30
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }
    // PC 004ADE60
    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }
    // PC 004ADE90
    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }
    // PC 004ADEC0
    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }
    // PC 004ADEF0
    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }
    // PC 004ADF20
    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }
    // PC 004ADF50
    void SetFilter_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_HiPass = x;
    }
    int GetType();
    int GetID();
    int GetVol();
    int GetPitch();
    int GetAz();
    int GetOffset();
    int GetFilter_DryFX();
    int GetFilter_WetFX();
    int GetFilter_LoPass();
    int GetFilter_HiPass();
    int GetRefCount();
    // PC 004ADFA0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004ADFB0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004ADFC0
    AEMS_StichStatic(int type, int iD, int vol, int pitch, int az, int offset, int filter_DryFX, int filter_WetFX, int filter_LoPass, int filter_HiPass) {
        SetType(type);
        SetID(iD);
        SetVol(vol);
        SetPitch(pitch);
        SetAz(az);
        SetOffset(offset);
        SetFilter_DryFX(filter_DryFX);
        SetFilter_WetFX(filter_WetFX);
        SetFilter_LoPass(filter_LoPass);
        SetFilter_HiPass(filter_HiPass);
        Result result = Class::CreateInstance(&gAEMS_StichStaticHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gAEMS_StichStaticHandle.Set(&AEMS_StichStaticId);
            Class::CreateInstance(&gAEMS_StichStaticHandle, &mData, &mpClass);
        }
    }
    // PC 004AE110
    ~AEMS_StichStatic() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004AE120
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichStaticStruct mData;
    AEMS_StichStatic(const AEMS_StichStatic &);
    AEMS_StichStatic &operator=(const AEMS_StichStatic &);
};


static_assert(sizeof(AEMS_StichCollisionStruct) == 40, "PC AEMS_StichCollision parameters");
static_assert(sizeof(AEMS_StichCollision) == 44, "PC AEMS_StichCollision allocation");
static_assert(sizeof(AEMS_StichWooshStruct) == 40, "PC AEMS_StichWoosh parameters");
static_assert(sizeof(AEMS_StichWoosh) == 44, "PC AEMS_StichWoosh allocation");
static_assert(sizeof(AEMS_StichStaticStruct) == 40, "PC AEMS_StichStatic parameters");
static_assert(sizeof(AEMS_StichStatic) == 44, "PC AEMS_StichStatic allocation");
} // namespace Csis


inline int Csis::AEMS_StichCollision::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::AEMS_StichWoosh::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::AEMS_StichStatic::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {

inline Result PcRegisterStitchBindings()
{
    int result = static_cast<int>(gAEMS_StichCollisionHandle.Set(&AEMS_StichCollisionId));
    result |= static_cast<int>(gAEMS_StichWooshHandle.Set(&AEMS_StichWooshId));
    result |= static_cast<int>(gAEMS_StichStaticHandle.Set(&AEMS_StichStaticId));
    return static_cast<Result>(result);
}
}
