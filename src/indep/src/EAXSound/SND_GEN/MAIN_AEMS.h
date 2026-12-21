#pragma once
#include "FE_AEMS.h"

namespace Csis {

extern InterfaceId FX_RadarId;
extern ClassHandle gFX_RadarHandle;
struct FX_RadarStruct {
    int iD;
    int volume;
    int pitch_Offset;
    int intensity;
    int stop;
};
class FX_Radar {
public:
    // PC 004ACDF0
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }
    // PC 004ACE20
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004ACE50
    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }
    // PC 004ACE80
    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.intensity = x;
    }
    // PC 004ACEB0
    void SetStop(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.stop = x;
    }
    int GetID();
    int GetVolume();
    int GetPitch_Offset();
    int GetIntensity();
    int GetStop();
    int GetRefCount();
    // PC 004ACEF0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004ACF00
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004ACF10
    FX_Radar(int iD, int volume, int pitch_Offset, int intensity, int stop) {
        SetID(iD);
        SetVolume(volume);
        SetPitch_Offset(pitch_Offset);
        SetIntensity(intensity);
        SetStop(stop);
        Result result = Class::CreateInstance(&gFX_RadarHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_RadarHandle.Set(&FX_RadarId);
            Class::CreateInstance(&gFX_RadarHandle, &mData, &mpClass);
        }
    }
    // PC 004ACFE0
    ~FX_Radar() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    void CommitMemberData();
private:
    Class *mpClass;
    FX_RadarStruct mData;
    FX_Radar(const FX_Radar &);
    FX_Radar &operator=(const FX_Radar &);
};

extern InterfaceId FX_NITROUSId;
extern ClassHandle gFX_NITROUSHandle;
struct FX_NITROUSStruct {
    int nIT_ID;
    int nIT_volume;
    int nIT_azimuth;
    int nIT_STOP;
    int pitch;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_NITROUS {
public:
    // PC 004D65F0
    void SetNIT_ID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2) {
            x = 2;
        }
        mData.nIT_ID = x;
    }
    // PC 004D6610
    void SetNIT_volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.nIT_volume = x;
    }
    // PC 004D6640
    void SetNIT_azimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.nIT_azimuth = x;
    }
    // PC 004D6670
    void SetNIT_STOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.nIT_STOP = x;
    }
    // PC 004D6690
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pitch = x;
    }
    // PC 004D66C0
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D66F0
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D6720
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D6750
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetNIT_ID();
    int GetNIT_volume();
    int GetNIT_azimuth();
    int GetNIT_STOP();
    int GetPitch();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D67A0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D67B0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D67C0
    FX_NITROUS(int nIT_ID, int nIT_volume, int nIT_azimuth, int nIT_STOP, int pitch, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetNIT_ID(nIT_ID);
        SetNIT_volume(nIT_volume);
        SetNIT_azimuth(nIT_azimuth);
        SetNIT_STOP(nIT_STOP);
        SetPitch(pitch);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_NITROUSHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_NITROUSHandle.Set(&FX_NITROUSId);
            Class::CreateInstance(&gFX_NITROUSHandle, &mData, &mpClass);
        }
    }
    // PC 004D68F0
    ~FX_NITROUS() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D6900
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_NITROUSStruct mData;
    FX_NITROUS(const FX_NITROUS &);
    FX_NITROUS &operator=(const FX_NITROUS &);
};

