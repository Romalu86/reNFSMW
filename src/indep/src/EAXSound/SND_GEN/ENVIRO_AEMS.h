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

    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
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

    void SetType(FXROADNOISETypeType x) {
        if (x < static_cast<FXROADNOISETypeType>(0)) {
            x = static_cast<FXROADNOISETypeType>(0);
        } else if (x > static_cast<FXROADNOISETypeType>(2)) {
            x = static_cast<FXROADNOISETypeType>(2);
        }
        mData.type = x;
    }

    void SetSecondaryNoise(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.secondaryNoise = x;
    }

    void SetSpeed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.speed = x;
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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_ROADNOISE() {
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
    FX_ROADNOISEStruct mData;
    FX_ROADNOISE(const FX_ROADNOISE & fx_roadnoise);
    FX_ROADNOISE &operator=(const FX_ROADNOISE & other);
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

    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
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

    void SetType(FXROADNOISETRANSTypeType x) {
        if (x < static_cast<FXROADNOISETRANSTypeType>(0)) {
            x = static_cast<FXROADNOISETRANSTypeType>(0);
        } else if (x > static_cast<FXROADNOISETRANSTypeType>(2)) {
            x = static_cast<FXROADNOISETRANSTypeType>(2);
        }
        mData.type = x;
    }

    void SetSecondaryNoise(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 127) {
            x = 127;
        }
        mData.secondaryNoise = x;
    }

    void SetSpeed(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.speed = x;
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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_ROADNOISE_TRANS() {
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
    FX_ROADNOISE_TRANSStruct mData;
    FX_ROADNOISE_TRANS(const FX_ROADNOISE_TRANS & fx_roadnoise_trans);
    FX_ROADNOISE_TRANS &operator=(const FX_ROADNOISE_TRANS & other);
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

    void SetID(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 50) {
            x = 50;
        }
        mData.iD = x;
    }

    void SetVOLUME(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOLUME = x;
    }

    void SetPITCH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pITCH = x;
    }

    void SetAZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.aZIMUTH = x;
    }

    void SetTYPE(ENVSTATICTYPEType x) {
        if (x < static_cast<ENVSTATICTYPEType>(0)) {
            x = static_cast<ENVSTATICTYPEType>(0);
        } else if (x > static_cast<ENVSTATICTYPEType>(2)) {
            x = static_cast<ENVSTATICTYPEType>(2);
        }
        mData.tYPE = x;
    }

    void SetLoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.loPass = x;
    }

    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }

    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~ENV_STATIC() {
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
    ENV_STATICStruct mData;
    ENV_STATIC(const ENV_STATIC & env_static);
    ENV_STATIC &operator=(const ENV_STATIC & other);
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

    void SetPitch(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 16384) {
            x = 16384;
        }
        mData.pitch = x;
    }

    void SetVolume_left(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume_left = x;
    }

    void SetVolume_right(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume_right = x;
    }

    void SetAzimuth_left(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth_left = x;
    }

    void SetAzimuth_right(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth_right = x;
    }

    void SetIntensity(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1040) {
            x = 1040;
        }
        mData.intensity = x;
    }

    void SetCamera(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.camera = x;
    }

    void SetOverride_Trigger(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.override_Trigger = x;
    }

    void SetRumble_Volume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rumble_Volume = x;
    }

    void SetLowPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.lowPass = x;
    }

    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }

    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }

    void SetFX_wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_wet = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_WIND() {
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
    FX_WINDStruct mData;
    FX_WIND(const FX_WIND & fx_wind);
    FX_WIND &operator=(const FX_WIND & other);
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

    void SetVolume(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.volume = x;
    }

    void SetPitch_offset(int x) {
        if (x < -8191) {
            x = -8191;
        } else if (x > 8191) {
            x = 8191;
        }
        mData.pitch_offset = x;
    }

    void SetWidth(int x) {
        if (x < -12000) {
            x = -12000;
        } else if (x > 20000) {
            x = 20000;
        }
        mData.width = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_WIND_Weather() {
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
    FX_WIND_WeatherStruct mData;
    FX_WIND_Weather(const FX_WIND_Weather & fX_WIND_Weather);
    FX_WIND_Weather &operator=(const FX_WIND_Weather & other);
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

    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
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

    void SetPitch_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_OFFSET = x;
    }

    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }

    void SetRange(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1023) {
            x = 1023;
        }
        mData.range = x;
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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_TRAFFIC() {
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
    FX_TRAFFICStruct mData;
    FX_TRAFFIC(const FX_TRAFFIC & fx_traffic);
    FX_TRAFFIC &operator=(const FX_TRAFFIC & other);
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

    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 15) {
            x = 15;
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

    void SetPitch_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pitch_OFFSET = x;
    }

    void SetAzimuth(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65535) {
            x = 65535;
        }
        mData.azimuth = x;
    }

    void SetLoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.loPass = x;
    }

    void SetHiPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.hiPass = x;
    }

    void SetFX_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_Dry = x;
    }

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

    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }

    static void operator delete(void *ptr) { System::Free(ptr); }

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

    ~FX_TRUCK_FX() {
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
    FX_TRUCK_FXStruct mData;
    FX_TRUCK_FX(const FX_TRUCK_FX & fx_truck_fx);
    FX_TRUCK_FX &operator=(const FX_TRUCK_FX & other);
};

}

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
