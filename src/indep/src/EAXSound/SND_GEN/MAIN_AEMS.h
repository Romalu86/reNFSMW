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

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }

    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.intensity = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_Radar() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    void CommitMemberData();
private:
    Class *mpClass;
    FX_RadarStruct mData;
    FX_Radar(const FX_Radar & fX_Radar);
    FX_Radar &operator=(const FX_Radar & other);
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

    void SetNIT_ID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2) {
            x = 2;
        }
        mData.nIT_ID = x;
    }

    void SetNIT_volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.nIT_volume = x;
    }

    void SetNIT_azimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.nIT_azimuth = x;
    }

    void SetNIT_STOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.nIT_STOP = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pitch = x;
    }

    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }

    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }

    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_NITROUS() {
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
    FX_NITROUSStruct mData;
    FX_NITROUS(const FX_NITROUS & fx_nitrous);
    FX_NITROUS &operator=(const FX_NITROUS & other);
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

    void SetPURGE_volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.pURGE_volume = x;
    }

    void SetPURGE_azimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.pURGE_azimuth = x;
    }

    void SetPURGE_STOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.pURGE_STOP = x;
    }

    void SetPURGE_pitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pURGE_pitch = x;
    }

    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }

    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }

    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_PURGE() {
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
    FX_PURGEStruct mData;
    FX_PURGE(const FX_PURGE & fx_purge);
    FX_PURGE &operator=(const FX_PURGE & other);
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

    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2) {
            x = 2;
        }
        mData.id = x;
    }

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }

    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }

    void SetType(FXSHIFTING01TypeType x) {
        if (x < static_cast<FXSHIFTING01TypeType>(0)) {
            x = static_cast<FXSHIFTING01TypeType>(0);
        } else if (x > static_cast<FXSHIFTING01TypeType>(2)) {
            x = static_cast<FXSHIFTING01TypeType>(2);
        }
        mData.type = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_SHIFTING_01() {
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
    FX_SHIFTING_01Struct mData;
    FX_SHIFTING_01(const FX_SHIFTING_01 & fx_shifting_01);
    FX_SHIFTING_01 &operator=(const FX_SHIFTING_01 & other);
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

    void SetVOL_Fwd(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Fwd = x;
    }

    void SetVOL_Side(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Side = x;
    }

    void SetVOL_Back(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_Back = x;
    }

    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }

    void SetTYPE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 3) {
            x = 3;
        }
        mData.tYPE = x;
    }

    void SetPITCH_OFFSET(int x) {
        if (x < -16384) {
            x = -16384;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pITCH_OFFSET = x;
    }

    void SetHOP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.hOP = x;
    }

    void SetSPEED(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1000) {
            x = 1000;
        }
        mData.sPEED = x;
    }

    void SetOPPOS_Side(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.oPPOS_Side = x;
    }

    void SetUNDERSTEER(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.uNDERSTEER = x;
    }

    void SetOVERSTEER(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.oVERSTEER = x;
    }

    void SetSurface(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 5) {
            x = 5;
        }
        mData.surface = x;
    }

    void SetFront_FB(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_FB = x;
    }

    void SetFront_LR(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_LR = x;
    }

    void SetFront_Load(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.front_Load = x;
    }

    void SetBack_FB(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_FB = x;
    }

    void SetBack_LR(int x) {
        if (x < -1023) {
            x = -1023;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_LR = x;
    }

    void SetBack_Load(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.back_Load = x;
    }

    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }

    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }

    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_SKID() {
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
    FX_SKIDStruct mData;
    FX_SKID(const FX_SKID & fx_skid);
    FX_SKID &operator=(const FX_SKID & other);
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

    void SetHELI_ID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_ID = x;
    }

    void SetHELI_Pitch_Offset(int x) {
        if (x < -8192) {
            x = -8192;
        } else if (x > 8192) {
            x = 8192;
        }
        mData.hELI_Pitch_Offset = x;
    }

    void SetHELI_Stop(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.hELI_Stop = x;
    }

    void SetHELI_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_Volume = x;
    }

    void SetHELI_Azmuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.hELI_Azmuth = x;
    }

    void SetHELI_Speed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.hELI_Speed = x;
    }

    void SetHELI_Distance(int x) {
        if (x < -100) {
            x = -100;
        } else if (x > 100) {
            x = 100;
        }
        mData.hELI_Distance = x;
    }

    void SetHELI_LowPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hELI_LowPass = x;
    }

    void SetHELI_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hELI_HiPass = x;
    }

    void SetHELI_FX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_FX_Dry = x;
    }

    void SetHELI_FX_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.hELI_FX_Wet = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_Helicopter() {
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
    FX_HelicopterStruct mData;
    FX_Helicopter(const FX_Helicopter & fX_Helicopter);
    FX_Helicopter &operator=(const FX_Helicopter & other);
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

    void SetHood_Rain(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 3) {
            x = 3;
        }
        mData.hood_Rain = x;
    }

    void SetHood_Rain_Vol_Substract(int x) {
        if (x < -32767) {
            x = -32767;
        } else if (x > 0) {
            x = 0;
        }
        mData.hood_Rain_Vol_Substract = x;
    }

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetWidth(int x) {
        if (x < -12000) {
            x = -12000;
        } else if (x > 19000) {
            x = 19000;
        }
        mData.width = x;
    }

    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }

    void SetRain_on_off(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.rain_on_off = x;
    }

    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }

    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }

    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_Weather() {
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
    FX_WeatherStruct mData;
    FX_Weather(const FX_Weather & fX_Weather);
    FX_Weather &operator=(const FX_Weather & other);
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

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetWidth(int x) {
        if (x < -11999) {
            x = -11999;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.width = x;
    }

    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }

    void SetCam_beep(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.cam_beep = x;
    }

    void SetCam_beep_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.cam_beep_Volume = x;
    }

    void SetCam_whine(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.cam_whine = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_Camera() {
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
    FX_CameraStruct mData;
    FX_Camera(const FX_Camera & fX_Camera);
    FX_Camera &operator=(const FX_Camera & other);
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

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.iD = x;
    }

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetWidth(int x) {
        if (x < -11999) {
            x = -11999;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.width = x;
    }

    void SetPitch_Offset(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_Offset = x;
    }

    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.intensity = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_UVES() {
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
    FX_UVESStruct mData;
    FX_UVES(const FX_UVES & fx_uves);
    FX_UVES &operator=(const FX_UVES & other);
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

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 9000) {
            x = 9000;
        }
        mData.pitch = x;
    }

    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }

    void SetTerrain_type(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16) {
            x = 16;
        }
        mData.terrain_type = x;
    }

    void SetImpulse_magnitude(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.impulse_magnitude = x;
    }

    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }

    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }

    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_Scrape() {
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
    FX_ScrapeStruct mData;
    FX_Scrape(const FX_Scrape & fX_Scrape);
    FX_Scrape &operator=(const FX_Scrape & other);
};

}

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
    FX_Hydraulic(const FX_Hydraulic& fX_Hydraulic);
    FX_Hydraulic& operator=(const FX_Hydraulic& other);
};

}

inline Csis::FX_Hydraulic::~FX_Hydraulic()
{
    if (mpClass) mpClass->Release();
}

inline void Csis::FX_Hydraulic::operator delete(void* memory)
{
    Csis::System::Free(memory);
}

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
    FX_Hydr_Bounce(const FX_Hydr_Bounce& fX_Hydr_Bounce);
    FX_Hydr_Bounce& operator=(const FX_Hydr_Bounce& other);
};

}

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
