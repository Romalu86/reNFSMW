#include "STATEMGR_CarState.hpp"
#include "../../SoundConn.h"
#include "../../EAXSndUtil.h"
#include "../../../EAXSound/SndCamera.hpp"
#include "../../../interfaces/simactivities/INIS.h"
#include "../../../Sim/Simulation.h"
#include "../../../generated/attribsys/classes/engineaudio.h"
#include "AudioStateManagerTypes.hpp"
#include "../../EAXSound.hpp"
#include "../../../frontend/database/FEDatabase.hpp"
#include <algorithm>
#pragma data_seg(push, ".data$461")
bool CSTATEMGR_CarState::CopsCanBeInGame = true;
#pragma data_seg(pop)

// PC CRT00885A30..00885AA5 and matching exit callbacks establish these
// four original containers and their construction order.
#pragma bss_seg(push, ".bss$697")
UTL::FixedVector<EngineMappingPair, 24, 16> CSTATEMGR_CarState::FinalMapping;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$698")
UTL::FixedVector<unsigned int, 8, 16> CSTATEMGR_CarState::FinalEngines;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$696")
UTL::FixedVector<unsigned int, 8, 16> CSTATEMGR_CarState::FinalCopV8Engines;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$702")
UTL::FixedVector<CSTATEMGR_CarState::EngToCarStruct, 24, 16> CSTATEMGR_CarState::EngineToCarMapping;
#pragma bss_seg(pop)
int DEBUG_CAR_BANK_TEST_CASE = -1;
// The supplied PC code indexes four entries. PS2 retained the original name
// but has only three entries; the PC table is authoritative for this extent.
static unsigned int V8CopEngines[4] = {
    0xF6A7F776u, 0x6F1563C2u, 0xEFF995DDu, 0x7A947AB6u
};

// PC 004E6480; R24 independent native audit in evidence.
bool sort_engine_priority(unsigned int firstkey, unsigned int secondkey)
{
    Attrib::Gen::engineaudio First(firstkey, 0, 0);
    Attrib::Gen::engineaudio Second(secondkey, 0, 0);
    return First.Priority() > Second.Priority();
}

// PC 004F30D0; R24 independent native audit in evidence.
void CSTATEMGR_CarState::ResetCarBanks()
{
    FinalMapping.clear();
    FinalEngines.clear();
    FinalCopV8Engines.clear();
    EngineToCarMapping.clear();
}

