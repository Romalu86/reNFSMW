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

    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }

    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }

    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }

    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }

    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }

    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }

    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~AEMS_StichCollision() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }

    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichCollisionStruct mData;
    AEMS_StichCollision(const AEMS_StichCollision & aEMS_StichCollision);
    AEMS_StichCollision &operator=(const AEMS_StichCollision & other);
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

    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }

    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }

    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }

    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }

    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }

    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }

    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~AEMS_StichWoosh() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }

    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichWooshStruct mData;
    AEMS_StichWoosh(const AEMS_StichWoosh & aEMS_StichWoosh);
    AEMS_StichWoosh &operator=(const AEMS_StichWoosh & other);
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

    void SetType(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.type = x;
    }

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.iD = x;
    }

    void SetVol(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vol = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.pitch = x;
    }

    void SetAz(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.az = x;
    }

    void SetOffset(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4000) {
            x = 4000;
        }
        mData.offset = x;
    }

    void SetFilter_DryFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_DryFX = x;
    }

    void SetFilter_WetFX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_WetFX = x;
    }

    void SetFilter_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_LoPass = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~AEMS_StichStatic() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }

    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    AEMS_StichStaticStruct mData;
    AEMS_StichStatic(const AEMS_StichStatic & aEMS_StichStatic);
    AEMS_StichStatic &operator=(const AEMS_StichStatic & other);
};

}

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

namespace Csis {

inline Result PcRegisterStitchBindings()
{
    int result = static_cast<int>(gAEMS_StichCollisionHandle.Set(&AEMS_StichCollisionId));
    result |= static_cast<int>(gAEMS_StichWooshHandle.Set(&AEMS_StichWooshId));
    result |= static_cast<int>(gAEMS_StichStaticHandle.Set(&AEMS_StichStaticId));
    return static_cast<Result>(result);
}
}
