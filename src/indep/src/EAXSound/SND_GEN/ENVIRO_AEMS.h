#pragma once
#include "FE_AEMS.h"

namespace Csis {
enum FXROADNOISETypeType { FXROADNOISETYPETYPE_LOOP = 0, FXROADNOISETYPETYPE_TRANSITION_ = 1 };

extern InterfaceId FX_ROADNOISEId;
extern ClassHandle gFX_ROADNOISEHandle;
struct FX_ROADNOISEStruct {
    int id;
    int volume;
    int pitch;
    int azimuth;
    FXROADNOISETypeType type;
    int secondaryNoise;
    int speed;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_ROADNOISE {
public:
    // PC 004D3F60
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
        }
        mData.id = x;
    }
    // PC 004D3F80
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D3FB0
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }
    // PC 004D3FE0
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D4010
    void SetType(FXROADNOISETypeType x) {
        if (x < static_cast<FXROADNOISETypeType>(0)) {
            x = static_cast<FXROADNOISETypeType>(0);
        } else if (x > static_cast<FXROADNOISETypeType>(2)) {
            x = static_cast<FXROADNOISETypeType>(2);
        }
        mData.type = x;
    }
    // PC 004D4030
    void SetSecondaryNoise(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.secondaryNoise = x;
    }
    // PC 004D4050
    void SetSpeed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.speed = x;
    }
    // PC 004D4080
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D40B0
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D40E0
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D4110
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    FXROADNOISETypeType GetType();
    int GetSecondaryNoise();
    int GetSpeed();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D4160
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D4170
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D4180
    FX_ROADNOISE(int id, int volume, int pitch, int azimuth, FXROADNOISETypeType type, int secondaryNoise, int speed, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetId(id);
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        SetType(type);
        SetSecondaryNoise(secondaryNoise);
        SetSpeed(speed);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_ROADNOISEHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_ROADNOISEHandle.Set(&FX_ROADNOISEId);
            Class::CreateInstance(&gFX_ROADNOISEHandle, &mData, &mpClass);
        }
    }
    // PC 004D42F0
    ~FX_ROADNOISE() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D4300
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_ROADNOISEStruct mData;
    FX_ROADNOISE(const FX_ROADNOISE &);
    FX_ROADNOISE &operator=(const FX_ROADNOISE &);
};
enum FXROADNOISETRANSTypeType { FXROADNOISETRANSTYPETYPE_LOOP = 0, FXROADNOISETRANSTYPETYPE_TRANSITION_ = 1 };

extern InterfaceId FX_ROADNOISE_TRANSId;
extern ClassHandle gFX_ROADNOISE_TRANSHandle;
struct FX_ROADNOISE_TRANSStruct {
    int id;
    int volume;
    int pitch;
    int azimuth;
    FXROADNOISETRANSTypeType type;
    int secondaryNoise;
    int speed;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_ROADNOISE_TRANS {
public:
    // PC 004D4320
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
        }
        mData.id = x;
    }
    // PC 004D4340
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D4370
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch = x;
    }
    // PC 004D43A0
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D43D0
    void SetType(FXROADNOISETRANSTypeType x) {
        if (x < static_cast<FXROADNOISETRANSTypeType>(0)) {
            x = static_cast<FXROADNOISETRANSTypeType>(0);
        } else if (x > static_cast<FXROADNOISETRANSTypeType>(2)) {
            x = static_cast<FXROADNOISETRANSTypeType>(2);
        }
        mData.type = x;
    }
    // PC 004D43F0
    void SetSecondaryNoise(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.secondaryNoise = x;
    }
    // PC 004D4410
    void SetSpeed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.speed = x;
    }
    // PC 004D4440
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D4470
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D44A0
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D44D0
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch();
    int GetAzimuth();
    FXROADNOISETRANSTypeType GetType();
    int GetSecondaryNoise();
    int GetSpeed();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D4520
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D4530
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D4540
    FX_ROADNOISE_TRANS(int id, int volume, int pitch, int azimuth, FXROADNOISETRANSTypeType type, int secondaryNoise, int speed, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetId(id);
        SetVolume(volume);
        SetPitch(pitch);
        SetAzimuth(azimuth);
        SetType(type);
        SetSecondaryNoise(secondaryNoise);
        SetSpeed(speed);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_ROADNOISE_TRANSHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_ROADNOISE_TRANSHandle.Set(&FX_ROADNOISE_TRANSId);
            Class::CreateInstance(&gFX_ROADNOISE_TRANSHandle, &mData, &mpClass);
        }
    }
    // PC 004D46B0
    ~FX_ROADNOISE_TRANS() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D46C0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_ROADNOISE_TRANSStruct mData;
    FX_ROADNOISE_TRANS(const FX_ROADNOISE_TRANS &);
    FX_ROADNOISE_TRANS &operator=(const FX_ROADNOISE_TRANS &);
};
enum ENVSTATICTYPEType { ENVSTATICTYPETYPE_ENV_COMMON = 0, ENVSTATICTYPETYPE_ENV_LVLSPECIFIC_ = 1 };

