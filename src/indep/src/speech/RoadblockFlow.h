#pragma once
#include "SpeechFlow.h"
#include "../misc/Timer.hpp"
#include "../misc/Hermes.h"
class MNotifySpeechStatus; class MReqBackup; class MReqRoadBlock; class MNotifyMusicFlow; class IRoadBlock;
namespace Speech {



struct RoadblockFlow : public SpeechFlow {
    enum State {
        kTransition = -1,
        kWaiting = 0,
        kTerminal = 999,
    };
    enum RBFlowState {
        SETUP = 1 << 0,
        LOS = 1 << 1,
        HELIJOINED = 1 << 2,
        AVERTED = 1 << 3,
        NAILED_SPIKES = 1 << 4,
        NAILED_OTHEROBJ = 1 << 5,
        NAILED_VEHICLE = 1 << 6,
        ENGAGED = 1 << 7,
        POSITIONED = 1 << 8,
        REQUESTED = 1 << 9,
        RB_ENABLED = 1 << 10,
        HELIRB_ENABLED = 1 << 11,
        SPIKES_ENABLED = 1 << 12,
        CALLED_4_SPIKES = 1 << 13,
        CALLED_4_NORMAL = 1 << 14,
        CALLED_4_HELI = 1 << 15,
        CALL_DENIED = 1 << 16,
        RESET_PENDING = 1 << 17,
        OUTCOMETIMERSET = 1 << 18,
        REQ_SERVICE = 1 << 28,
    };

    RoadblockFlow(); 

    ~RoadblockFlow() ;

    
    void Update() ;
    bool IsTransitionable() ;
    void Reset() ;

    void NailedSomethingInRB(unsigned int what);

    
    bool HasNailedSpikes();

  private:
    RoadblockFlow(const RoadblockFlow &);
    RoadblockFlow &operator=(const RoadblockFlow &);

    void Request();

    void Setup();

    void Approach();

    void Effect();

    void Terminal();

    void Service();

    void SyncRoadblock();

    void MessageReqHeliJoinRB(const MReqRoadBlock &message);

    void MessageRoadBlockDodged(const MReqRoadBlock &message);

    void MessagePositionUpdate(const MReqRoadBlock &message);

    void MessageEventComplete(const MNotifySpeechStatus &message);

    Timer mT_setup;           
    Timer mT_engaged;         
    Timer mT_averted;         
    Timer mT_reset;           
    float mLoDist2RB;         
    unsigned int mFlags;      
    int mSpikeOffset;         
    IRoadBlock *mPertinentRB; 
    int mNumBlocks;           

    Hermes::HHANDLER mMsgReqHeliJoinRB; 

    Hermes::HHANDLER mMsgRoadBlockDodged; 

    Hermes::HHANDLER mMsgPosition; 

    Hermes::HHANDLER mMsgNotifyEventCompletion; 
};

};


inline bool Speech::RoadblockFlow::HasNailedSpikes()
{
    return (mFlags & NAILED_SPIKES) != 0;
}
