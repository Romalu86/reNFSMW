#pragma once
#include "FE_AEMS.h"

namespace Csis {

extern InterfaceId SIRENId;
extern ClassHandle gSIRENHandle;
struct SIRENStruct {
    int vOL;
    int pITCH_OFFS;
    int pAN;
    int dISTANCE;
    int tYPE;
    int loPass;
    int hiPass;
    int dry_FX;
    int wet_FX;
};
class SIREN {
public:
    // PC 004D62C0
    void SetVOL(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL = x;
    }
    // PC 004D62F0
    void SetPITCH_OFFS(int x) {
        if (x < -16384) {
            x = -16384;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pITCH_OFFS = x;
    }
    // PC 004D6320
    void SetPAN(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.pAN = x;
    }
    // PC 004D6350
    void SetDISTANCE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.dISTANCE = x;
    }
    // PC 004D6380
    void SetTYPE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 7) {
            x = 7;
        }
        mData.tYPE = x;
    }
    // PC 004D63A0
    void SetLoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.loPass = x;
    }
    // PC 004D63D0
    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }
    // PC 004D6400
    void SetDry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.dry_FX = x;
    }
    // PC 004D6430
    void SetWet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.wet_FX = x;
    }
    int GetVOL();
    int GetPITCH_OFFS();
    int GetPAN();
    int GetDISTANCE();
    int GetTYPE();
    int GetLoPass();
    int GetHiPass();
    int GetDry_FX();
    int GetWet_FX();
    int GetRefCount();
    // PC 004D6460
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D6470
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D6480
    SIREN(int vOL, int pITCH_OFFS, int pAN, int dISTANCE, int tYPE, int loPass, int hiPass, int dry_FX, int wet_FX) {
        SetVOL(vOL);
        SetPITCH_OFFS(pITCH_OFFS);
        SetPAN(pAN);
        SetDISTANCE(dISTANCE);
        SetTYPE(tYPE);
        SetLoPass(loPass);
        SetHiPass(hiPass);
        SetDry_FX(dry_FX);
        SetWet_FX(wet_FX);
        Result result = Class::CreateInstance(&gSIRENHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gSIRENHandle.Set(&SIRENId);
            Class::CreateInstance(&gSIRENHandle, &mData, &mpClass);
        }
    }
    // PC 004D65C0
    ~SIREN() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D65D0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    SIRENStruct mData;
    SIREN(const SIREN &);
    SIREN &operator=(const SIREN &);
};


static_assert(sizeof(SIRENStruct) == 36, "PC SIREN parameters");
static_assert(sizeof(SIREN) == 40, "PC SIREN allocation");
} // namespace Csis

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {
extern InterfaceId gPcSIREN_BEDId;
extern ClassHandle gPcSIREN_BEDHandle;
inline Result PcRegisterSirenBindings()
{
    int result = static_cast<int>(gSIRENHandle.Set(&SIRENId));
    result |= static_cast<int>(gPcSIREN_BEDHandle.Set(&gPcSIREN_BEDId));
    return static_cast<Result>(result);
}
}