extern InterfaceId ENV_STATICId;
extern ClassHandle gENV_STATICHandle;
struct ENV_STATICStruct {
    int iD;
    int vOLUME;
    int pITCH;
    int aZIMUTH;
    ENVSTATICTYPEType tYPE;
    int loPass;
    int hiPass;
    int fX_Dry;
    int fX_Wet;
};
class ENV_STATIC {
public:
    // PC 004D46E0
    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 50) {
            x = 50;
        }
        mData.iD = x;
    }
    // PC 004D4700
    void SetVOLUME(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOLUME = x;
    }
    // PC 004D4730
    void SetPITCH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pITCH = x;
    }
    // PC 004D4760
    void SetAZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.aZIMUTH = x;
    }
    // PC 004D4790
    void SetTYPE(ENVSTATICTYPEType x) {
        if (x < static_cast<ENVSTATICTYPEType>(0)) {
            x = static_cast<ENVSTATICTYPEType>(0);
        } else if (x > static_cast<ENVSTATICTYPEType>(2)) {
            x = static_cast<ENVSTATICTYPEType>(2);
        }
        mData.tYPE = x;
    }
    // PC 004D47B0
    void SetLoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.loPass = x;
    }
    // PC 004D47E0
    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }
    // PC 004D4810
    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }
    // PC 004D4840
    void SetFX_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Wet = x;
    }
    int GetID();
    int GetVOLUME();
    int GetPITCH();
    int GetAZIMUTH();
    ENVSTATICTYPEType GetTYPE();
    int GetLoPass();
    int GetHiPass();
    int GetFX_Dry();
    int GetFX_Wet();
    int GetRefCount();
    // PC 004D4870
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D4880
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D4890
    ENV_STATIC(int iD, int vOLUME, int pITCH, int aZIMUTH, ENVSTATICTYPEType tYPE, int loPass, int hiPass, int fX_Dry, int fX_Wet) {
        SetID(iD);
        SetVOLUME(vOLUME);
        SetPITCH(pITCH);
        SetAZIMUTH(aZIMUTH);
        SetTYPE(tYPE);
        SetLoPass(loPass);
        SetHiPass(hiPass);
        SetFX_Dry(fX_Dry);
        SetFX_Wet(fX_Wet);
        Result result = Class::CreateInstance(&gENV_STATICHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gENV_STATICHandle.Set(&ENV_STATICId);
            Class::CreateInstance(&gENV_STATICHandle, &mData, &mpClass);
        }
    }
    // PC 004D49C0
    ~ENV_STATIC() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D49D0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    ENV_STATICStruct mData;
    ENV_STATIC(const ENV_STATIC &);
    ENV_STATIC &operator=(const ENV_STATIC &);
};

