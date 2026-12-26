#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FeHudElement.hpp"

#pragma optimize("s", on)
FEGroup* HudElement::RegisterGroup(unsigned int hash)
{
    FEGroup* feGroup=FEngFindGroup(pPackageName,hash);
    if (feGroup) {
        for (FEObject* child=feGroup->GetFirstChild();child;child=child->GetNext()) {
            if (child->Type==FE_Group) RegisterGroup(child->NameHash);
            else Objects.AddTail(child);
        }
    }
    return feGroup;
}
#pragma optimize("", on)

void HudElement::Toggle(HudFeaturesType hud_features)
{
    CurrentHudFeatures=hud_features;
    bool visible=(hud_features & Mask)!=0;
    for (bPNode* node=Objects.GetHead();node!=Objects.EndOfList();node=node->GetNext()) {
        FEObject* feObject=static_cast<FEObject*>(node->GetObject());
        if (visible) FEngSetVisible(feObject);
        else FEngSetInvisible(feObject);
    }
}
