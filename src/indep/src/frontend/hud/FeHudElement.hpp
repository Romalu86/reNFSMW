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
// Original named data. PC witness offsets: Objects+8, pPackageName+10,
// Mask+18, CurrentHudFeatures+20, visibility+28. Production MSVC layout
// remains a separate verification obligation; no padding fields are added.
class HudElement {
    bPList<FEObject> Objects;
    const char* pPackageName;
    HudFeaturesType Mask, CurrentHudFeatures;
    bool mCurrentlySetVisible;
protected:
    void SetVerticalBarValue(FEImage*,float,float,float,float,bool);
    void SetHorizontalBarValue(FEImage*,float,float,float,float,bool);
public:
    HudElement(const char*,HudFeaturesType);
    virtual ~HudElement();
    virtual void Update(IPlayer*);
    FEString* RegisterString(const char*); FEString* RegisterString(unsigned int);
    FEImage* RegisterImage(const char*); FEImage* RegisterImage(unsigned int);
    FEObject* RegisterObject(const char*); FEObject* RegisterObject(unsigned int);
    FEMultiImage* RegisterMultiImage(unsigned int); FEGroup* RegisterGroup(unsigned int);
    const char* GetPackageName(); Car* GetHudCar(Player*);
    void Toggle(HudFeaturesType); bool IsElementVisible();
};

// PC 0059C930 | PS2 _$_10HudElement
inline HudElement::~HudElement()
{}

// PC 0059C960 | PS2 Update__10HudElementP7IPlayer
inline void HudElement::Update(IPlayer* player )
{}

inline FEString* HudElement::RegisterString(const char* name) { return RegisterString(FEHashUpper(name)); }

inline FEImage* HudElement::RegisterImage(const char* name) { return RegisterImage(FEHashUpper(name)); }

inline FEObject* HudElement::RegisterObject(const char* name) { return RegisterObject(FEHashUpper(name)); }

inline const char* HudElement::GetPackageName() { return pPackageName; }

inline bool HudElement::IsElementVisible() { if (CurrentHudFeatures & Mask) return true; return false; }

inline FEString* HudElement::RegisterString(unsigned int hash)
{
    FEString* object=FEngFindString(pPackageName,hash);
    if (object) Objects.bList::AddTail(new bPNode(object));
    return object;
}

inline FEImage* HudElement::RegisterImage(unsigned int hash)
{
    FEImage* object=FEngFindImage(pPackageName,hash);
    if (object) Objects.bList::AddTail(new bPNode(object));
    return object;
}

inline FEObject* HudElement::RegisterObject(unsigned int hash)
{
    FEObject* object=FEngFindObject(pPackageName,hash);
    if (object) Objects.bList::AddTail(new bPNode(object));
    return object;
}

inline FEMultiImage* HudElement::RegisterMultiImage(unsigned int hash)
{
    FEMultiImage* image=static_cast<FEMultiImage*>(FEngFindObject(pPackageName,hash));
    if (image) Objects.bList::AddTail(new bPNode(image));
    return image;
}

// PC 0059C990 | PS2 __10HudElementPCcUl
inline HudElement::HudElement(const char* name, HudFeaturesType mask)
: pPackageName(name), Mask(mask), CurrentHudFeatures(0), mCurrentlySetVisible(false) {}