extern InterfaceId FX_WINDId;
extern ClassHandle gFX_WINDHandle;
struct FX_WINDStruct {
    int pitch;
    int volume_left;
    int volume_right;
    int azimuth_left;
    int azimuth_right;
    int intensity;
    int camera;
    int override_Trigger;
    int rumble_Volume;
    int lowPass;
    int hiPass;
    int fX_Dry;
    int fX_wet;
    int panning_Depth;
};
class FX_WIND {
public:
    // PC 004D49F0
    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pitch = x;
    }
    // PC 004D4A20
    void SetVolume_left(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume_left = x;
    }
    // PC 004D4A50
    void SetVolume_right(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume_right = x;
    }
    // PC 004D4A80
    void SetAzimuth_left(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth_left = x;
    }
    // PC 004D4AB0
    void SetAzimuth_right(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth_right = x;
    }
    // PC 004D4AE0
    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1040) {
            x = 1040;
        }
        mData.intensity = x;
    }
    // PC 004D4B10
    void SetCamera(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.camera = x;
    }
    // PC 004D4B40
    void SetOverride_Trigger(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.override_Trigger = x;
    }
    // PC 004D4B60
    void SetRumble_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rumble_Volume = x;
    }
    // PC 004D4B90
    void SetLowPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.lowPass = x;
    }
    // PC 004D4BC0
    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }
    // PC 004D4BF0
    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }
    // PC 004D4C20
    void SetFX_wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_wet = x;
    }
    // PC 004D4C50
    void SetPanning_Depth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 60) {
            x = 60;
        }
        mData.panning_Depth = x;
    }
    int GetPitch();
    int GetVolume_left();
    int GetVolume_right();
    int GetAzimuth_left();
    int GetAzimuth_right();
    int GetIntensity();
    int GetCamera();
    int GetOverride_Trigger();
    int GetRumble_Volume();
    int GetLowPass();
    int GetHiPass();
    int GetFX_Dry();
    int GetFX_wet();
    int GetPanning_Depth();
    int GetRefCount();
    // PC 004D4C90
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D4CA0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D4CB0
    FX_WIND(int pitch, int volume_left, int volume_right, int azimuth_left, int azimuth_right, int intensity, int camera, int override_Trigger, int rumble_Volume, int lowPass, int hiPass, int fX_Dry, int fX_wet, int panning_Depth) {
        SetPitch(pitch);
        SetVolume_left(volume_left);
        SetVolume_right(volume_right);
        SetAzimuth_left(azimuth_left);
        SetAzimuth_right(azimuth_right);
        SetIntensity(intensity);
        SetCamera(camera);
        SetOverride_Trigger(override_Trigger);
        SetRumble_Volume(rumble_Volume);
        SetLowPass(lowPass);
        SetHiPass(hiPass);
        SetFX_Dry(fX_Dry);
        SetFX_wet(fX_wet);
        SetPanning_Depth(panning_Depth);
        Result result = Class::CreateInstance(&gFX_WINDHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_WINDHandle.Set(&FX_WINDId);
            Class::CreateInstance(&gFX_WINDHandle, &mData, &mpClass);
        }
    }
    // PC 004D4E70
    ~FX_WIND() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D4E80
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_WINDStruct mData;
    FX_WIND(const FX_WIND &);
    FX_WIND &operator=(const FX_WIND &);
};

extern InterfaceId FX_WIND_WeatherId;
extern ClassHandle gFX_WIND_WeatherHandle;
struct FX_WIND_WeatherStruct {
    int volume;
    int pitch_offset;
    int width;
    int intensity;
};
class FX_WIND_Weather {
public:
    // PC 004D4EA0
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D4ED0
    void SetPitch_offset(int x) {
        if (x < -8191) {
            x = -8191;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch_offset = x;
    }
    // PC 004D4F00
    void SetWidth(int x) {
        if (x < -12000) {
            x = -12000;
        } else if (x > 20000) {
            x = 20000;
        }
        mData.width = x;
    }
    // PC 004D4F30
    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1040) {
            x = 1040;
        }
        mData.intensity = x;
    }
    int GetVolume();
    int GetPitch_offset();
    int GetWidth();
    int GetIntensity();
    int GetRefCount();
    // PC 004D4F80
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D4F90
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D4FA0
    FX_WIND_Weather(int volume, int pitch_offset, int width, int intensity) {
        SetVolume(volume);
        SetPitch_offset(pitch_offset);
        SetWidth(width);
        SetIntensity(intensity);
        Result result = Class::CreateInstance(&gFX_WIND_WeatherHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_WIND_WeatherHandle.Set(&FX_WIND_WeatherId);
            Class::CreateInstance(&gFX_WIND_WeatherHandle, &mData, &mpClass);
        }
    }
    // PC 004D5060
    ~FX_WIND_Weather() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D5070
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_WIND_WeatherStruct mData;
    FX_WIND_Weather(const FX_WIND_Weather &);
    FX_WIND_Weather &operator=(const FX_WIND_Weather &);
};

