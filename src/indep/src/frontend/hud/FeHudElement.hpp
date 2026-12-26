#pragma once
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../bware/inc/bList.hpp"
#include "../../feng/FEObject.h"
#include "../../feng/FEList.h"
#include "../../feng/FEString.h"
#include "../../feng/FEImage.h"
#include "../../feng/FEMultiImage.h"
#include "../../feng/FEGroup.h"
class IPlayer; class Player; class Car;
typedef unsigned long long HudFeaturesType;

class HudElement {
    bPList<FEObject> Objects;
    const char* pPackageName;
    HudFeaturesType Mask, CurrentHudFeatures;
    bool mCurrentlySetVisible;
protected:
    void SetVerticalBarValue(FEImage* vertical_bar,float current_value,float max_value,float texture_offset_bottom,float texture_offset_top,bool top_down);
    void SetHorizontalBarValue(FEImage* bar,float current_value,float max_value,float offset_left,float offset_right,bool left_to_right);
public:
    HudElement(const char* name,HudFeaturesType mask);
    virtual ~HudElement();
    virtual void Update(IPlayer* player);
    FEString* RegisterString(const char* name); FEString* RegisterString(unsigned int hash);
    FEImage* RegisterImage(const char* name); FEImage* RegisterImage(unsigned int hash);
    FEObject* RegisterObject(const char* name); FEObject* RegisterObject(unsigned int hash);
    FEMultiImage* RegisterMultiImage(unsigned int hash); FEGroup* RegisterGroup(unsigned int hash);
    const char* GetPackageName(); Car* GetHudCar(Player* player);
    void Toggle(HudFeaturesType hud_features); bool IsElementVisible();
};

inline HudElement::~HudElement()
{}

inline void HudElement::Update(IPlayer* player )
{}

inline FEString* HudElement::RegisterString(const char* name) { return RegisterString(FEHashUpper(name)); }

inline FEImage* HudElement::RegisterImage(const char* name) { return RegisterImage(FEHashUpper(name)); }

inline FEObject* HudElement::RegisterObject(const char* name) { return RegisterObject(FEHashUpper(name)); }

inline const char* HudElement::GetPackageName() { return pPackageName; }

inline bool HudElement::IsElementVisible() { if (CurrentHudFeatures & Mask) return true; return false; }

inline FEString* HudElement::RegisterString(unsigned int hash)
{
    FEString* feString=FEngFindString(pPackageName,hash);
    if (feString) Objects.bList::AddTail(new bPNode(feString));
    return feString;
}

inline FEImage* HudElement::RegisterImage(unsigned int hash)
{
    FEImage* feImage=FEngFindImage(pPackageName,hash);
    if (feImage) Objects.bList::AddTail(new bPNode(feImage));
    return feImage;
}

inline FEObject* HudElement::RegisterObject(unsigned int hash)
{
    FEObject* feObject=FEngFindObject(pPackageName,hash);
    if (feObject) Objects.bList::AddTail(new bPNode(feObject));
    return feObject;
}

inline FEMultiImage* HudElement::RegisterMultiImage(unsigned int hash)
{
    FEMultiImage* image=static_cast<FEMultiImage*>(FEngFindObject(pPackageName,hash));
    if (image) Objects.bList::AddTail(new bPNode(image));
    return image;
}

inline HudElement::HudElement(const char* name, HudFeaturesType mask)
: pPackageName(name), Mask(mask), CurrentHudFeatures(0), mCurrentlySetVisible(false) {}