extern InterfaceId FX_PURGEId;
extern ClassHandle gFX_PURGEHandle;
struct FX_PURGEStruct {
    int pURGE_volume;
    int pURGE_azimuth;
    int pURGE_STOP;
    int pURGE_pitch;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_PURGE {
public:
    // PC 004D6920
    void SetPURGE_volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.pURGE_volume = x;
    }
    // PC 004D6950
    void SetPURGE_azimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.pURGE_azimuth = x;
    }
    // PC 004D6980
    void SetPURGE_STOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.pURGE_STOP = x;
    }
    // PC 004D69A0
    void SetPURGE_pitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pURGE_pitch = x;
    }
    // PC 004D69D0
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D6A00
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D6A30
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D6A60
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetPURGE_volume();
    int GetPURGE_azimuth();
    int GetPURGE_STOP();
    int GetPURGE_pitch();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D6AB0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D6AC0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D6AD0
    FX_PURGE(int pURGE_volume, int pURGE_azimuth, int pURGE_STOP, int pURGE_pitch, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetPURGE_volume(pURGE_volume);
        SetPURGE_azimuth(pURGE_azimuth);
        SetPURGE_STOP(pURGE_STOP);
        SetPURGE_pitch(pURGE_pitch);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_PURGEHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_PURGEHandle.Set(&FX_PURGEId);
            Class::CreateInstance(&gFX_PURGEHandle, &mData, &mpClass);
        }
    }
    // PC 004D6BF0
    ~FX_PURGE() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D6C00
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_PURGEStruct mData;
    FX_PURGE(const FX_PURGE &);
    FX_PURGE &operator=(const FX_PURGE &);
};
enum FXSHIFTING01TypeType { FXSHIFTING01TYPETYPE_SHIFT = 0, FXSHIFTING01TYPETYPE_ATTACK_ = 1 };

extern InterfaceId FX_SHIFTING_01Id;
extern ClassHandle gFX_SHIFTING_01Handle;
struct FX_SHIFTING_01Struct {
    int id;
    int volume;
    int pitch;
    int azimuth;
    FXSHIFTING01TypeType type;
    int cAM;
};
class FX_SHIFTING_01 {
public:
    // PC 004D6C20
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2) {
            x = 2;
        }
        mData.id = x;
    }
    // PC 004D6C40
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D6C70
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }
    // PC 004D6CA0
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D6CD0
    void SetType(FXSHIFTING01TypeType x) {
        if (x < static_cast<FXSHIFTING01TypeType>(0)) {
            x = static_cast<FXSHIFTING01TypeType>(0);
        } else if (x > static_cast<FXSHIFTING01TypeType>(2)) {
            x = static_cast<FXSHIFTING01TypeType>(2);
        }
        mData.type = x;
    }
    // PC 004D6CF0
    void SetCAM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.cAM = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    FXSHIFTING01TypeType GetType();
    int GetCAM();
    int GetRefCount();
    // PC 004D6D30
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D6D40
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D6D50
    FX_SHIFTING_01(int id, int volume, int pitch, int azimuth, FXSHIFTING01TypeType type, int cAM) {
        SetId(id);
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        SetType(type);
        SetCAM(cAM);
        Result result = Class::CreateInstance(&gFX_SHIFTING_01Handle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_SHIFTING_01Handle.Set(&FX_SHIFTING_01Id);
            Class::CreateInstance(&gFX_SHIFTING_01Handle, &mData, &mpClass);
        }
    }
    // PC 004D6E30
    ~FX_SHIFTING_01() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D6E40
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_SHIFTING_01Struct mData;
    FX_SHIFTING_01(const FX_SHIFTING_01 &);
    FX_SHIFTING_01 &operator=(const FX_SHIFTING_01 &);
};

