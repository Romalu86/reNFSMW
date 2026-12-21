#include "GenericNISControlScenario.hpp"
#include "AnimEntity_WorldEntity.hpp"
#include <cmath>
#include "../../bware/inc/bware.hpp"
static unsigned int WAM_NIS_GENERIC_CONTROL_MSG=bStringHash("WAM_NIS_GENERIC_CONTROL_MSG");

// Whole native44B9C0..44B9C9 installs only the actual final typed vptr.
// Automatic construction has0 source-function credit.
GenericNISControlScenario::GenericNISControlScenario() {}


void GenericNISControlScenario::HandleEventMessage(CWorldAnimEntityTree* tree,unsigned int message,void* data)
{
    if(message!=WAM_NIS_GENERIC_CONTROL_MSG) return;
    GenericNISControlScenarioInfo* info=static_cast<GenericNISControlScenarioInfo*>(data);
    const bool immediate=std::fabs(static_cast<double>(info->len))<0.000001;
    int open;
    if(std::fabs(static_cast<double>(info->pos-1.0f))<0.000001) open=1;
    else if(std::fabs(static_cast<double>(info->pos))<0.000001) open=0;
    else open=-1;
    const float frameLength=info->len;
    for(bPNode* node=tree->instantiated_world_anim_entities.GetHead();node!=tree->instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        if(info->entity_hash==entity->GetInstanceNameHash()) {
            CWorldAnimCtrl* ctrl=entity->GetAnimCtrl();
            if(ctrl) {
                if(immediate) {
                    if(open==1) ctrl->JumpToEndForTrigger();
                    else if(open==0) ctrl->JumpToBeginForTrigger();
                    else ctrl->SetEvalTime(info->pos*ctrl->GetAnimLength());
                } else {
                    const float factor=ctrl->GetAnimLength()/frameLength;
                    ctrl->SetTimeScale(1.0f);
                    ctrl->ClearFlags(0x180);
                    ctrl->Play();
                    ctrl->ApplySpeedModifier(factor);
                }
            }
        }
    }
}