// PC 004EBD10; R24 independent native audit in evidence.
void CSTATEMGR_CarState::AddMapping(unsigned int key1, unsigned int key2)
{
    EngineMappingPair mapping;
    mapping.Start = key1;
    mapping.Finish = key2;
    const EngineMappingPair* nativeEnd = FinalMapping.end();
    for (const EngineMappingPair* nativeMapping = FinalMapping.begin();
         nativeMapping != nativeEnd; ++nativeMapping) {
        if (nativeMapping->Finish == key2 && nativeMapping->Start == key1) return;
    }
    FinalMapping.push_back(mapping);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void CSTATEMGR_CarState::UpdateParams(float t)
{
    for (CarSoundConn** iter = CarSoundConn::GetList().begin(); iter != CarSoundConn::GetList().end(); ++iter) {
        CarSoundConn* pconn = *iter;
        if (!pconn->mConnected) continue;
        EAX_CarState* eax_car = pconn->GetState();
        if (!eax_car || eax_car->GetContext() != m_CarContext) continue;
        CSTATE_Base* attached = m_pHeadStateObj;
        for (; attached; attached = attached->m_pNextState)
            if (attached->IsAttached() && attached->GetPhysCar() == eax_car) break;
        bool nativeAllowed = eax_car->IsSimUpdating();
        if (!nativeAllowed && (m_CarContext == static_cast<Sound::Context>(1) ||
                               m_CarContext == static_cast<Sound::Context>(2))) {
            INIS* nativeNis = INIS::Get();
            if (nativeNis) nativeAllowed = nativeNis->IsPlaying();
        }
        if (!nativeAllowed) {
            if (attached) attached->Detach();
            continue;
        }
        int CarID = 0;
        GetClosestPlayerCar(eax_car->GetPosition(), true, CarID);
        const bool IsInRadius = PcDistanceVector3(eax_car->GetPosition(), SndCamera::GetCamPos3(CarID)) < m_fConnectDistance;
        if (attached) {
            if (!IsInRadius) attached->Detach();
        } else if (IsInRadius) {
            CSTATE_Base* pFoundCar = GetFreeState(eax_car);
            if (pFoundCar && !(m_CarContext == static_cast<Sound::Context>(2) &&
                               Sim::GetUserMode() == static_cast<Sim::eUserMode>(1)))
                pFoundCar->Attach(eax_car);
        }
    }
    CSTATEMGR_Base::UpdateParams(t);
}

// PC 004F3200..004F334E.
void CSTATEMGR_CarState::DestroyCar(EAX_CarState* eax_car)
{
    if (eax_car->GetContext() != static_cast<Sound::Context>(1) &&
        eax_car->GetContext() != static_cast<Sound::Context>(2))
        return;
    const unsigned int engkey = eax_car->GetEngineInfo()->GetCollection();
    bool IsStillRefed = false;
    EngToCarStruct* iter = EngineToCarMapping.begin();
    while (iter != EngineToCarMapping.end()) {
        const EngToCarStruct engcarmap = *iter;
        if (engcarmap.pCar == eax_car)
            EngineToCarMapping.erase(iter, iter + 1);
        else {
            if (engcarmap.EngineKey == engkey)
                IsStillRefed = true;
            ++iter;
        }
    }
    if (CopsCanBeInGame && !FinalCopV8Engines.empty() && FinalCopV8Engines.front() == engkey)
        return;
    if (IsStillRefed)
        return;
    unsigned int* finditer = std::find(FinalEngines.begin(), FinalEngines.end(), engkey);
    if (finditer != FinalEngines.end())
        FinalEngines.erase(finditer, finditer + 1);
    unsigned int* finditer2 = std::find(FinalCopV8Engines.begin(), FinalCopV8Engines.end(), engkey);
    if (finditer2 != FinalCopV8Engines.end())
        FinalCopV8Engines.erase(finditer2, finditer2 + 1);
    EngineMappingPair* iter3 = FinalMapping.begin();
    while (iter3 != FinalMapping.end()) {
        const EngineMappingPair mapping = *iter3;
        if (mapping.Finish == engkey)
            FinalMapping.erase(iter3, iter3 + 1);
        else
            ++iter3;
    }
}

// PC 004F9020..004F9BCA. Three original FixedVector<uint,8,16> temporaries,
// original priority predicate, and the native STL sort retain the PC choices
// among equal-priority engines and the order of all attribute lifetimes.
void CSTATEMGR_CarState::ResolveCarBanks()
{
    UTL::FixedVector<unsigned int, 8, 16> AIEnginesWeWantToLoad;
    UTL::FixedVector<unsigned int, 8, 16> EnginesThatCanUpgradeToV8;
    UTL::FixedVector<unsigned int, 8, 16> EnginesThatAreV8;
    CSTATEMGR_AICar::bUsingGinsu = false;
    const bool copsAllowed = (FEDatabase->GetGameMode() & eFE_GAME_MODE_QUICK_RACE) == 0;
    if (DEBUG_CAR_BANK_TEST_CASE == -1) {
        for (CarSoundConn** iter = CarSoundConn::GetList().begin(); iter != CarSoundConn::GetList().end(); ++iter) {
            CarSoundConn* pconn = *iter;
            EAX_CarState* eax_car = pconn->GetState();
            if ((eax_car->GetContext() == static_cast<Sound::Context>(1) ||
                 eax_car->GetContext() == static_cast<Sound::Context>(2)) && !pconn->mConnected) {
                if (std::find(FinalEngines.begin(), FinalEngines.end(),
                        eax_car->GetEngineInfo()->GetCollection()) != FinalEngines.end())
                    continue;
                if (std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                        eax_car->GetEngineInfo()->GetCollection()) != AIEnginesWeWantToLoad.end())
                    continue;
                AIEnginesWeWantToLoad.push_back(eax_car->GetEngineInfo()->GetCollection());
            }
        }
        if (AIEnginesWeWantToLoad.empty())
            return;
        const int NumEnginesWeWantToLoad = static_cast<int>(AIEnginesWeWantToLoad.size() + FinalEngines.size());
        if (!copsAllowed) {
            if (NumEnginesWeWantToLoad <= 4)
                goto FinalizeEngines;
        } else {
            if (NumEnginesWeWantToLoad <= 3)
                goto FinalizeEngines;
            if (NumEnginesWeWantToLoad <= 4 && !EnginesThatAreV8.empty())
                goto FinalizeEngines;
        }
    }

    UTL::Std::NativeSort(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
        static_cast<int>(AIEnginesWeWantToLoad.size()), &sort_engine_priority);
    for (unsigned int* iter = AIEnginesWeWantToLoad.begin(); iter != AIEnginesWeWantToLoad.end(); ++iter) {
        const unsigned int EngKey = *iter;
        Attrib::Gen::engineaudio AIEngine(EngKey, 0, 0);
        if (AIEngine.MaybeV8())
            EnginesThatCanUpgradeToV8.push_back(AIEngine.GetCollection());
        if (AIEngine.EngType() == eENGINE_V8)
            EnginesThatAreV8.push_back(AIEngine.GetCollection());
    }
    if (copsAllowed && FinalCopV8Engines.empty()) {
        static int LastV8Used;
        if (!EnginesThatAreV8.empty()) {
            LastV8Used = static_cast<int>(static_cast<unsigned int>(LastV8Used) % EnginesThatAreV8.size());
            FinalEngines.push_back(EnginesThatAreV8[LastV8Used]);
            FinalCopV8Engines.push_back(EnginesThatAreV8[LastV8Used]);
            AddMapping(EnginesThatAreV8[LastV8Used], EnginesThatAreV8[LastV8Used]);
            unsigned int* found = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                EnginesThatAreV8[LastV8Used]);
            AIEnginesWeWantToLoad.erase(found, found + 1);
            LastV8Used = static_cast<int>(static_cast<unsigned int>(LastV8Used) + 1u);
        } else {
            const unsigned int copengkey = V8CopEngines[g_pEAXSound->Random(4)];
            EnginesThatAreV8.push_back(copengkey);
            FinalEngines.push_back(copengkey);
            FinalCopV8Engines.push_back(copengkey);
            AddMapping(copengkey, copengkey);
        }
        LastV8Used = static_cast<int>(static_cast<unsigned int>(LastV8Used) % EnginesThatAreV8.size());
        while (!EnginesThatCanUpgradeToV8.empty()) {
            AddMapping(EnginesThatCanUpgradeToV8.front(), FinalEngines.front());
            unsigned int* found = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                EnginesThatCanUpgradeToV8.front());
            if (found != AIEnginesWeWantToLoad.end())
                AIEnginesWeWantToLoad.erase(found, found + 1);
            if (EnginesThatCanUpgradeToV8.begin())
                EnginesThatCanUpgradeToV8.erase(EnginesThatCanUpgradeToV8.begin(), EnginesThatCanUpgradeToV8.begin() + 1);
            LastV8Used = static_cast<int>(static_cast<unsigned int>(LastV8Used) + 1u);
            if (AIEnginesWeWantToLoad.size() + FinalEngines.size() <= 4u)
                goto FinalizeEngines;
            LastV8Used = static_cast<int>(static_cast<unsigned int>(LastV8Used) % EnginesThatAreV8.size());
        }
    }