extern InterfaceId FX_SKIDId;
extern ClassHandle gFX_SKIDHandle;
struct FX_SKIDStruct {
    int vOL_Fwd;
    int vOL_Side;
    int vOL_Back;
    int azimuth;
    int tYPE;
    int pITCH_OFFSET;
    int hOP;
    int sPEED;
    int oPPOS_Side;
    int uNDERSTEER;
    int oVERSTEER;
    int surface;
    int front_FB;
    int front_LR;
    int front_Load;
    int back_FB;
    int back_LR;
    int back_Load;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_SKID {
public:
    // PC 004D6E60
    void SetVOL_Fwd(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Fwd = x;
    }
    // PC 004D6E90
    void SetVOL_Side(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Side = x;
    }
    // PC 004D6EC0
    void SetVOL_Back(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Back = x;
    }
    // PC 004D6EF0
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D6F20
    void SetTYPE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 3) {
            x = 3;
        }
        mData.tYPE = x;
    }
    // PC 004D6F40
    void SetPITCH_OFFSET(int x) {
        if (x < -16384) {
            x = -16384;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pITCH_OFFSET = x;
    }
    // PC 004D6F70
    void SetHOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.hOP = x;
    }
    // PC 004D6FA0
    void SetSPEED(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1000) {
            x = 1000;
        }
        mData.sPEED = x;
    }
    // PC 004D6FD0
    void SetOPPOS_Side(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.oPPOS_Side = x;
    }
    // PC 004D7000
    void SetUNDERSTEER(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.uNDERSTEER = x;
    }
    // PC 004D7030
    void SetOVERSTEER(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.oVERSTEER = x;
    }
    // PC 004D7060
    void SetSurface(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 5) {
            x = 5;
        }
        mData.surface = x;
    }
    // PC 004D7080
    void SetFront_FB(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_FB = x;
    }
    // PC 004D70C0
    void SetFront_LR(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_LR = x;
    }
    // PC 004D7100
    void SetFront_Load(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_Load = x;
    }
    // PC 004D7130
    void SetBack_FB(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_FB = x;
    }
    // PC 004D7170
    void SetBack_LR(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_LR = x;
    }
    // PC 004D71B0
    void SetBack_Load(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_Load = x;
    }
    // PC 004D71E0
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D7210
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D7240
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D7270
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetVOL_Fwd();
    int GetVOL_Side();
    int GetVOL_Back();
    int GetAzimuth();
    int GetTYPE();
    int GetPITCH_OFFSET();
    int GetHOP();
    int GetSPEED();
    int GetOPPOS_Side();
    int GetUNDERSTEER();
    int GetOVERSTEER();
    int GetSurface();
    int GetFront_FB();
    int GetFront_LR();
    int GetFront_Load();
    int GetBack_FB();
    int GetBack_LR();
    int GetBack_Load();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D72C0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D72D0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D72E0
    FX_SKID(int vOL_Fwd, int vOL_Side, int vOL_Back, int azimuth, int tYPE, int pITCH_OFFSET, int hOP, int sPEED, int oPPOS_Side, int uNDERSTEER, int oVERSTEER, int surface, int front_FB, int front_LR, int front_Load, int back_FB, int back_LR, int back_Load, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetVOL_Fwd(vOL_Fwd);
        SetVOL_Side(vOL_Side);
        SetVOL_Back(vOL_Back);
        SetAzimuth(azimuth);
        SetTYPE(tYPE);
        SetPITCH_OFFSET(pITCH_OFFSET);
        SetHOP(hOP);
        SetSPEED(sPEED);
        SetOPPOS_Side(oPPOS_Side);
        SetUNDERSTEER(uNDERSTEER);
        SetOVERSTEER(oVERSTEER);
        SetSurface(surface);
        SetFront_FB(front_FB);
        SetFront_LR(front_LR);
        SetFront_Load(front_Load);
        SetBack_FB(back_FB);
        SetBack_LR(back_LR);
        SetBack_Load(back_Load);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_SKIDHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_SKIDHandle.Set(&FX_SKIDId);
            Class::CreateInstance(&gFX_SKIDHandle, &mData, &mpClass);
        }
    }
    // PC 004D7590
    ~FX_SKID() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D75A0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_SKIDStruct mData;
    FX_SKID(const FX_SKID &);
    FX_SKID &operator=(const FX_SKID &);
};

