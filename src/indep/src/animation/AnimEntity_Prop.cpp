#include "AnimEntity_Prop.hpp"
#include "../world/WorldModel.hpp"

CPropAnimEntity::~CPropAnimEntity()
{
    Purge();
}

bool CPropAnimEntity::Init(void* init_data,SpaceNode* parent_space_node)
{
    Purge();
    PropAnimEntityInfo* info=static_cast<PropAnimEntityInfo*>(init_data);
    mTypeID=info->mTypeID; mThisInstanceNameHash=info->mThisInstanceNameHash;
    mSpaceNode=CreateSpaceNode(0);
    mSpaceNode->SetParent(parent_space_node);
    mSpaceNode->SetNameHash(mThisInstanceNameHash);
    mSpaceNode->SetLocalMatrix(&info->mLocalMatrix);
    mWorldModel=new WorldModel(mSpaceNode,info->mLODNameHash,true);
    return true;
}

void CPropAnimEntity::Purge()
{
    if (mWorldModel) { delete mWorldModel; mWorldModel=0; }
    if (mSpaceNode) DeleteSpaceNode(mSpaceNode);
}

void CPropAnimEntity::SetTime(float timeValue)
{

}

void CPropAnimEntity::UpdateTimeStep(float time_step)
{

}
