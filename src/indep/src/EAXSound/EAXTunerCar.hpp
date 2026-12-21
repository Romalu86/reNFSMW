#pragma once
#include "eaxcar.hpp"

class EAXTunerCar : public EAXCar
{
public:
    EAXTunerCar();
    virtual ~EAXTunerCar();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
    void PreLoadAssets() ;
    void ProcessSoundSphere(unsigned int id, int mode, bVector3* position, float radius) ;
    virtual int Play(void* request);
    void UpdateParams(float t) ;
    int SFXMessage(eSFXMessageType message, unsigned int param1, unsigned int param2) ;

    int m_playerID;
    float m_fCarVolume;
    bool BottomOutPlay;
    int BottomOutIntensity;
    bool TrunkBouncePlay;
    float TrunkBounceInstensity;
    bool PlayBackFire;
protected:
    bool bFirstUpdate;
    void FirstUpdate(float t);
    void UpdatePov() ;
    int UpdateRotation() ;
    static StateInfo s_StateInfo;
};
static_assert(sizeof(EAXTunerCar) == 0x140, "PC tuner audio state");


inline int EAXTunerCar::Play(void* request )
{
    return 0;
}


inline CSTATE_Base::StateInfo* EAXTunerCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}