extern InterfaceId FX_HelicopterId;
extern ClassHandle gFX_HelicopterHandle;
struct FX_HelicopterStruct {
    int hELI_ID;
    int hELI_Pitch_Offset;
    int hELI_Stop;
    int hELI_Volume;
    int hELI_Azmuth;
    int hELI_Speed;
    int hELI_Distance;
    int hELI_LowPass;
    int hELI_HiPass;
    int hELI_FX_Dry;
    int hELI_FX_Wet;
    int hELI_Rotation;
};
class FX_Helicopter {
public:
    // PC 004D75C0
    void SetHELI_ID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_ID = x;
    }
    // PC 004D75F0
    void SetHELI_Pitch_Offset(int x) {
        if (x < -8192) {
            x = -8192;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.hELI_Pitch_Offset = x;
    }
    // PC 004D7620
    void SetHELI_Stop(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.hELI_Stop = x;
    }
    // PC 004D7640
    void SetHELI_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_Volume = x;
    }
    // PC 004D7670
    void SetHELI_Azmuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.hELI_Azmuth = x;
    }
    // PC 004D76A0
    void SetHELI_Speed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.hELI_Speed = x;
    }
    // PC 004D76D0
    void SetHELI_Distance(int x) {
        if (x < -100) {
            x = -100;
        } else if (x > 100) {
            x = 100;
        }
        mData.hELI_Distance = x;
    }
    // PC 004D7700
    void SetHELI_LowPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hELI_LowPass = x;
    }
    // PC 004D7730
    void SetHELI_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hELI_HiPass = x;
    }
    // PC 004D7760
    void SetHELI_FX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_FX_Dry = x;
    }
    // PC 004D7790
    void SetHELI_FX_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_FX_Wet = x;
    }
    // PC 004D77C0
    void SetHELI_Rotation(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.hELI_Rotation = x;
    }
    int GetHELI_ID();
    int GetHELI_Pitch_Offset();
    int GetHELI_Stop();
    int GetHELI_Volume();
    int GetHELI_Azmuth();
    int GetHELI_Speed();
    int GetHELI_Distance();
    int GetHELI_LowPass();
    int GetHELI_HiPass();
    int GetHELI_FX_Dry();
    int GetHELI_FX_Wet();
    int GetHELI_Rotation();
    int GetRefCount();
    // PC 004D77F0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D7800
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D7810
    FX_Helicopter(int hELI_ID, int hELI_Pitch_Offset, int hELI_Stop, int hELI_Volume, int hELI_Azmuth, int hELI_Speed, int hELI_Distance, int hELI_LowPass, int hELI_HiPass, int hELI_FX_Dry, int hELI_FX_Wet, int hELI_Rotation) {
        SetHELI_ID(hELI_ID);
        SetHELI_Pitch_Offset(hELI_Pitch_Offset);
        SetHELI_Stop(hELI_Stop);
        SetHELI_Volume(hELI_Volume);
        SetHELI_Azmuth(hELI_Azmuth);
        SetHELI_Speed(hELI_Speed);
        SetHELI_Distance(hELI_Distance);
        SetHELI_LowPass(hELI_LowPass);
        SetHELI_HiPass(hELI_HiPass);
        SetHELI_FX_Dry(hELI_FX_Dry);
        SetHELI_FX_Wet(hELI_FX_Wet);
        SetHELI_Rotation(hELI_Rotation);
        Result result = Class::CreateInstance(&gFX_HelicopterHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_HelicopterHandle.Set(&FX_HelicopterId);
            Class::CreateInstance(&gFX_HelicopterHandle, &mData, &mpClass);
        }
    }
    // PC 004D79A0
    ~FX_Helicopter() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D79B0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_HelicopterStruct mData;
    FX_Helicopter(const FX_Helicopter &);
    FX_Helicopter &operator=(const FX_Helicopter &);
};