extern InterfaceId FX_TRAFFICId;
extern ClassHandle gFX_TRAFFICHandle;
struct FX_TRAFFICStruct {
    int id;
    int volume;
    int pitch_OFFSET;
    int azimuth;
    int range;
    int filter_Effects_LoPass;
    int filter_Effects_HiPass;
    int filter_Effects_Dry_FX;
    int filter_Effects_Wet_FX;
};
class FX_TRAFFIC {
public:
    // PC 004D5090
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
        }
        mData.id = x;
    }
    // PC 004D50B0
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D50E0
    void SetPitch_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_OFFSET = x;
    }
    // PC 004D5110
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D5140
    void SetRange(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.range = x;
    }
    // PC 004D5170
    void SetFilter_Effects_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_LoPass = x;
    }
    // PC 004D51A0
    void SetFilter_Effects_HiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.filter_Effects_HiPass = x;
    }
    // PC 004D51D0
    void SetFilter_Effects_Dry_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Dry_FX = x;
    }
    // PC 004D5200
    void SetFilter_Effects_Wet_FX(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.filter_Effects_Wet_FX = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch_OFFSET();
    int GetAzimuth();
    int GetRange();
    int GetFilter_Effects_LoPass();
    int GetFilter_Effects_HiPass();
    int GetFilter_Effects_Dry_FX();
    int GetFilter_Effects_Wet_FX();
    int GetRefCount();
    // PC 004D5250
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D5260
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D5270
    FX_TRAFFIC(int id, int volume, int pitch_OFFSET, int azimuth, int range, int filter_Effects_LoPass, int filter_Effects_HiPass, int filter_Effects_Dry_FX, int filter_Effects_Wet_FX) {
        SetId(id);
        SetVolume(volume);
        SetPitch_OFFSET(pitch_OFFSET);
        SetAzimuth(azimuth);
        SetRange(range);
        SetFilter_Effects_LoPass(filter_Effects_LoPass);
        SetFilter_Effects_HiPass(filter_Effects_HiPass);
        SetFilter_Effects_Dry_FX(filter_Effects_Dry_FX);
        SetFilter_Effects_Wet_FX(filter_Effects_Wet_FX);
        Result result = Class::CreateInstance(&gFX_TRAFFICHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_TRAFFICHandle.Set(&FX_TRAFFICId);
            Class::CreateInstance(&gFX_TRAFFICHandle, &mData, &mpClass);
        }
    }
    // PC 004D53B0
    ~FX_TRAFFIC() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D53C0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_TRAFFICStruct mData;
    FX_TRAFFIC(const FX_TRAFFIC &);
    FX_TRAFFIC &operator=(const FX_TRAFFIC &);
};

