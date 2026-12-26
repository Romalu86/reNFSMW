#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/Menus.hpp"
#include "../menuscreens/common/FEIconScrollerMenu.hpp"
#include "../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEList.h"
#include "../FEPackageData.hpp"
char* GetLocalizedString(unsigned int string_label);
class PMSave : public IconOption
{ public: PMSave(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~PMSave() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class PMLoad : public IconOption
{ public: PMLoad(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~PMLoad() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class PMDelete : public IconOption
{ public: PMDelete(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~PMDelete() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class PMCreateNew : public IconOption
{ public: PMCreateNew(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~PMCreateNew() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class PMPopDelete : public IconOption
{ public: PMPopDelete(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~PMPopDelete() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class UIProfileManager : public IconScrollerMenu
{
public: UIProfileManager(ScreenConstructorData* sd); ~UIProfileManager() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private: void Setup() ; void Refresh(); PMSave* mpSave;
};
class UIDeleteProfile : public IconScrollerMenu
{
public: UIDeleteProfile(ScreenConstructorData* sd); ~UIDeleteProfile() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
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
    if (data==FE_KEY_BUTTON_PRESSED) MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_SAVE_PROFILE,0,0,FE_CARD_NO_MESSAGE,FE_CARD_NO_MESSAGE);
}

void PMLoad::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_LOAD_PROFILE,0,0,FE_MSG_PROFILE_OPERATION_COMPLETE,FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT);
}

void PMDelete::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_DELETE_PROFILE,0,0,FE_CARD_NO_MESSAGE,FE_CARD_NO_MESSAGE);
}

void PMCreateNew::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_CREATE_PROFILE,0,0,FE_CARD_NO_MESSAGE,FE_CARD_NO_MESSAGE);
}

void PMPopDelete::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackageSwitch("MC_DeleteProfile.fng",0,0,false);
}

UIProfileManager::UIProfileManager(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup(); FEPrintf(GetPackageName(),FE_KEY_HEADER_TEXT,GetLocalizedString(FE_TEXT_ALIAS_MANAGER));
}

UIDeleteProfile::UIDeleteProfile(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup(); FEPrintf(GetPackageName(),FE_KEY_HEADER_TEXT,GetLocalizedString(FE_KEY_PROFILE));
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
        FEPrintf(GetPackageName(),FE_KEY_PLAYER_NAME,FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    else FEngSetInvisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
    FEObject* feObject=mpSave->FEngObject;
    if (feObject) feObject->SetColor(FEColor(mpSave->OriginalColor),false);
    RefreshHeader();
}


void UIProfileManager::Setup()
{
    mpSave=::new (__FILE__,__LINE__) PMSave(FE_TEXTURE_GENERIC_ICON_SAVE,FE_KEY_SAVE,0);
    AddOption(::new (__FILE__,__LINE__) PMCreateNew(FE_TEXTURE_MAIN_ICON_PROFILE_ADD,FE_KEY_CREATE,0));
    AddOption(::new (__FILE__,__LINE__) PMLoad(FE_TEXTURE_GENERIC_ICON_LOAD,FE_KEY_LOAD,0));
    AddOption(mpSave);
    AddOption(::new ("PMDelete", 0) PMDelete(FE_ICON_PROFILE_DELETE,FE_KEY_DELETE,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    Refresh();
}

#pragma inline_depth(0)
void UIProfileManager::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    if (msg==FE_KEY_PAD_BACK) cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
    else if (msg==FE_KEY_MEMORY_CARD_OPERATION_COMPLETE) { FEDatabase->RefreshCurrentRide(); Refresh(); }
    else if (msg==FE_KEY_INIT_COMPLETE) Refresh();
}
#pragma inline_depth()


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
        FEPrintf(GetPackageName(),FE_KEY_PLAYER_NAME,FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    else FEngSetInvisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
    RefreshHeader();
    FEDatabase->RefreshCurrentRide();
}
void UIDeleteProfile::Setup()
{
    AddOption(::new (__FILE__,__LINE__) PMCreateNew(FE_TEXTURE_MAIN_ICON_PROFILE_ADD,FE_KEY_CREATE,0));
    AddOption(::new ("PMDelete", 0) PMDelete(FE_ICON_PROFILE_DELETE,FE_TEXT_DELETE,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    PcRefreshDisplay();
}
void UIDeleteProfile::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackageSwitch("MC_ProfileManager.fng",0,0,false);
        break;
    case FE_KEY_MEMORY_CARD_OPERATION_COMPLETE:
        PcRefreshDisplay();
        break;
    }
}
#if UINTPTR_MAX == 0xffffffffu


#endif