extern InterfaceId FX_WeatherId;
extern ClassHandle gFX_WeatherHandle;
struct FX_WeatherStruct {
    int hood_Rain;
    int hood_Rain_Vol_Substract;
    int volume;
    int width;
    int pitch_Offset;
    int rain_on_off;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_Weather {
public:
    // PC 004D79D0
    void SetHood_Rain(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 3) {
            x = 3;
        }
        mData.hood_Rain = x;
    }
    // PC 004D79F0
    void SetHood_Rain_Vol_Substract(int x) {
        if (x < -32767) {
            x = -32767;
        } else if (x > 0) {
            x = 0;
        }
        mData.hood_Rain_Vol_Substract = x;
    }
    // PC 004D7A20
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D7A50
    void SetWidth(int x) {
        if (x < -12000) {
            x = -12000;
        } else if (x > 19000) {
            x = 19000;
        }
        mData.width = x;
    }
    // PC 004D7A80
    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }
    // PC 004D7AB0
    void SetRain_on_off(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.rain_on_off = x;
    }
    // PC 004D7AD0
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D7B00
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D7B30
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D7B60
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetHood_Rain();
    int GetHood_Rain_Vol_Substract();
    int GetVolume();
    int GetWidth();
    int GetPitch_Offset();
    int GetRain_on_off();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D7BB0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D7BC0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D7BD0
    FX_Weather(int hood_Rain, int hood_Rain_Vol_Substract, int volume, int width, int pitch_Offset, int rain_on_off, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetHood_Rain(hood_Rain);
        SetHood_Rain_Vol_Substract(hood_Rain_Vol_Substract);
        SetVolume(volume);
        SetWidth(width);
        SetPitch_Offset(pitch_Offset);
        SetRain_on_off(rain_on_off);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_WeatherHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_WeatherHandle.Set(&FX_WeatherId);
            Class::CreateInstance(&gFX_WeatherHandle, &mData, &mpClass);
        }
    }
    // PC 004D7D30
    ~FX_Weather() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D7D40
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_WeatherStruct mData;
    FX_Weather(const FX_Weather &);
    FX_Weather &operator=(const FX_Weather &);
};

extern InterfaceId FX_CameraId;
extern ClassHandle gFX_CameraHandle;
struct FX_CameraStruct {
    int iD;
    int volume;
    int width;
    int pitch_Offset;
    int cam_beep;
    int cam_beep_Volume;
    int cam_whine;
    int cam_whine_Volume;
};
class FX_Camera {
public:
    // PC 004D7D60
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }
    // PC 004D7D90
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D7DC0
    void SetWidth(int x) {
        if (x < -11999) {
            x = -11999;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.width = x;
    }
    // PC 004D7DF0
    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }
    // PC 004D7E20
    void SetCam_beep(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.cam_beep = x;
    }
    // PC 004D7E40
    void SetCam_beep_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.cam_beep_Volume = x;
    }
    // PC 004D7E70
    void SetCam_whine(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.cam_whine = x;
    }
    // PC 004D7E90
    void SetCam_whine_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.cam_whine_Volume = x;
    }
    int GetID();
    int GetVolume();
    int GetWidth();
    int GetPitch_Offset();
    int GetCam_beep();
    int GetCam_beep_Volume();
    int GetCam_whine();
    int GetCam_whine_Volume();
    int GetRefCount();
    // PC 004D7EE0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D7EF0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D7F00
    FX_Camera(int iD, int volume, int width, int pitch_Offset, int cam_beep, int cam_beep_Volume, int cam_whine, int cam_whine_Volume) {
        SetID(iD);
        SetVolume(volume);
        SetWidth(width);
        SetPitch_Offset(pitch_Offset);
        SetCam_beep(cam_beep);
        SetCam_beep_Volume(cam_beep_Volume);
        SetCam_whine(cam_whine);
        SetCam_whine_Volume(cam_whine_Volume);
        Result result = Class::CreateInstance(&gFX_CameraHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_CameraHandle.Set(&FX_CameraId);
            Class::CreateInstance(&gFX_CameraHandle, &mData, &mpClass);
        }
    }
    // PC 004D8020
    ~FX_Camera() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D8030
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_CameraStruct mData;
    FX_Camera(const FX_Camera &);
    FX_Camera &operator=(const FX_Camera &);
};