extern InterfaceId FX_TRUCK_FXId;
extern ClassHandle gFX_TRUCK_FXHandle;
struct FX_TRUCK_FXStruct {
    int id;
    int volume;
    int pitch_OFFSET;
    int azimuth;
    int loPass;
    int hiPass;
    int fX_Dry;
    int fX_Wet;
};
class FX_TRUCK_FX {
public:
    // PC 004D53E0
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
        }
        mData.id = x;
    }
    // PC 004D5400
    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }
    // PC 004D5430
    void SetPitch_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_OFFSET = x;
    }
    // PC 004D5460
    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }
    // PC 004D5490
    void SetLoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.loPass = x;
    }
    // PC 004D54C0
    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }
    // PC 004D54F0
    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }
    // PC 004D5520
    void SetFX_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Wet = x;
    }
    int GetId();
    int GetVolume();
    int GetPitch_OFFSET();
    int GetAzimuth();
    int GetLoPass();
    int GetHiPass();
    int GetFX_Dry();
    int GetFX_Wet();
    int GetRefCount();
    // PC 004D5570
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D5580
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D5590
    FX_TRUCK_FX(int id, int volume, int pitch_OFFSET, int azimuth, int loPass, int hiPass, int fX_Dry, int fX_Wet) {
        SetId(id);
        SetVolume(volume);
        SetPitch_OFFSET(pitch_OFFSET);
        SetAzimuth(azimuth);
        SetLoPass(loPass);
        SetHiPass(hiPass);
        SetFX_Dry(fX_Dry);
        SetFX_Wet(fX_Wet);
        Result result = Class::CreateInstance(&gFX_TRUCK_FXHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gFX_TRUCK_FXHandle.Set(&FX_TRUCK_FXId);
            Class::CreateInstance(&gFX_TRUCK_FXHandle, &mData, &mpClass);
        }
    }
    // PC 004D56B0
    ~FX_TRUCK_FX() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D56C0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    FX_TRUCK_FXStruct mData;
    FX_TRUCK_FX(const FX_TRUCK_FX &);
    FX_TRUCK_FX &operator=(const FX_TRUCK_FX &);
};


static_assert(sizeof(FX_ROADNOISEStruct) == 44, "PC FX_ROADNOISE parameters");
static_assert(sizeof(FX_ROADNOISE) == 48, "PC FX_ROADNOISE allocation");
static_assert(sizeof(FX_ROADNOISE_TRANSStruct) == 44, "PC FX_ROADNOISE_TRANS parameters");
static_assert(sizeof(FX_ROADNOISE_TRANS) == 48, "PC FX_ROADNOISE_TRANS allocation");
static_assert(sizeof(ENV_STATICStruct) == 36, "PC ENV_STATIC parameters");
static_assert(sizeof(ENV_STATIC) == 40, "PC ENV_STATIC allocation");
static_assert(sizeof(FX_WINDStruct) == 56, "PC FX_WIND parameters");
static_assert(sizeof(FX_WIND) == 60, "PC FX_WIND allocation");
static_assert(sizeof(FX_WIND_WeatherStruct) == 16, "PC FX_WIND_Weather parameters");
static_assert(sizeof(FX_WIND_Weather) == 20, "PC FX_WIND_Weather allocation");
static_assert(sizeof(FX_TRAFFICStruct) == 36, "PC FX_TRAFFIC parameters");
static_assert(sizeof(FX_TRAFFIC) == 40, "PC FX_TRAFFIC allocation");
static_assert(sizeof(FX_TRUCK_FXStruct) == 32, "PC FX_TRUCK_FX parameters");
static_assert(sizeof(FX_TRUCK_FX) == 36, "PC FX_TRUCK_FX allocation");
} // namespace Csis


inline int Csis::FX_ROADNOISE::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_ROADNOISE_TRANS::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_WIND::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_WIND_Weather::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_TRAFFIC::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::FX_TRUCK_FX::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {
extern InterfaceId gPcFX_MAIN_MEMId;
extern ClassHandle gPcFX_MAIN_MEMHandle;
inline Result PcRegisterEnvironmentBindings()
{
    int result = static_cast<int>(gFX_ROADNOISEHandle.Set(&FX_ROADNOISEId));
    result |= static_cast<int>(gFX_ROADNOISE_TRANSHandle.Set(&FX_ROADNOISE_TRANSId));
    result |= static_cast<int>(gENV_STATICHandle.Set(&ENV_STATICId));
    result |= static_cast<int>(gPcFX_MAIN_MEMHandle.Set(&gPcFX_MAIN_MEMId));
    result |= static_cast<int>(gFX_WINDHandle.Set(&FX_WINDId));
    result |= static_cast<int>(gFX_WIND_WeatherHandle.Set(&FX_WIND_WeatherId));
    result |= static_cast<int>(gFX_TRAFFICHandle.Set(&FX_TRAFFICId));
    result |= static_cast<int>(gFX_TRUCK_FXHandle.Set(&FX_TRUCK_FXId));
    return static_cast<Result>(result);
}
}