MatchEngineGroups:
    for (int n = static_cast<int>(AIEnginesWeWantToLoad.size() - 1u); n >= 0; --n) {
        for (int m = n - 1; m >= 0; --m) {
            Attrib::Gen::engineaudio HighPriority(AIEnginesWeWantToLoad[m], 0, 0);
            Attrib::Gen::engineaudio LowerPriority(AIEnginesWeWantToLoad[n], 0, 0);
            if (HighPriority.EngType() == LowerPriority.EngType()) {
                AddMapping(AIEnginesWeWantToLoad[n], AIEnginesWeWantToLoad[m]);
                AddMapping(AIEnginesWeWantToLoad[m], AIEnginesWeWantToLoad[m]);
                FinalEngines.push_back(AIEnginesWeWantToLoad[m]);
                unsigned int* first = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                    AIEnginesWeWantToLoad[n]);
                unsigned int* second = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                    AIEnginesWeWantToLoad[m]);
                AIEnginesWeWantToLoad.erase(first, first + 1);
                AIEnginesWeWantToLoad.erase(second, second + 1);
                if (AIEnginesWeWantToLoad.size() + FinalEngines.size() <= 4u)
                    goto FinalizeEngines;
                goto MatchEngineGroups;
            }
        }
    }

    while (static_cast<int>(AIEnginesWeWantToLoad.size() - 1u) >= 0) {
        const int n = static_cast<int>(AIEnginesWeWantToLoad.size() - 1u);
        Attrib::Gen::engineaudio wantstoload(AIEnginesWeWantToLoad[n], 0, 0);
        for (int m = 0; m < static_cast<int>(FinalEngines.size()); ++m) {
            Attrib::Gen::engineaudio isloaded(FinalEngines[m], 0, 0);
            if (wantstoload.EngType() == isloaded.EngType()) {
                AddMapping(AIEnginesWeWantToLoad[n], FinalEngines[m]);
                unsigned int* first = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                    AIEnginesWeWantToLoad[n]);
                AIEnginesWeWantToLoad.erase(first, first + 1);
                if (AIEnginesWeWantToLoad.size() + FinalEngines.size() <= 4u)
                    goto FinalizeEngines;
                goto SelectNextEngine;
            }
        }
        {
            const unsigned int EngKey = AIEnginesWeWantToLoad[n];
            AddMapping(EngKey, FinalEngines[g_pEAXSound->Random(static_cast<int>(FinalEngines.size()))]);
            unsigned int* first = std::find(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.end(),
                AIEnginesWeWantToLoad[n]);
            AIEnginesWeWantToLoad.erase(first, first + 1);
            if (AIEnginesWeWantToLoad.size() + FinalEngines.size() <= 4u)
                goto FinalizeEngines;
        }
