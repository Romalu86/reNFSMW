#include "../Identifiers/AnimationFlags.hpp"
#include "GenericNISControlScenario.hpp"
#include "AnimEntity_WorldEntity.hpp"
#include <cmath>
#include "../../bware/inc/bware.hpp"
static unsigned int WAM_NIS_GENERIC_CONTROL_MSG=bStringHash("WAM_NIS_GENERIC_CONTROL_MSG");

GenericNISControlScenario::GenericNISControlScenario() {}

void GenericNISControlScenario::HandleEventMessage(CWorldAnimEntityTree* entity_tree,unsigned int wa_msg,void* data)
{
    if(wa_msg!=WAM_NIS_GENERIC_CONTROL_MSG) return;
    GenericNISControlScenarioInfo* info=static_cast<GenericNISControlScenarioInfo*>(data);
    const bool immediate=std::fabs(static_cast<double>(info->len))<0.000001;
    int open;
    if(std::fabs(static_cast<double>(info->pos-1.0f))<0.000001) open=1;
    else if(std::fabs(static_cast<double>(info->pos))<0.000001) open=0;
    else open=-1;
    const float frameLength=info->len;
    for(bPNode* node=entity_tree->instantiated_world_anim_entities.GetHead();node!=entity_tree->instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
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
                    ctrl->ClearFlags(AC_START_DELAY_MASK);
                    ctrl->Play();
                    ctrl->ApplySpeedModifier(factor);
                }
            }
        }
    }
}
