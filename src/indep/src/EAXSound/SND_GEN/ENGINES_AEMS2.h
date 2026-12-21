#pragma once
#include "FE_AEMS.h"

namespace Csis {
extern ClassHandle gCAR_SputOutputHandle;
struct CAR_SputOutputStruct { int volume, car_class, car_id; };


extern InterfaceId CARId;
extern ClassHandle gCARHandle;
struct CARStruct {
    int car_class;
    int rPM;
    int tRQ_ENG;
    int tORQUE;
    int vOL_ENG;
    int vOL_EXH;
    int tRQ_LFO_AMP;
    int tRQ_LFO_FREQ;
    int rPMLFO_AMP;
    int rPM_LFO_FREQ;
    int vOL_LFO_AMP;
    int vOL_LFO_FREQ;
    int sPU_or_EE;
    int fX_DRY;
    int fX_AMOUNT;
    int cOMMON_PARAMETERS_AZIMUTH;
    int cOMMON_PARAMETERS_PITCH_OFFSET;
    int cOMMON_PARAMETERS_ROTATION;
    int tWEAKERS_XOVER_IDLE_2_LO;
    int tWEAKERS_XOVER_LO_2_MID;
    int tWEAKERS_XOVER_MID_2_HI;
    int fILTERS_FILTER;
    int fILTERS_FILTER_RND;
    int fILTERS_FILTER_Dist;
    int fILTERS_FILTER_Trig;
    int mAX_RPM;
};
class CAR {
public:
    // PC 004D2A70
    void SetCar_class(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 99) {
            x = 99;
        }
        mData.car_class = x;
    }
    // PC 004D2A90
    void SetRPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.rPM = x;
    }
    // PC 004D2AC0
    void SetTRQ_ENG(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.tRQ_ENG = x;
    }
    // PC 004D2AF0
    void SetTORQUE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.tORQUE = x;
    }
    // PC 004D2B20
    void SetVOL_ENG(int x) {
        if (x < -32767) {
            x = -32767;
        } else if (x > 0) {
            x = 0;
        }
        mData.vOL_ENG = x;
    }
    // PC 004D2B50
    void SetVOL_EXH(int x) {
        if (x < -32767) {
            x = -32767;
        } else if (x > 0) {
            x = 0;
        }
        mData.vOL_EXH = x;
    }
    // PC 004D2B80
    void SetTRQ_LFO_AMP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.tRQ_LFO_AMP = x;
    }
    // PC 004D2BB0
    void SetTRQ_LFO_FREQ(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.tRQ_LFO_FREQ = x;
    }
    // PC 004D2BE0
    void SetRPMLFO_AMP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.rPMLFO_AMP = x;
    }
    // PC 004D2C10
    void SetRPM_LFO_FREQ(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.rPM_LFO_FREQ = x;
    }
    // PC 004D2C40
    void SetVOL_LFO_AMP(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.vOL_LFO_AMP = x;
    }
    // PC 004D2C70
    void SetVOL_LFO_FREQ(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 4096) {
            x = 4096;
        }
        mData.vOL_LFO_FREQ = x;
    }
    // PC 004D2CA0
    void SetSPU_or_EE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 2) {
            x = 2;
        }
        mData.sPU_or_EE = x;
    }
    // PC 004D2CC0
    void SetFX_DRY(int x) {
        if (x < -32767) {
            x = -32767;
        } else if (x > 0) {
            x = 0;
        }
        mData.fX_DRY = x;
    }
    // PC 004D2CF0
    void SetFX_AMOUNT(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.fX_AMOUNT = x;
    }
    // PC 004D2D20
    void SetCOMMON_PARAMETERS_AZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.cOMMON_PARAMETERS_AZIMUTH = x;
    }
    // PC 004D2D50
    void SetCOMMON_PARAMETERS_PITCH_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.cOMMON_PARAMETERS_PITCH_OFFSET = x;
    }
    // PC 004D2D80
    void SetCOMMON_PARAMETERS_ROTATION(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.cOMMON_PARAMETERS_ROTATION = x;
    }
    // PC 004D2DB0
    void SetTWEAKERS_XOVER_IDLE_2_LO(int x) {
        if (x < -10000) {
            x = -10000;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.tWEAKERS_XOVER_IDLE_2_LO = x;
    }
    // PC 004D2DE0
    void SetTWEAKERS_XOVER_LO_2_MID(int x) {
        if (x < -10000) {
            x = -10000;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.tWEAKERS_XOVER_LO_2_MID = x;
    }
    // PC 004D2E10
    void SetTWEAKERS_XOVER_MID_2_HI(int x) {
        if (x < -10000) {
            x = -10000;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.tWEAKERS_XOVER_MID_2_HI = x;
    }
    // PC 004D2E40
    void SetFILTERS_FILTER(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.fILTERS_FILTER = x;
    }
    // PC 004D2E70
    void SetFILTERS_FILTER_RND(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.fILTERS_FILTER_RND = x;
    }
    // PC 004D2EA0
    void SetFILTERS_FILTER_Dist(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.fILTERS_FILTER_Dist = x;
    }
    // PC 004D2ED0
    void SetFILTERS_FILTER_Trig(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.fILTERS_FILTER_Trig = x;
    }
    // PC 004D2EF0
    void SetMAX_RPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.mAX_RPM = x;
    }
    int GetCar_class();
    int GetRPM();
    int GetTRQ_ENG();
    int GetTORQUE();
    int GetVOL_ENG();
    int GetVOL_EXH();
    int GetTRQ_LFO_AMP();
    int GetTRQ_LFO_FREQ();
    int GetRPMLFO_AMP();
    int GetRPM_LFO_FREQ();
    int GetVOL_LFO_AMP();
    int GetVOL_LFO_FREQ();
    int GetSPU_or_EE();
    int GetFX_DRY();
    int GetFX_AMOUNT();
    int GetCOMMON_PARAMETERS_AZIMUTH();
    int GetCOMMON_PARAMETERS_PITCH_OFFSET();
    int GetCOMMON_PARAMETERS_ROTATION();
    int GetTWEAKERS_XOVER_IDLE_2_LO();
    int GetTWEAKERS_XOVER_LO_2_MID();
    int GetTWEAKERS_XOVER_MID_2_HI();
    int GetFILTERS_FILTER();
    int GetFILTERS_FILTER_RND();
    int GetFILTERS_FILTER_Dist();
    int GetFILTERS_FILTER_Trig();
    int GetMAX_RPM();
    int GetRefCount();
    // PC 004D2F40
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D2F50
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D2F60
    CAR(int car_class, int rPM, int tRQ_ENG, int tORQUE, int vOL_ENG, int vOL_EXH, int tRQ_LFO_AMP, int tRQ_LFO_FREQ, int rPMLFO_AMP, int rPM_LFO_FREQ, int vOL_LFO_AMP, int vOL_LFO_FREQ, int sPU_or_EE, int fX_DRY, int fX_AMOUNT, int cOMMON_PARAMETERS_AZIMUTH, int cOMMON_PARAMETERS_PITCH_OFFSET, int cOMMON_PARAMETERS_ROTATION, int tWEAKERS_XOVER_IDLE_2_LO, int tWEAKERS_XOVER_LO_2_MID, int tWEAKERS_XOVER_MID_2_HI, int fILTERS_FILTER, int fILTERS_FILTER_RND, int fILTERS_FILTER_Dist, int fILTERS_FILTER_Trig, int mAX_RPM) {
        SetCar_class(car_class);
        SetRPM(rPM);
        SetTRQ_ENG(tRQ_ENG);
        SetTORQUE(tORQUE);
        SetVOL_ENG(vOL_ENG);
        SetVOL_EXH(vOL_EXH);
        SetTRQ_LFO_AMP(tRQ_LFO_AMP);
        SetTRQ_LFO_FREQ(tRQ_LFO_FREQ);
        SetRPMLFO_AMP(rPMLFO_AMP);
        SetRPM_LFO_FREQ(rPM_LFO_FREQ);
        SetVOL_LFO_AMP(vOL_LFO_AMP);
        SetVOL_LFO_FREQ(vOL_LFO_FREQ);
        SetSPU_or_EE(sPU_or_EE);
        SetFX_DRY(fX_DRY);
        SetFX_AMOUNT(fX_AMOUNT);
        SetCOMMON_PARAMETERS_AZIMUTH(cOMMON_PARAMETERS_AZIMUTH);
        SetCOMMON_PARAMETERS_PITCH_OFFSET(cOMMON_PARAMETERS_PITCH_OFFSET);
        SetCOMMON_PARAMETERS_ROTATION(cOMMON_PARAMETERS_ROTATION);
        SetTWEAKERS_XOVER_IDLE_2_LO(tWEAKERS_XOVER_IDLE_2_LO);
        SetTWEAKERS_XOVER_LO_2_MID(tWEAKERS_XOVER_LO_2_MID);
        SetTWEAKERS_XOVER_MID_2_HI(tWEAKERS_XOVER_MID_2_HI);
        SetFILTERS_FILTER(fILTERS_FILTER);
        SetFILTERS_FILTER_RND(fILTERS_FILTER_RND);
        SetFILTERS_FILTER_Dist(fILTERS_FILTER_Dist);
        SetFILTERS_FILTER_Trig(fILTERS_FILTER_Trig);
        SetMAX_RPM(mAX_RPM);
        Result result = Class::CreateInstance(&gCARHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gCARHandle.Set(&CARId);
            Class::CreateInstance(&gCARHandle, &mData, &mpClass);
        }
    }
    // PC 004D3270
    ~CAR() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D3280
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    CARStruct mData;
    CAR(const CAR &);
    CAR &operator=(const CAR &);
};

extern InterfaceId CAR_SWTNId;
extern ClassHandle gCAR_SWTNHandle;
struct CAR_SWTNStruct {
    int id;
    int car_class;
    int rPM;
    int vOL;
    int cOMMON_PARAMETERS_AZIMUTH;
    int cOMMON_PARAMETERS_PITCH_OFFSET;
    int cOMMON_PARAMETERS_ROTATION;
};
class CAR_SWTN {
public:
    // PC 004D32A0
    void SetId(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10) {
            x = 10;
        }
        mData.id = x;
    }
    // PC 004D32C0
    void SetCar_class(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 100) {
            x = 100;
        }
        mData.car_class = x;
    }
    // PC 004D32E0
    void SetRPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.rPM = x;
    }
    // PC 004D3310
    void SetVOL(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32787) {
            x = 32787;
        }
        mData.vOL = x;
    }
    // PC 004D3340
    void SetCOMMON_PARAMETERS_AZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.cOMMON_PARAMETERS_AZIMUTH = x;
    }
    // PC 004D3370
    void SetCOMMON_PARAMETERS_PITCH_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.cOMMON_PARAMETERS_PITCH_OFFSET = x;
    }
    // PC 004D33A0
    void SetCOMMON_PARAMETERS_ROTATION(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.cOMMON_PARAMETERS_ROTATION = x;
    }
    int GetId();
    int GetCar_class();
    int GetRPM();
    int GetVOL();
    int GetCOMMON_PARAMETERS_AZIMUTH();
    int GetCOMMON_PARAMETERS_PITCH_OFFSET();
    int GetCOMMON_PARAMETERS_ROTATION();
    int GetRefCount();
    // PC 004D33F0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D3400
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D3410
    CAR_SWTN(int id, int car_class, int rPM, int vOL, int cOMMON_PARAMETERS_AZIMUTH, int cOMMON_PARAMETERS_PITCH_OFFSET, int cOMMON_PARAMETERS_ROTATION) {
        SetId(id);
        SetCar_class(car_class);
        SetRPM(rPM);
        SetVOL(vOL);
        SetCOMMON_PARAMETERS_AZIMUTH(cOMMON_PARAMETERS_AZIMUTH);
        SetCOMMON_PARAMETERS_PITCH_OFFSET(cOMMON_PARAMETERS_PITCH_OFFSET);
        SetCOMMON_PARAMETERS_ROTATION(cOMMON_PARAMETERS_ROTATION);
        Result result = Class::CreateInstance(&gCAR_SWTNHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gCAR_SWTNHandle.Set(&CAR_SWTNId);
            Class::CreateInstance(&gCAR_SWTNHandle, &mData, &mpClass);
        }
    }
    // PC 004D3510
    ~CAR_SWTN() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D3520
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    CAR_SWTNStruct mData;
    CAR_SWTN(const CAR_SWTN &);
    CAR_SWTN &operator=(const CAR_SWTN &);
};

