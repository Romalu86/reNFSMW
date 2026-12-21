#include "../States/STATE_Base.hpp"
#include "../eaxcar.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "SFXCTL_Physics.hpp"
#include "SFXCTL_NISReving.hpp"
#include "../carsfx/SFXObj_NISStream.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSndUtil.h"
#include "../../Generated/Messages/MAIEngineRev.h"
#include "../../misc/bFile.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../../bware/inc/bware.hpp"
#include <new>

#pragma bss_seg(".bss$036")
NIS_RevManager* g_pNISRevMgr;
#pragma bss_seg(MW_ZERO_SECTION)


NIS_RevManager::NIS_RevManager()
{
    g_pNISRevMgr = this;
    pRevData = 0;
    pBuffer = 0;
    RecordingCount = 0;
    IsInitialized = false;
}


NIS_RevManager::~NIS_RevManager()
{
    g_pNISRevMgr = 0;
    ::operator delete(pRevData);
    ::operator delete(pBuffer);
    RecordingCount = 0;
}


void NIS_RevManager::OpenNISRevData(unsigned int animation)
{
    IsInitialized = false;
    int index = GetCsisEventIndex(animation);
    if (index == -1) return;
    const char* name = reinterpret_cast<const char*>(uNIS_STRINGHASHMAP[index][2]);
    char filename[50];
    bSPrintf(filename, "sound\\NISRevData\\%s.bin", name);
    if (bFileExists(filename)) {
        int bytes = bFileSize(filename);
        bFile* file = bOpen(filename, 1, 1);
        if (!file) return;
        if (pRevData) {
            ::operator delete(pRevData);
            pRevData = 0;
        }
        pRevData = static_cast<int*>(bMalloc(bytes, 0x1040));
        bRead(file, pRevData, bytes);
        bClose(file);
        int* entry = pRevData;
        for (int n = 0; n < 16; ++n) {
            m_EngineDataSet[n].NumPoints = *entry++;
            if (m_EngineDataSet[n].NumPoints != 0) {
                m_EngineDataSet[n].DataPoints = reinterpret_cast<EngRevDataPoint*>(entry);
                entry += m_EngineDataSet[n].NumPoints * 3;
            }
        }
        IsInitialized = true;
    } else {
        IsInitialized = false;
    }
}


void NIS_RevManager::StartNISReving()
{

}


