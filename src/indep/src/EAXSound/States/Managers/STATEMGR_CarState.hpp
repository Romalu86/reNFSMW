#pragma once
#include "STATEMGR_Base.hpp"
#include "../../EAXSoundTypes.h"
#include "../../../../libs/support/utility/UTLVector.h"
struct EngineMappingPair {
    unsigned int Start;
    unsigned int Finish;
};
// Original named declaration subset. Full manager/container ABI remains partial.
class CSTATEMGR_CarState : public CSTATEMGR_Base {
public:
    CSTATEMGR_CarState();
    ~CSTATEMGR_CarState() ;
    void UpdateParams(float t) ;
    Sound::Context m_CarContext;
    float m_fConnectDistance;
    static bool CopsCanBeInGame;
    static void ResolveCarBanks();
    static void ResetCarBanks();
    static void AddMapping(unsigned int key1, unsigned int key2);
    static void DestroyCar(EAX_CarState* eax_car);
    struct EngToCarStruct {
        unsigned int EngineKey;
        EAX_CarState* pCar;
    };
    static UTL::FixedVector<EngineMappingPair, 24, 16> FinalMapping;
    static UTL::FixedVector<unsigned int, 8, 16> FinalEngines;
    static UTL::FixedVector<unsigned int, 8, 16> FinalCopV8Engines;
    static UTL::FixedVector<EngToCarStruct, 24, 16> EngineToCarMapping;
};


inline CSTATEMGR_CarState::~CSTATEMGR_CarState()
{

}


inline CSTATEMGR_CarState::CSTATEMGR_CarState()
{
    m_CarContext = static_cast<Sound::Context>(1);
    m_fConnectDistance = 135.0f;
    CopsCanBeInGame = true;
}
