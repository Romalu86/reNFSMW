#include "../menuscreens/common/FEIconScrollerMenu.hpp"
#include "../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEList.h"
#include "../FEPackageData.hpp"
char* GetLocalizedString(unsigned int);
// These declarations belong to this original CPP source; no inferred header is introduced.
class PMSave : public IconOption
{ public: PMSave(unsigned int,unsigned int,unsigned int); ~PMSave() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class PMLoad : public IconOption
{ public: PMLoad(unsigned int,unsigned int,unsigned int); ~PMLoad() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class PMDelete : public IconOption
{ public: PMDelete(unsigned int,unsigned int,unsigned int); ~PMDelete() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class PMCreateNew : public IconOption
{ public: PMCreateNew(unsigned int,unsigned int,unsigned int); ~PMCreateNew() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class PMPopDelete : public IconOption
{ public: PMPopDelete(unsigned int,unsigned int,unsigned int); ~PMPopDelete() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class UIProfileManager : public IconScrollerMenu
{
public: UIProfileManager(ScreenConstructorData*); ~UIProfileManager() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ; void Refresh(); PMSave* mpSave;
};
class UIDeleteProfile : public IconScrollerMenu
{
public: UIDeleteProfile(ScreenConstructorData*); ~UIDeleteProfile() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ; void PcRefreshDisplay();
};

PMSave::PMSave(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

PMLoad::PMLoad(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

PMDelete::PMDelete(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

PMCreateNew::PMCreateNew(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

PMPopDelete::PMPopDelete(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

PMSave::~PMSave()
{

}

PMLoad::~PMLoad()
{

}

PMDelete::~PMDelete()
{

}

PMCreateNew::~PMCreateNew()
{

}

PMPopDelete::~PMPopDelete()
{

}

void PMSave::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) MemcardEnter(pkg_name,pkg_name,0x2251u,0,0,0x0u,0x0u);
}

void PMLoad::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) MemcardEnter(pkg_name,pkg_name,0x411u,0,0,0x3A2BE557u,0x8867412Du);
}

void PMDelete::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) MemcardEnter(pkg_name,pkg_name,0x31u,0,0,0x0u,0x0u);
}

void PMCreateNew::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) MemcardEnter(pkg_name,pkg_name,0x61u,0,0,0x0u,0x0u);
}

void PMPopDelete::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) cFEng::Get()->QueuePackageSwitch("MC_DeleteProfile.fng",0,0,false);
}

UIProfileManager::UIProfileManager(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup(); FEPrintf(GetPackageName(),0x42ADB44Cu,GetLocalizedString(0xBCB18F38u));
}

UIDeleteProfile::UIDeleteProfile(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup(); FEPrintf(GetPackageName(),0x42ADB44Cu,GetLocalizedString(0xE6F55DF0u));
}

UIProfileManager::~UIProfileManager()
{

}

UIDeleteProfile::~UIDeleteProfile()
{

}

void UIProfileManager::Refresh()
{
    mpSave->IsGreyOut=!FEDatabase->bProfileLoaded;
    if (FEDatabase->bProfileLoaded)
    {
        FEngSetVisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
        FEPrintf(GetPackageName(),0xEB406FECu,FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    else FEngSetInvisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
    FEObject* object=mpSave->FEngObject;
    if (object) object->SetColor(FEColor(mpSave->OriginalColor),false);
    RefreshHeader();
}

// PC 00543300. Construct Save first, but insert it after Create and Load.
void UIProfileManager::Setup()
{
    mpSave=::new (__FILE__,__LINE__) PMSave(0x228B7E32u,0x001C8ACEu,0);
    AddOption(::new (__FILE__,__LINE__) PMCreateNew(0x43798644u,0x55423473u,0));
    AddOption(::new (__FILE__,__LINE__) PMLoad(0x2287E063u,0x0018ECFFu,0));
    AddOption(mpSave);
    AddOption(::new ("PMDelete", 0) PMDelete(0x0D9035CEu,0x56B00632u,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    Refresh();
}

#pragma inline_depth(0)
void UIProfileManager::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    if (msg==0x911AB364u) cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
    else if (msg==0x7E998E5Eu) { FEDatabase->RefreshCurrentRide(); Refresh(); }
    else if (msg==0x35F8620Bu) Refresh();
}
#pragma inline_depth()

// Original allocation factories, now supported by the full IconScroller geometry.
MenuScreen* CreateUIProfileManager(ScreenConstructorData* sd)
{
    return ::new ("CreateUIProfileManager", 0) UIProfileManager(sd);
}
MenuScreen* CreateUIDeleteProfile(ScreenConstructorData* sd)
{
    return ::new ("CreateUIDeleteProfile", 0) UIDeleteProfile(sd);
}
void UIDeleteProfile::PcRefreshDisplay()
{
    if (FEDatabase->bProfileLoaded)
    {
        FEngSetVisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
        FEPrintf(GetPackageName(),0xEB406FECu,FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    else FEngSetInvisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
    RefreshHeader();
    FEDatabase->RefreshCurrentRide();
}
void UIDeleteProfile::Setup()
{
    AddOption(::new (__FILE__,__LINE__) PMCreateNew(0x43798644u,0x55423473u,0));
    AddOption(::new ("PMDelete", 0) PMDelete(0x0D9035CEu,0x9F014666u,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    PcRefreshDisplay();
}
void UIDeleteProfile::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case 0x911AB364u:
        cFEng::Get()->QueuePackageSwitch("MC_ProfileManager.fng",0,0,false);
        break;
    case 0x7E998E5Eu:
        PcRefreshDisplay();
        break;
    }
}
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(UIProfileManager)==332,"UIProfileManager allocation");
static_assert(sizeof(UIDeleteProfile)==328,"UIDeleteProfile allocation");
#endif
