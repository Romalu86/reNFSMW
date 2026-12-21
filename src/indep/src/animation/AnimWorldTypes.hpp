#pragma once
#include "../../bware/inc/bMath.hpp"
enum eControlScenarioType { eCST_ERROR=-1,eCST_TriggerZone=0,eCST_NIS_Generic=1,eCST_FwdRevTrack=2,eCST_NUM_TYPES=3 };
struct WorldAnimInstance {
    unsigned int unique_instance_id,anim_tree_name_hash;
    int section_number;
    unsigned int play_flags;
    float speed,master_delay,loop_delay;
    unsigned short begin_range,end_range;
    unsigned int start_trigger_hash,stop_trigger_hash,lodb_hash,lodz_hash;
    unsigned int named_range_hash,event_track_hash,track_num;
    short track_dir;
    unsigned short pad0;
    bMatrix4 instance_matrix;
    bVector3 bbox_min,bbox_max;
};
struct WorldAnimEntityInfo {
    WorldAnimEntityInfo();
    unsigned int mTypeID,mThisInstanceNameHash,mParentInstanceNameHash,mModelHash,mLODB,mLODZ;
    WorldAnimEntityInfo* mParentEntityInfo;
    unsigned int padB,mAnimTreeHash,mAnimNameHash;
    unsigned char mAnimContentFlags;
    signed char mParentIndex;
    unsigned short padC;
    WorldAnimInstance* instance_data;
    bMatrix4 mLocalMatrix;
};
struct WorldAnimNamedRange { unsigned int name_hash,range,pad0,pad1; };