extern InterfaceId CAR_WHINEId;
extern ClassHandle gCAR_WHINEHandle;
struct CAR_WHINEStruct {
    int car_class;
    int rPM;
    int vOL;
    int cOMMON_PARAMETERS_AZIMUTH;
    int cOMMON_PARAMETERS_PITCH_OFFSET;
    int cOMMON_PARAMETERS_ROTATION;
    int rEVERB_AND_FILTERS_LoPass;
    int rEVERB_AND_FILTERS_Wet;
    int rEVERB_AND_FILTERS_Dry;
};
class CAR_WHINE {
public:
    // PC 004D3540
    void SetCar_class(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 60) {
            x = 60;
        }
        mData.car_class = x;
    }
    // PC 004D3560
    void SetRPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.rPM = x;
    }
    // PC 004D3590
    void SetVOL(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32787) {
            x = 32787;
        }
        mData.vOL = x;
    }
    // PC 004D35C0
    void SetCOMMON_PARAMETERS_AZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.cOMMON_PARAMETERS_AZIMUTH = x;
    }
    // PC 004D35F0
    void SetCOMMON_PARAMETERS_PITCH_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.cOMMON_PARAMETERS_PITCH_OFFSET = x;
    }
    // PC 004D3620
    void SetCOMMON_PARAMETERS_ROTATION(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.cOMMON_PARAMETERS_ROTATION = x;
    }
    // PC 004D3650
    void SetREVERB_AND_FILTERS_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.rEVERB_AND_FILTERS_LoPass = x;
    }
    // PC 004D3680
    void SetREVERB_AND_FILTERS_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rEVERB_AND_FILTERS_Wet = x;
    }
    // PC 004D36B0
    void SetREVERB_AND_FILTERS_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rEVERB_AND_FILTERS_Dry = x;
    }
    int GetCar_class();
    int GetRPM();
    int GetVOL();
    int GetCOMMON_PARAMETERS_AZIMUTH();
    int GetCOMMON_PARAMETERS_PITCH_OFFSET();
    int GetCOMMON_PARAMETERS_ROTATION();
    int GetREVERB_AND_FILTERS_LoPass();
    int GetREVERB_AND_FILTERS_Wet();
    int GetREVERB_AND_FILTERS_Dry();
    int GetRefCount();
    // PC 004D3700
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D3710
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D3720
    CAR_WHINE(int car_class, int rPM, int vOL, int cOMMON_PARAMETERS_AZIMUTH, int cOMMON_PARAMETERS_PITCH_OFFSET, int cOMMON_PARAMETERS_ROTATION, int rEVERB_AND_FILTERS_LoPass, int rEVERB_AND_FILTERS_Wet, int rEVERB_AND_FILTERS_Dry) {
        SetCar_class(car_class);
        SetRPM(rPM);
        SetVOL(vOL);
        SetCOMMON_PARAMETERS_AZIMUTH(cOMMON_PARAMETERS_AZIMUTH);
        SetCOMMON_PARAMETERS_PITCH_OFFSET(cOMMON_PARAMETERS_PITCH_OFFSET);
        SetCOMMON_PARAMETERS_ROTATION(cOMMON_PARAMETERS_ROTATION);
        SetREVERB_AND_FILTERS_LoPass(rEVERB_AND_FILTERS_LoPass);
        SetREVERB_AND_FILTERS_Wet(rEVERB_AND_FILTERS_Wet);
        SetREVERB_AND_FILTERS_Dry(rEVERB_AND_FILTERS_Dry);
        Result result = Class::CreateInstance(&gCAR_WHINEHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gCAR_WHINEHandle.Set(&CAR_WHINEId);
            Class::CreateInstance(&gCAR_WHINEHandle, &mData, &mpClass);
        }
    }
    // PC 004D3860
    ~CAR_WHINE() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D3870
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    CAR_WHINEStruct mData;
    CAR_WHINE(const CAR_WHINE &);
    CAR_WHINE &operator=(const CAR_WHINE &);
};