extern InterfaceId FX_UVESId;
extern ClassHandle gFX_UVESHandle;
struct FX_UVESStruct {
    int iD;
    int volume;
    int width;
    int pitch_Offset;
    int intensity;
    int stop;
};
class FX_UVES {
public:
    // PC 004D8050
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }
    // PC 004D8080
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D80B0
    void SetWidth(int x) {
        if (x < -11999) {
            x = -11999;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.width = x;
    }
    // PC 004D80E0
    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }
    // PC 004D8110
    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.intensity = x;
    }
    // PC 004D8140
    void SetStop(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.stop = x;
    }
    int GetID();
    int GetVolume();
    int GetWidth();
    int GetPitch_Offset();
    int GetIntensity();
    int GetStop();
    int GetRefCount();
    // PC 004D8180
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D8190
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D81A0
    FX_UVES(int iD, int volume, int width, int pitch_Offset, int intensity, int stop) {
        SetID(iD);
        SetVolume(volume);
        SetWidth(width);
        SetPitch_Offset(pitch_Offset);
        SetIntensity(intensity);
        SetStop(stop);
        Result result = Class::CreateInstance(&gFX_UVESHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_UVESHandle.Set(&FX_UVESId);
            Class::CreateInstance(&gFX_UVESHandle, &mData, &mpClass);
        }
    }
    // PC 004D8290
    ~FX_UVES() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D82A0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_UVESStruct mData;
    FX_UVES(const FX_UVES &);
    FX_UVES &operator=(const FX_UVES &);
};

extern InterfaceId FX_ScrapeId;
extern ClassHandle gFX_ScrapeHandle;
struct FX_ScrapeStruct {
    int volume;
    int pitch;
    int azimuth;
    int terrain_type;
    int impulse_magnitude;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_Scrape {
public:
    // PC 004D82C0
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D82F0
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 9000) {
            x = 9000;
        }
        mData.pitch = x;
    }
    // PC 004D8320
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D8350
    void SetTerrain_type(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.terrain_type = x;
    }
    // PC 004D8370
    void SetImpulse_magnitude(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.impulse_magnitude = x;
    }
    // PC 004D8390
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D83C0
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D83F0
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D8420
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    int GetTerrain_type();
    int GetImpulse_magnitude();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D8450
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D8460
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D8470
    FX_Scrape(int volume, int pitch, int azimuth, int terrain_type, int impulse_magnitude, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        SetTerrain_type(terrain_type);
        SetImpulse_magnitude(impulse_magnitude);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_ScrapeHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_ScrapeHandle.Set(&FX_ScrapeId);
            Class::CreateInstance(&gFX_ScrapeHandle, &mData, &mpClass);
        }
    }
    // PC 004D85A0
    ~FX_Scrape() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D85B0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_ScrapeStruct mData;
    FX_Scrape(const FX_Scrape &);
    FX_Scrape &operator=(const FX_Scrape &);
};


static_assert(sizeof(FX_RadarStruct) == 20, "PC FX_Radar parameters");
static_assert(sizeof(FX_Radar) == 24, "PC FX_Radar allocation");
static_assert(sizeof(FX_NITROUSStruct) == 36, "PC FX_NITROUS parameters");
static_assert(sizeof(FX_NITROUS) == 40, "PC FX_NITROUS allocation");
static_assert(sizeof(FX_PURGEStruct) == 32, "PC FX_PURGE parameters");
static_assert(sizeof(FX_PURGE) == 36, "PC FX_PURGE allocation");
static_assert(sizeof(FX_SHIFTING_01Struct) == 24, "PC FX_SHIFTING_01 parameters");
static_assert(sizeof(FX_SHIFTING_01) == 28, "PC FX_SHIFTING_01 allocation");
static_assert(sizeof(FX_SKIDStruct) == 88, "PC FX_SKID parameters");
static_assert(sizeof(FX_SKID) == 92, "PC FX_SKID allocation");
static_assert(sizeof(FX_HelicopterStruct) == 48, "PC FX_Helicopter parameters");
static_assert(sizeof(FX_Helicopter) == 52, "PC FX_Helicopter allocation");
static_assert(sizeof(FX_WeatherStruct) == 40, "PC FX_Weather parameters");
static_assert(sizeof(FX_Weather) == 44, "PC FX_Weather allocation");
static_assert(sizeof(FX_CameraStruct) == 32, "PC FX_Camera parameters");
static_assert(sizeof(FX_Camera) == 36, "PC FX_Camera allocation");
static_assert(sizeof(FX_UVESStruct) == 24, "PC FX_UVES parameters");
static_assert(sizeof(FX_UVES) == 28, "PC FX_UVES allocation");
static_assert(sizeof(FX_ScrapeStruct) == 36, "PC FX_Scrape parameters");
static_assert(sizeof(FX_Scrape) == 40, "PC FX_Scrape allocation");
} // namespace Csis


