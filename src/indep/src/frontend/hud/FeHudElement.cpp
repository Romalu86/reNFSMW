#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FeHudElement.hpp"


// PC 0058BBD0 | PS2 RegisterGroup__10HudElementUi
#pragma optimize("s", on)
FEGroup* HudElement::RegisterGroup(unsigned int hash)
{
    FEGroup* group=FEngFindGroup(pPackageName,hash);
    if (group) {
        for (FEObject* child=group->GetFirstChild();child;child=child->GetNext()) {
            if (child->Type==FE_Group) RegisterGroup(child->NameHash);
            else Objects.AddTail(child);
        }
    }
    return group;
}
#pragma optimize("", on)


// PC 005793F0 | PS2 Toggle__10HudElementUl
void HudElement::Toggle(HudFeaturesType features)
{
    CurrentHudFeatures=features;
    bool visible=(features & Mask)!=0;
    for (bPNode* node=Objects.GetHead();node!=Objects.EndOfList();node=node->GetNext()) {
        FEObject* object=static_cast<FEObject*>(node->GetObject());
        if (visible) FEngSetVisible(object);
        else FEngSetInvisible(object);
    }
}