extern InterfaceId CAR_TRANNYId;
extern ClassHandle gCAR_TRANNYHandle;
struct CAR_TRANNYStruct {
    int car_class;
    int magnitude;
    int vOL;
    int aZIMUTH;
    int pITCH_OFFSET;
    int rEVERB_AND_FILTERS_LoPass;
    int rEVERB_AND_FILTERS_Wet;
    int rEVERB_AND_FILTERS_Dry;
    int single_Shot;
};
class CAR_TRANNY {
public:
    // PC 004D3890
    void SetCar_class(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 60) {
            x = 60;
        }
        mData.car_class = x;
    }
    // PC 004D38B0
    void SetMagnitude(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.magnitude = x;
    }
    // PC 004D38E0
    void SetVOL(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32787) {
            x = 32787;
        }
        mData.vOL = x;
    }
    // PC 004D3910
    void SetAZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.aZIMUTH = x;
    }
    // PC 004D3940
    void SetPITCH_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.pITCH_OFFSET = x;
    }
    // PC 004D3970
    void SetREVERB_AND_FILTERS_LoPass(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 25000) {
            x = 25000;
        }
        mData.rEVERB_AND_FILTERS_LoPass = x;
    }
    // PC 004D39A0
    void SetREVERB_AND_FILTERS_Wet(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rEVERB_AND_FILTERS_Wet = x;
    }
    // PC 004D39D0
    void SetREVERB_AND_FILTERS_Dry(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32767) {
            x = 32767;
        }
        mData.rEVERB_AND_FILTERS_Dry = x;
    }
    // PC 004D3A00
    void SetSingle_Shot(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.single_Shot = x;
    }
    int GetCar_class();
    int GetMagnitude();
    int GetVOL();
    int GetAZIMUTH();
    int GetPITCH_OFFSET();
    int GetREVERB_AND_FILTERS_LoPass();
    int GetREVERB_AND_FILTERS_Wet();
    int GetREVERB_AND_FILTERS_Dry();
    int GetSingle_Shot();
    int GetRefCount();
    // PC 004D3A40
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D3A50
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D3A60
    CAR_TRANNY(int car_class, int magnitude, int vOL, int aZIMUTH, int pITCH_OFFSET, int rEVERB_AND_FILTERS_LoPass, int rEVERB_AND_FILTERS_Wet, int rEVERB_AND_FILTERS_Dry, int single_Shot) {
        SetCar_class(car_class);
        SetMagnitude(magnitude);
        SetVOL(vOL);
        SetAZIMUTH(aZIMUTH);
        SetPITCH_OFFSET(pITCH_OFFSET);
        SetREVERB_AND_FILTERS_LoPass(rEVERB_AND_FILTERS_LoPass);
        SetREVERB_AND_FILTERS_Wet(rEVERB_AND_FILTERS_Wet);
        SetREVERB_AND_FILTERS_Dry(rEVERB_AND_FILTERS_Dry);
        SetSingle_Shot(single_Shot);
        Result result = Class::CreateInstance(&gCAR_TRANNYHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gCAR_TRANNYHandle.Set(&CAR_TRANNYId);
            Class::CreateInstance(&gCAR_TRANNYHandle, &mData, &mpClass);
        }
    }
    // PC 004D3BA0
    ~CAR_TRANNY() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D3BB0
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    CAR_TRANNYStruct mData;
    CAR_TRANNY(const CAR_TRANNY &);
    CAR_TRANNY &operator=(const CAR_TRANNY &);
};