inline int Csis::FX_Radar::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_NITROUS::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_PURGE::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_SHIFTING_01::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_SKID::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_SKID::GetFront_FB()
{
    return mData.front_FB;
}


inline int Csis::FX_SKID::GetFront_LR()
{
    return mData.front_LR;
}


inline int Csis::FX_SKID::GetBack_FB()
{
    return mData.back_FB;
}


inline int Csis::FX_SKID::GetBack_LR()
{
    return mData.back_LR;
}


inline int Csis::FX_Weather::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_Camera::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_UVES::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}

// Original generated class subset. Only the original Class* at offset0 and
// explicit destruction boundaries are needed here; allocating ABI stays open.
namespace Csis {
struct FX_HydraulicStruct { int hYD_ID; int hYD_PITCH_OFFSET; int hYD_STOP; int hYD_Up_Down; int hYD_volume; int hYD_azimuth; };
extern InterfaceId gPcFX_HydraulicId;
extern ClassHandle gPcFX_HydraulicHandle;
class FX_Hydraulic {
public:
    void SetHYD_ID(int value) { if (value < 0) value = 0; else if (value > 32767) value = 32767; mData.hYD_ID = value; }
    void SetHYD_PITCH_OFFSET(int value) { if (value < -8192) value = -8192; else if (value > 8192) value = 8192; mData.hYD_PITCH_OFFSET = value; }
    void SetHYD_STOP(int value) { if (value < 0) value = 0; else if (value > 1) value = 1; mData.hYD_STOP = value; }
    void SetHYD_Up_Down(int value) { if (value < 1) value = 1; else if (value > 2) value = 2; mData.hYD_Up_Down = value; }
    void SetHYD_volume(int value) { if (value < 0) value = 0; else if (value > 32767) value = 32767; mData.hYD_volume = value; }
    void SetHYD_azimuth(int value) { if (value < 0) value = 0; else if (value > 65535) value = 65535; mData.hYD_azimuth = value; }
    static void* operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    ~FX_Hydraulic();
    static void operator delete(void* memory);
    FX_Hydraulic(int hYD_ID, int hYD_PITCH_OFFSET, int hYD_STOP, int hYD_Up_Down, int hYD_volume, int hYD_azimuth)
    {
        SetHYD_ID(hYD_ID);
        SetHYD_PITCH_OFFSET(hYD_PITCH_OFFSET);
        SetHYD_STOP(hYD_STOP);
        SetHYD_Up_Down(hYD_Up_Down);
        SetHYD_volume(hYD_volume);
        SetHYD_azimuth(hYD_azimuth);
        if (Class::CreateInstance(&gPcFX_HydraulicHandle, &mData, &mpClass) < RESULT_OK) {
            gPcFX_HydraulicHandle.Set(&gPcFX_HydraulicId);
            Class::CreateInstance(&gPcFX_HydraulicHandle, &mData, &mpClass);
        }
    }
private:
    Class* mpClass;
    FX_HydraulicStruct mData;
    FX_Hydraulic(const FX_Hydraulic&);
    FX_Hydraulic& operator=(const FX_Hydraulic&);
};
static_assert(sizeof(FX_Hydraulic) == 28, "native generated Csis object size");

}


inline Csis::FX_Hydraulic::~FX_Hydraulic()
{
    if (mpClass) mpClass->Release();
}