#pragma optimize("s", on)
#pragma inline_depth(1)
void NIS_RevManager::CloseNIS()
{
    bFree(pRevData);
    pRevData = 0;
    UCrc32 port("RevOFF");
    MAIEngineRev(0, 0, 0, 0).Send(port);
    IsInitialized = false;
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("s", on)
#pragma inline_depth(1)
void NIS_RevManager::Start321Reving()
{
    CloseNIS();
    UCrc32 port("QRev");
    MAIEngineRev(0, 0, 0, 0).Send(port);
}
#pragma inline_depth()
#pragma optimize("", on)


void NIS_RevManager::Update(float time )
{
    if (!INIS::Get() || !INIS::Get()->IsPlaying()) return;
    for (int n = 0; n < EAX_CarState::Count(); ++n)
        EAX_CarState::GetList()[n]->SetNISCarID(-1);
    for (int n = 0; n < 16; ++n) {
        char channel[32];
        if (n < 8) bSPrintf(channel, "car%d", n + 1);
        else bSPrintf(channel, "cop%d", n - 7);
        INIS* nis = INIS::Get();
        IVehicle* vehicle = nis->GetCar(UCrc32(channel));
        if (!vehicle) continue;
        ISimable* simable = vehicle->GetSimable();
        if (!simable) continue;
        EAX_CarState* state = EAX_CarState::Find(simable->GetWorldID());
        if (state) state->SetNISCarID(n);
    }
}


void SFXCTL_Physics::MsgRevEngine(const MAIEngineRev& message )
{
    eCurNisRevingState = static_cast<NIS_ENGINE_REVING_STATE>(1);
    if (m_pStateBase->m_eStateType == static_cast<eMAINMAPSTATES>(3)) {
        PattternPlay = true;
        PatternNumber = bRandom(7) + 5;
    }
}


void SFXCTL_Physics::MsgRevOff(const MAIEngineRev& message )
{
    eCurNisRevingState = static_cast<NIS_ENGINE_REVING_STATE>(1);
    pRevData = 0;
}

// Original RevPat arrays transcribed from initialized PC data; interval counts
// and all three typed columns are retained in the native evidence receipt.
EngRevDataPoint RevPat5[28] = {
    {0.0f, 1000, 0},
    {0.30000001192092896f, 1631, 83},
    {0.6000000238418579f, 2833, 100},
    {0.9000000357627869f, 4250, 100},
    {1.2000000476837158f, 5856, 100},
    {1.5f, 6746, 70},
    {1.8000000715255737f, 6098, 0},
    {2.0999999046325684f, 5970, 30},
    {2.4000000953674316f, 7556, 100},
    {2.6999998092651367f, 9337, 100},
    {3.0f, 9939, 100},
    {3.3000001907348633f, 9946, 100},
    {3.6000001430511475f, 9964, 100},
    {3.8999998569488525f, 9906, 100},
    {4.199999809265137f, 9348, 16},
    {4.5f, 8678, 0},
    {4.800000190734863f, 7979, 0},
    {5.100000381469727f, 7267, 0},
    {5.399999618530273f, 6551, 0},
    {5.699999809265137f, 5830, 0},
    {6.0f, 5111, 0},
    {6.299999713897705f, 4395, 0},
    {6.600000381469727f, 3676, 0},
    {6.899999618530273f, 2959, 0},
    {7.200000286102295f, 2377, 0},
    {7.5f, 2137, 0},
    {7.799999713897705f, 1897, 0},
    {8.100000381469727f, 1657, 0},
};

EngRevDataPoint RevPat6[23] = {
    {0.0f, 1000, 0},
    {0.30000001192092896f, 1052, 10},
    {0.6000000238418579f, 2010, 96},
    {0.9000000357627869f, 3285, 100},
    {1.2000000476837158f, 4770, 100},
    {1.5f, 6427, 100},
    {1.8000000715255737f, 7965, 90},
    {2.0999999046325684f, 7571, 3},
    {2.4000000953674316f, 6864, 0},
    {2.6999998092651367f, 6219, 10},
    {3.0f, 7544, 96},
    {3.3000001907348633f, 9154, 90},
    {3.6000001430511475f, 8831, 3},
    {3.8999998569488525f, 8154, 0},
    {4.199999809265137f, 7443, 0},
    {4.5f, 6727, 0},
    {4.800000190734863f, 6008, 0},
    {5.100000381469727f, 5291, 0},
    {5.399999618530273f, 4572, 0},
    {5.699999809265137f, 3853, 0},
    {6.0f, 3137, 0},
    {6.299999713897705f, 2433, 0},
    {6.600000381469727f, 2193, 0},
};

EngRevDataPoint RevPat7[20] = {
    {0.0f, 1037, 47},
    {0.30000001192092896f, 1192, 54},
    {0.6000000238418579f, 1674, 72},
    {0.9000000357627869f, 2496, 85},
    {1.2000000476837158f, 3506, 87},
    {1.5f, 4960, 100},
    {1.8000000715255737f, 6634, 100},
    {2.0999999046325684f, 8375, 97},
    {2.4000000953674316f, 8146, 12},
    {2.6999998092651367f, 7455, 0},
    {3.0f, 6741, 0},
    {3.3000001907348633f, 6022, 0},
    {3.6000001430511475f, 5304, 0},
    {3.8999998569488525f, 4591, 0},
    {4.199999809265137f, 3872, 0},
    {4.5f, 3272, 20},
    {4.800000190734863f, 2823, 6},
    {5.100000381469727f, 2302, 0},
    {5.399999618530273f, 2062, 0},
    {5.699999809265137f, 1822, 0},
};

EngRevDataPoint RevPat8[68] = {
    {0.0f, 2476, 100},
    {0.30000001192092896f, 2714, 100},
    {0.6000000238418579f, 2763, 100},
    {0.9000000357627869f, 2747, 100},
    {1.2000000476837158f, 2944, 100},
    {1.5f, 3093, 100},
    {1.8000000715255737f, 3240, 100},
    {2.0999999046325684f, 3393, 100},
    {2.4000000953674316f, 3550, 100},
    {2.6999998092651367f, 3707, 100},
    {3.0f, 3868, 100},
    {3.3000001907348633f, 4031, 100},
    {3.6000001430511475f, 4197, 100},
    {3.8999998569488525f, 4365, 100},
    {4.199999809265137f, 4535, 100},
    {4.5f, 4707, 100},
    {4.800000190734863f, 4882, 100},
    {5.100000381469727f, 5058, 100},
    {5.399999618530273f, 5230, 100},
    {5.699999809265137f, 5409, 100},
    {6.0f, 5591, 100},
    {6.299999713897705f, 5773, 100},
    {6.600000381469727f, 5958, 100},
    {6.899999618530273f, 6144, 100},
    {7.200000286102295f, 6330, 100},
    {7.5f, 6518, 100},
    {7.799999713897705f, 6542, 16},
    {8.100000381469727f, 6430, 0},
    {8.399999618530273f, 6328, 14},
    {8.700000762939453f, 6359, 76},
    {9.0f, 6538, 100},
    {9.299999237060547f, 6727, 100},
    {9.600000381469727f, 6916, 100},
    {9.899999618530273f, 7105, 100},
    {10.200000762939453f, 7295, 100},
    {10.5f, 7485, 100},
    {10.799999237060547f, 7675, 100},
    {11.100000381469727f, 7866, 100},
    {11.399999618530273f, 8058, 100},
    {11.700000762939453f, 8234, 90},
    {12.0f, 8048, 3},
    {12.299999237060547f, 7614, 0},
    {12.59999942779541f, 7136, 0},
    {12.90000057220459f, 6689, 0},
    {13.200000762939453f, 6246, 0},
    {13.5f, 5909, 0},
    {13.799999237060547f, 5722, 0},
    {14.09999942779541f, 5582, 0},
    {14.40000057220459f, 8915, 62},
    {14.700000762939453f, 9083, 68},
    {15.0f, 8884, 6},
    {15.299999237060547f, 8618, 0},
    {15.59999942779541f, 8182, 0},
    {15.90000057220459f, 7646, 0},
    {16.200000762939453f, 7014, 0},
    {16.5f, 6275, 0},
    {16.799999237060547f, 5443, 0},
    {17.099998474121094f, 4696, 0},
    {17.400001525878906f, 4412, 0},
    {17.700000762939453f, 4134, 0},
    {18.0f, 3862, 0},
    {18.299999237060547f, 3595, 0},
    {18.599998474121094f, 3335, 0},
    {18.900001525878906f, 3079, 0},
    {19.200000762939453f, 2829, 0},
    {19.5f, 2582, 0},
    {19.799999237060547f, 2342, 0},
    {20.099998474121094f, 2106, 0},
};

EngRevDataPoint RevPat9[57] = {
    {0.0f, 1588, 0},
    {0.30000001192092896f, 1546, 49},
    {0.6000000238418579f, 1580, 50},
    {0.9000000357627869f, 1701, 76},
    {1.2000000476837158f, 1983, 94},
    {1.5f, 2410, 100},
    {1.8000000715255737f, 2856, 100},
    {2.0999999046325684f, 3318, 100},
    {2.4000000953674316f, 3785, 100},
    {2.6999998092651367f, 4266, 100},
    {3.0f, 4759, 100},
    {3.3000001907348633f, 5266, 100},
    {3.6000001430511475f, 5597, 70},
    {3.8999998569488525f, 5379, 0},
    {4.199999809265137f, 5193, 28},
    {4.5f, 5612, 100},
    {4.800000190734863f, 6160, 100},
    {5.100000381469727f, 6729, 100},
    {5.399999618530273f, 7335, 100},
    {5.699999809265137f, 7977, 94},
    {6.0f, 7922, 7},
    {6.299999713897705f, 7648, 0},
    {6.600000381469727f, 7363, 0},
    {6.899999618530273f, 7294, 30},
    {7.200000286102295f, 7890, 100},
    {7.5f, 8600, 100},
    {7.799999713897705f, 9347, 100},
    {8.100000381469727f, 9884, 90},
    {8.399999618530273f, 9648, 3},
    {8.700000762939453f, 9380, 0},
    {9.0f, 8849, 0},
    {9.299999237060547f, 8384, 0},
    {9.600000381469727f, 7958, 0},
    {9.899999618530273f, 7550, 0},
    {10.200000762939453f, 7170, 0},
    {10.5f, 6808, 0},
    {10.799999237060547f, 6460, 0},
    {11.100000381469727f, 6132, 0},
    {11.399999618530273f, 5827, 0},
    {11.700000762939453f, 5105, 0},
    {12.0f, 4390, 0},
    {12.299999237060547f, 3671, 0},
    {12.59999942779541f, 3038, 0},
    {12.90000057220459f, 3339, 0},
    {13.200000762939453f, 3644, 0},
    {13.5f, 3558, 0},
    {13.799999237060547f, 3305, 0},
    {14.09999942779541f, 3049, 0},
    {14.40000057220459f, 2799, 0},
    {14.700000762939453f, 2553, 0},
    {15.0f, 2313, 0},
    {15.299999237060547f, 2077, 0},
    {15.59999942779541f, 1847, 0},
    {15.90000057220459f, 1612, 0},
    {16.200000762939453f, 1372, 0},
    {16.5f, 1132, 0},
    {16.799999237060547f, 1004, 0},
};

EngRevDataPoint RevPat10[35] = {
    {0.0f, 1864, 96},
    {0.30000001192092896f, 3111, 100},
    {0.6000000238418579f, 4570, 100},
    {0.9000000357627869f, 6211, 100},
    {1.2000000476837158f, 7707, 81},
    {1.5f, 8127, 47},
    {1.8000000715255737f, 8455, 49},
    {2.0999999046325684f, 8571, 38},
    {2.4000000953674316f, 8611, 38},
    {2.6999998092651367f, 8650, 38},
    {3.0f, 8689, 38},
    {3.3000001907348633f, 8731, 38},
    {3.6000001430511475f, 8629, 24},
    {3.8999998569488525f, 8023, 0},
    {4.199999809265137f, 7315, 0},
    {4.5f, 6590, 0},
    {4.800000190734863f, 5879, 0},
    {5.100000381469727f, 5290, 21},
    {5.399999618530273f, 6618, 100},
    {5.699999809265137f, 6547, 16},
    {6.0f, 5839, 0},
    {6.299999713897705f, 7064, 83},
    {6.600000381469727f, 7489, 37},
    {6.899999618530273f, 6814, 0},
    {7.200000286102295f, 6098, 0},
    {7.5f, 5376, 0},
    {7.799999713897705f, 4663, 0},
    {8.100000381469727f, 3947, 0},
    {8.399999618530273f, 3227, 0},
    {8.700000762939453f, 2525, 0},
    {9.0f, 2187, 0},
    {9.299999237060547f, 1947, 0},
    {9.600000381469727f, 1707, 0},
    {9.899999618530273f, 1467, 0},
    {10.200000762939453f, 1227, 0},
};

EngRevDataPoint RevPat11[31] = {
    {0.0f, 1148, 30},
    {0.30000001192092896f, 2207, 100},
    {0.6000000238418579f, 3517, 100},
    {0.9000000357627869f, 5035, 100},
    {1.2000000476837158f, 6716, 100},
    {1.5f, 8489, 100},
    {1.8000000715255737f, 9788, 100},
    {2.0999999046325684f, 9508, 16},
    {2.4000000953674316f, 8852, 0},
    {2.6999998092651367f, 8161, 0},
    {3.0f, 7450, 0},
    {3.3000001907348633f, 6733, 0},
    {3.6000001430511475f, 6013, 0},
    {3.8999998569488525f, 6603, 60},
    {4.199999809265137f, 8317, 100},
    {4.5f, 8107, 16},
    {4.800000190734863f, 7414, 0},
    {5.100000381469727f, 7371, 30},
    {5.399999618530273f, 9029, 100},
    {5.699999809265137f, 9892, 100},
    {6.0f, 9783, 70},
    {6.299999713897705f, 9170, 0},
    {6.600000381469727f, 8492, 0},
    {6.899999618530273f, 7793, 0},
    {7.200000286102295f, 7077, 0},
    {7.5f, 6360, 0},
    {7.799999713897705f, 5646, 0},
    {8.100000381469727f, 4927, 0},
    {8.399999618530273f, 4209, 0},
    {8.700000762939453f, 3496, 0},
    {9.0f, 2776, 0},
};

EngRevDataPoint RevPat12[30] = {
    {0.0f, 1220, 30},
    {0.30000001192092896f, 2300, 100},
    {0.6000000238418579f, 3634, 100},
    {0.9000000357627869f, 5163, 100},
    {1.2000000476837158f, 6849, 100},
    {1.5f, 7537, 42},
    {1.8000000715255737f, 7288, 21},
    {2.0999999046325684f, 6711, 0},
    {2.4000000953674316f, 5991, 0},
    {2.6999998092651367f, 6775, 83},
    {3.0f, 8390, 90},
    {3.3000001907348633f, 8085, 3},
    {3.6000001430511475f, 8402, 60},
    {3.8999998569488525f, 9433, 70},
    {4.199999809265137f, 9375, 30},
    {4.5f, 9824, 70},
    {4.800000190734863f, 9844, 30},
    {5.100000381469727f, 9837, 70},
    {5.399999618530273f, 9919, 70},
    {5.699999809265137f, 9644, 40},
    {6.0f, 9840, 60},
    {6.299999713897705f, 9784, 70},
    {6.600000381469727f, 9172, 0},
    {6.899999618530273f, 8492, 0},
    {7.200000286102295f, 7795, 0},
    {7.5f, 7079, 0},
    {7.799999713897705f, 6360, 0},
    {8.100000381469727f, 5649, 0},
    {8.399999618530273f, 4927, 0},
    {8.700000762939453f, 4210, 0},
};

#pragma optimize("y", off)
void SFXCTL_Physics::UpdateNIS(float TotalTime, float deltaTime)
{
    if (eCurNisRevingState == NIS_OFF) {
        eCurNisRevingState = NIS_OFF;
        if (PattternPlay) {
            PattternPlay = false;
            pRevData = 0;
            switch (PatternNumber) {
            case 6: pRevData = RevPat6; NumDataPoints = 22; break;
            case 7: pRevData = RevPat7; NumDataPoints = 19; break;
            case 8: pRevData = RevPat8; NumDataPoints = 67; break;
            case 9: pRevData = RevPat9; NumDataPoints = 56; break;
            case 10: pRevData = RevPat10; NumDataPoints = 34; break;
            case 11: pRevData = RevPat11; NumDataPoints = 30; break;
            case 12: pRevData = RevPat12; NumDataPoints = 29; break;
            default: pRevData = RevPat5; NumDataPoints = 27; break;
            }
            if (pRevData) {
                eCurNisRevingState = NIS_PATTERN_ON;
                Slope RPMSlope(static_cast<float>(pRevData[0].RPM),
                    static_cast<float>(pRevData[1].RPM), pRevData[0].time, pRevData[1].time);
                Slope TRQSlope(static_cast<float>(pRevData[0].Trq),
                    static_cast<float>(pRevData[1].Trq), pRevData[0].time, pRevData[1].time);
                NISRPM = RPMSlope.GetValue(TimeIntoRev);
                NISTRQ = TRQSlope.GetValue(TimeIntoRev);
            }
        } else {
            TimeIntoRev = TotalTime;
            CarID = GetPhysCar()->GetNISCarID();
            if (CarID < 0) return;
            if (!g_pNISRevMgr->IsInitialized) return;
            if (g_pNISRevMgr->m_EngineDataSet[CarID].NumPoints <= 1) return;
            TimeIntoRev = TotalTime;
            eCurNisRevingState = NIS_PATTERN_ON;
            NumDataPoints = static_cast<int>(static_cast<unsigned int>(
                g_pNISRevMgr->m_EngineDataSet[CarID].NumPoints) - 1u);
            pRevData = g_pNISRevMgr->m_EngineDataSet[CarID].DataPoints;
        }
    }

    if (eCurNisRevingState == NIS_PATTERN_ON) {
        if (TotalTime < 0.0010000000474974513f)
            TimeIntoRev = static_cast<float>((deltaTime) + TimeIntoRev);
        else TimeIntoRev = TotalTime;
        while (TimeIntoRev > pRevData[1].time) {
            if (eCurNisRevingState == NIS_OFF) break;
            NumDataPoints = static_cast<int>(static_cast<unsigned int>(NumDataPoints) - 1u);
            if (NumDataPoints == 0) eCurNisRevingState = NIS_OFF;
            else ++pRevData;
        }
        if (eCurNisRevingState != NIS_OFF) {
            Slope RPMSlope(static_cast<float>(pRevData[0].RPM),
                static_cast<float>(pRevData[1].RPM), pRevData[0].time, pRevData[1].time);
            Slope TRQSlope(static_cast<float>(pRevData[0].Trq),
                static_cast<float>(pRevData[1].Trq), pRevData[0].time, pRevData[1].time);
            NISRPM = RPMSlope.GetValue(TimeIntoRev);
            NISTRQ = TRQSlope.GetValue(TimeIntoRev);
        }
        IPlayer* player = IPlayer::First(PLAYER_LOCAL);
        if (player) {
            IHud* hud = player->GetHud();
            if (hud) {
                ICountdown* countdown;
                hud->PcQueryInterface(&countdown);
                if (countdown) {
                    const float timeLeft = countdown->GetSecondsBeforeRaceStart();
                    if (timeLeft < 1.0f && timeLeft > 0.0f)
                        eCurNisRevingState = NIS_MERGE_WITH_PHYSICS;
                }
            }
        }
    } else if (eCurNisRevingState == NIS_MERGE_WITH_PHYSICS) {
        NISTRQ = m_pEAXCar->GetPhysRPM() < PhysicsRPM ? 100.0f : 0.0f;
        const float previousRPM = m_pEAXCar->GetPhysRPM();
        const float targetRPM = PhysicsRPM;
        const float upperRPM = (previousRPM) + 500.0f;
        const float lowerRPM = (previousRPM) - 500.0f;
        NISRPM = static_cast<float>(targetRPM > upperRPM ? upperRPM :
            (targetRPM < lowerRPM ? lowerRPM : (targetRPM)));
    } else {
        NISRPM = static_cast<float>(static_cast<float>(NISRPM) - 500.0f);
        NISTRQ = static_cast<float>(static_cast<float>(NISTRQ) - 15.0f);
    }

    if (!(NISRPM > 1000.0f)) NISRPM = 1000.0f;
    else if (NISRPM > 10000.0f) NISRPM = 10000.0f;
    if (!(NISTRQ > 0.0f)) NISTRQ = 0.0f;
    else if (NISTRQ > 100.0f) NISTRQ = 100.0f;
    PhysicsRPM = NISRPM;
    PhysicsTRQ = NISTRQ;
    IsAccelerating = NISTRQ > 30.0f;
    m_fThrottle = NISTRQ;
    m_pEAXCar->SetPhysTRQ(NISTRQ);
    m_pEAXCar->SetPhysRPM(PhysicsRPM);
    m_pEAXCar->SetIsAccelerating(static_cast<float>(IsAccelerating));
    m_pEAXCar->SetCurGear(m_CurGear);
    m_pEAXCar->SetThrottle(m_fThrottle);
}
#pragma optimize("", on)