SelectNextEngine:
        ;
    }

FinalizeEngines:
    while (!AIEnginesWeWantToLoad.empty()) {
        const unsigned int eng = AIEnginesWeWantToLoad.front();
        FinalEngines.push_back(eng);
        AddMapping(eng, eng);
        AIEnginesWeWantToLoad.erase(AIEnginesWeWantToLoad.begin(), AIEnginesWeWantToLoad.begin() + 1);
    }
    for (CarSoundConn** iter = CarSoundConn::GetList().begin(); iter != CarSoundConn::GetList().end(); ++iter) {
        CarSoundConn* pconn = *iter;
        EAX_CarState* eax_car = pconn->GetState();
        if ((eax_car->GetContext() != static_cast<Sound::Context>(1) &&
             eax_car->GetContext() != static_cast<Sound::Context>(2)) || pconn->mConnected)
            continue;
        bool found = false;
        for (EngineMappingPair* mappingIt = FinalMapping.begin(); mappingIt != FinalMapping.end(); ++mappingIt) {
            if (found)
                break;
            const EngineMappingPair mapping = *mappingIt;
            if (eax_car->GetEngineInfo()->GetCollection() == mapping.Start) {
                found = true;
                eax_car->GetEngineInfo()->ChangeWithDefault(mapping.Finish);
                EngToCarStruct carmapping;
                carmapping.EngineKey = mapping.Finish;
                carmapping.pCar = eax_car;
                EngineToCarMapping.push_back(carmapping);
            }
        }
    }
}