inline void Csis::FX_Hydraulic::operator delete(void* memory)
{
    Csis::System::Free(memory);
}

// R26 original private layout and complete PC hydraulic companion bodies.
namespace Csis {
struct FX_Hydr_BounceStruct { int hYD_ID; int hYD_PITCH_OFFSET; int hYD_volume; int hYD_azimuth; };
extern InterfaceId gPcFX_Hydr_BounceId;
extern ClassHandle gPcFX_Hydr_BounceHandle;
class FX_Hydr_Bounce {
public:
    void SetHYD_ID(int value) { if (value < 0) value = 0; else if (value > 32767) value = 32767; mData.hYD_ID = value; }
    void SetHYD_PITCH_OFFSET(int value) { if (value < -8192) value = -8192; else if (value > 8192) value = 8192; mData.hYD_PITCH_OFFSET = value; }
    void SetHYD_volume(int value) { if (value < 0) value = 0; else if (value > 32767) value = 32767; mData.hYD_volume = value; }
    void SetHYD_azimuth(int value) { if (value < 0) value = 0; else if (value > 65535) value = 65535; mData.hYD_azimuth = value; }
    static void* operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    ~FX_Hydr_Bounce();
    static void operator delete(void* memory) { System::Free(memory); }
    FX_Hydr_Bounce(int hYD_ID, int hYD_PITCH_OFFSET, int hYD_volume, int hYD_azimuth)
    {
        SetHYD_ID(hYD_ID);
        SetHYD_PITCH_OFFSET(hYD_PITCH_OFFSET);
        SetHYD_volume(hYD_volume);
        SetHYD_azimuth(hYD_azimuth);
        if (Class::CreateInstance(&gPcFX_Hydr_BounceHandle, &mData, &mpClass) < RESULT_OK) {
            gPcFX_Hydr_BounceHandle.Set(&gPcFX_Hydr_BounceId);
            Class::CreateInstance(&gPcFX_Hydr_BounceHandle, &mData, &mpClass);
        }
    }
private:
    Class* mpClass;
    FX_Hydr_BounceStruct mData;
    FX_Hydr_Bounce(const FX_Hydr_Bounce&);
    FX_Hydr_Bounce& operator=(const FX_Hydr_Bounce&);
};
static_assert(sizeof(FX_Hydr_Bounce) == 20, "native generated Csis object size");
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {
extern InterfaceId gPcFX_SPARKCHATTERId;
extern ClassHandle gPcFX_SPARKCHATTERHandle;
inline Result PcRegisterMainEffectsBindings()
{
    int result = static_cast<int>(gFX_NITROUSHandle.Set(&FX_NITROUSId));
    result |= static_cast<int>(gFX_PURGEHandle.Set(&FX_PURGEId));
    result |= static_cast<int>(gFX_SHIFTING_01Handle.Set(&FX_SHIFTING_01Id));
    result |= static_cast<int>(gPcFX_SPARKCHATTERHandle.Set(&gPcFX_SPARKCHATTERId));
    result |= static_cast<int>(gFX_SKIDHandle.Set(&FX_SKIDId));
    result |= static_cast<int>(gPcFX_HydraulicHandle.Set(&gPcFX_HydraulicId));
    result |= static_cast<int>(gFX_HelicopterHandle.Set(&FX_HelicopterId));
    result |= static_cast<int>(gPcFX_Hydr_BounceHandle.Set(&gPcFX_Hydr_BounceId));
    result |= static_cast<int>(gFX_WeatherHandle.Set(&FX_WeatherId));
    result |= static_cast<int>(gFX_CameraHandle.Set(&FX_CameraId));
    result |= static_cast<int>(gFX_UVESHandle.Set(&FX_UVESId));
    result |= static_cast<int>(gFX_RadarHandle.Set(&FX_RadarId));
    result |= static_cast<int>(gFX_ScrapeHandle.Set(&FX_ScrapeId));
    return static_cast<Result>(result);
}
}