extern InterfaceId CAR_SputterId;
extern ClassHandle gCAR_SputterHandle;
struct CAR_SputterStruct {
    int car_class;
    int car_id;
    int rPM;
    int vOL;
    int cOMMON_PARAMETERS_AZIMUTH;
    int cOMMON_PARAMETERS_PITCH_OFFSET;
    int cOMMON_PARAMETERS_ROTATION;
    int tORQUE;
    int force_Trigger;
    int accel_true;
    int shifting_true;
};
class CAR_Sputter {
public:
    // PC 004D3BD0
    void SetCar_class(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 100) {
            x = 100;
        }
        mData.car_class = x;
    }
    // PC 004D3BF0
    void SetCar_id(int x) {
        mData.car_id = x;
    }
    // PC 004D3C00
    void SetRPM(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 10000) {
            x = 10000;
        }
        mData.rPM = x;
    }
    // PC 004D3C30
    void SetVOL(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 32787) {
            x = 32787;
        }
        mData.vOL = x;
    }
    // PC 004D3C60
    void SetCOMMON_PARAMETERS_AZIMUTH(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 65536) {
            x = 65536;
        }
        mData.cOMMON_PARAMETERS_AZIMUTH = x;
    }
    // PC 004D3C90
    void SetCOMMON_PARAMETERS_PITCH_OFFSET(int x) {
        if (x < -16383) {
            x = -16383;
        } else if (x > 16383) {
            x = 16383;
        }
        mData.cOMMON_PARAMETERS_PITCH_OFFSET = x;
    }
    // PC 004D3CC0
    void SetCOMMON_PARAMETERS_ROTATION(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.cOMMON_PARAMETERS_ROTATION = x;
    }
    // PC 004D3CF0
    void SetTORQUE(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1024) {
            x = 1024;
        }
        mData.tORQUE = x;
    }
    // PC 004D3D20
    void SetForce_Trigger(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.force_Trigger = x;
    }
    // PC 004D3D50
    void SetAccel_true(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.accel_true = x;
    }
    // PC 004D3D70
    void SetShifting_true(int x) {
        if (x < 0) {
            x = 0;
        } else if (x > 1) {
            x = 1;
        }
        mData.shifting_true = x;
    }
    int GetCar_class();
    int GetCar_id();
    int GetRPM();
    int GetVOL();
    int GetCOMMON_PARAMETERS_AZIMUTH();
    int GetCOMMON_PARAMETERS_PITCH_OFFSET();
    int GetCOMMON_PARAMETERS_ROTATION();
    int GetTORQUE();
    int GetForce_Trigger();
    int GetAccel_true();
    int GetShifting_true();
    int GetRefCount();
    // PC 004D3DB0
    static void *operator new(size_t size) { return System::Alloc(static_cast<int>(size)); }
    // PC 004D3DC0
    static void operator delete(void *ptr) { System::Free(ptr); }
    // PC 004D3DD0
    CAR_Sputter(int car_class, int car_id, int rPM, int vOL, int cOMMON_PARAMETERS_AZIMUTH, int cOMMON_PARAMETERS_PITCH_OFFSET, int cOMMON_PARAMETERS_ROTATION, int tORQUE, int force_Trigger, int accel_true, int shifting_true) {
        SetCar_class(car_class);
        SetCar_id(car_id);
        SetRPM(rPM);
        SetVOL(vOL);
        SetCOMMON_PARAMETERS_AZIMUTH(cOMMON_PARAMETERS_AZIMUTH);
        SetCOMMON_PARAMETERS_PITCH_OFFSET(cOMMON_PARAMETERS_PITCH_OFFSET);
        SetCOMMON_PARAMETERS_ROTATION(cOMMON_PARAMETERS_ROTATION);
        SetTORQUE(tORQUE);
        SetForce_Trigger(force_Trigger);
        SetAccel_true(accel_true);
        SetShifting_true(shifting_true);
        Result result = Class::CreateInstance(&gCAR_SputterHandle, &mData, &mpClass);
        if (result < RESULT_OK) {
            gCAR_SputterHandle.Set(&CAR_SputterId);
            Class::CreateInstance(&gCAR_SputterHandle, &mData, &mpClass);
        }
    }
    // PC 004D3F30
    ~CAR_Sputter() {
        if (mpClass != 0) {
            mpClass->Release();
        }
    }
    // PC 004D3F40
    void CommitMemberData() {
        if (mpClass != 0) {
            mpClass->SetMemberData(&mData);
        }
    }
private:
    Class *mpClass;
    CAR_SputterStruct mData;
    CAR_Sputter(const CAR_Sputter &);
    CAR_Sputter &operator=(const CAR_Sputter &);
};


static_assert(sizeof(CARStruct) == 104, "PC CAR parameters");
static_assert(sizeof(CAR) == 108, "PC CAR allocation");
static_assert(sizeof(CAR_SWTNStruct) == 28, "PC CAR_SWTN parameters");
static_assert(sizeof(CAR_SWTN) == 32, "PC CAR_SWTN allocation");
static_assert(sizeof(CAR_WHINEStruct) == 36, "PC CAR_WHINE parameters");
static_assert(sizeof(CAR_WHINE) == 40, "PC CAR_WHINE allocation");
static_assert(sizeof(CAR_TRANNYStruct) == 36, "PC CAR_TRANNY parameters");
static_assert(sizeof(CAR_TRANNY) == 40, "PC CAR_TRANNY allocation");
static_assert(sizeof(CAR_SputterStruct) == 44, "PC CAR_Sputter parameters");
static_assert(sizeof(CAR_Sputter) == 48, "PC CAR_Sputter allocation");
} // namespace Csis


inline int Csis::CAR::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::CAR_SWTN::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::CAR_WHINE::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::CAR_TRANNY::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::CAR_Sputter::GetRefCount()
{
    int refCount=0;
    if (mpClass) mpClass->GetRefCount(&refCount);
    return refCount;
}


inline int Csis::CAR_Sputter::GetForce_Trigger()
{
    return mData.force_Trigger;
}

// R26 complete native game-generated registration function; name/owner provisional.
namespace Csis {
extern InterfaceId gPcSputter_MessageId;
extern FunctionHandle gPcSputter_MessageHandle;
extern InterfaceId gPcCAR_SputOutputId;
inline Result PcRegisterEngineBindings()
{
    int result = static_cast<int>(gPcSputter_MessageHandle.Set(&gPcSputter_MessageId));
    result |= static_cast<int>(gCARHandle.Set(&CARId));
    result |= static_cast<int>(gCAR_SWTNHandle.Set(&CAR_SWTNId));
    result |= static_cast<int>(gCAR_WHINEHandle.Set(&CAR_WHINEId));
    result |= static_cast<int>(gCAR_TRANNYHandle.Set(&CAR_TRANNYId));
    result |= static_cast<int>(gCAR_SputterHandle.Set(&CAR_SputterId));
    result |= static_cast<int>(gCAR_SputOutputHandle.Set(&gPcCAR_SputOutputId));
    return static_cast<Result>(result);
}
}
