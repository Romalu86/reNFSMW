#pragma once
#include "../Identifiers/InterfaceLimits.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "WebOffer.hpp"
#include "../frontend/menuscreens/common/FEMenuScreen.hpp"
#include "../../bware/inc/bware.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include <cstdint>
#include "../frontend/menuscreens/Common/feWidget.hpp"
char* GetLocalizedString(unsigned int string_label);
class CWebOfferUG2 : public CWebOffer
{
public:
    struct SFEngNewsScreenData { MenuScreen* pParentScreen; const char* pNewsText; WebOfferNewsT WebOfferNews; };
    SFEngNewsScreenData m_NewsData; WebOfferAlertT m_AlertData;
    CWebOfferUG2();
    void SetOwner(MenuScreen* pOwner); void SetPendingAction(EProcessAction Action); void DismissDialog();
    const char* DecodeString(const char* pString,bool* pbWasLabel);
protected:
    void StartAlert(const WebOfferAlertT& AlertData) ;
    void StartHTTP(const WebOfferBusyT& BusyData) ;
    void StartNews(const char* pNewsText,const WebOfferNewsT& NewsData) ;
    EProcessAction ProcessAlert() ; EProcessAction ProcessHTTP() ; EProcessAction ProcessNews() ;
    void EndAlert() ; void EndHTTP() ; void EndNews() ; void Finished(int ResultCode) ;
    void PopulateAlertDialog();
private:
    EProcessAction m_PendingAction;
    const char* m_pCurrentFEngPackage;
    MenuScreen* m_pOwner;
    int m_Dialog;
    bool m_bAlertDialogPopulated;
};
class CUIWebOfferStart : public MenuScreen
{
public:
    CUIWebOfferStart(ScreenConstructorData* sd); ~CUIWebOfferStart() ;
    void Shutdown(); static void SetNextPackages(const char* pSuccessPackage,const char* pFailPackage);
    static void MakeURLScript2(const char* url,int message,int title,int failureMessage,int button,int timeoutSeconds,int exitCode);
    static void MakeURLScript(const char* url,int message,int title,int failureMessage,int button);
    static unsigned int MakeDialogButtonHash(int button);
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
private:
    CWebOfferUG2 m_WebOffer;
    MenuScreen* m_pCurrentWebOfferScreen;
    static char m_NextPackageSuccess[],m_NextPackageFail[],m_WebOfferScript[];
};

class CUIWebOfferScreen : public MenuScreen
{
public:
    struct SButtonInit { char* pButtonText; };
    CUIWebOfferScreen(ScreenConstructorData* sd);
    void InitialiseButtons(int num,SButtonInit* init,int first);
    CWebOffer::EProcessAction TestButtonMessage(unsigned int msg,FEObject* object);
protected:
    struct SButtons { unsigned int NameHash,HighlightNameHash; CWebOffer::EProcessAction Action; };
    SButtons m_Buttons[2]; unsigned char m_NumButtons;
};
class CUIWebOfferNews : public CUIWebOfferScreen
{
public:
    CUIWebOfferNews(ScreenConstructorData* data); ~CUIWebOfferNews() ;
    void NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    MenuScreen* m_pOwner; FEScrollBar m_ScrollBar; CTextScroller m_TextScroller;
    int m_iLastTopLine;
};
class CUIWebOfferForeignReg : public CUIWebOfferScreen
{
public:
    CUIWebOfferForeignReg(ScreenConstructorData* data); ~CUIWebOfferForeignReg() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    FEScrollBar m_ScrollBar;
    CTextScroller m_TextScroller;
};

inline CWebOfferUG2::CWebOfferUG2() : CWebOffer(),m_PendingAction(eProcessAction_Nothing),m_pCurrentFEngPackage(0),m_pOwner(0)
{

}

inline void CWebOfferUG2::SetOwner(MenuScreen* pOwner)
{
    m_pOwner=pOwner;
}

inline void CWebOfferUG2::SetPendingAction(CWebOffer::EProcessAction action)
{
    m_PendingAction=action;
}

inline const char* CWebOfferUG2::DecodeString(const char* pString, bool* pbWasLabel)
{
    if (pString && pString[0]=='0' && pString[1]=='x') {
        unsigned int hash=static_cast<unsigned int>(bStrToLong(pString));
        if (pbWasLabel) *pbWasLabel=true;
        return GetLocalizedString(hash);
    }
    if (pbWasLabel) *pbWasLabel=false;
    return pString;
}

#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../misc/BuildRegion.hpp"
const char* OLGetProductName(); const char* OLGetPlatform();
class ISOCodes { public: static const char* GetLanguageISOCode(); static const char* GetCountryISOCode(); };

inline CUIWebOfferStart::CUIWebOfferStart(ScreenConstructorData* sd) : MenuScreen(sd),m_WebOffer(),m_pCurrentWebOfferScreen(0)
{
    m_WebOffer.SetOwner(this); m_WebOffer.Initialise(WEB_OFFER_BUFFER_SIZE);
    CWebOffer::SOfferData data;
    data.pPersonaName=FEDatabase->GetOnlineSettings()->GetLobbyPersona();
    data.pProductName=OLGetProductName(); data.pPlatformName=OLGetPlatform();
    data.pLanguage=BuildRegion::GetLanguageISOCode(); data.pCountry=ISOCodes::GetCountryISOCode();
    data.pSLUSCode=BuildRegion::GetSlusCode(); data.pLobbyKey=""; data.pOfferURL=m_WebOfferScript;
    m_WebOffer.Start(data);
}

inline void CUIWebOfferStart::Shutdown()
{
    m_WebOffer.DismissDialog();m_WebOffer.Shutdown();
}

inline CUIWebOfferStart::~CUIWebOfferStart()
{
    Shutdown();
}

inline void CUIWebOfferStart::NotificationMessage(unsigned int Message, FEObject* pObject, unsigned int param1, unsigned int Param2)
{
    switch(Message) {
    case FE_KEY_OFFER_FINISHED:
        if (!param1) cFEng::Get()->QueuePackageSwitch(m_NextPackageSuccess,0,0,false);
        else cFEng::Get()->QueuePackageSwitch(m_NextPackageFail,0,0,false);
        return;
    case FE_KEY_OFFER_SCREEN_CLOSED:m_pCurrentWebOfferScreen=reinterpret_cast<MenuScreen*>(static_cast<std::uintptr_t>(param1));return;
    case FE_KEY_INPUT_NOTIFICATION:m_WebOffer.Tick();return;
    case FE_KEY_OFFER_CLOSE_NEWS:if (m_pCurrentWebOfferScreen) m_pCurrentWebOfferScreen->NotificationMessage(FE_KEY_OFFER_FINISHED,0,0,0);return;
    case FE_KEY_OFFER_IGNORED_DISCONNECT:case FE_KEY_OFFER_IGNORED_DISCONNECT_REPLY:return;
    case FE_KEY_OFFER_SET_PENDING_ACTION:m_WebOffer.SetPendingAction(static_cast<CWebOffer::EProcessAction>(param1));return;
    case FE_KEY_OFFER_SHUTDOWN:Shutdown();return;
    default:if ((Message&FE_KEY_OFFER_BUTTON_BASE)==FE_KEY_OFFER_BUTTON_BASE) m_WebOffer.SetPendingAction(static_cast<CWebOffer::EProcessAction>(Message&FE_KEY_OFFER_ACTION_MASK));return;
    }
}

inline unsigned int CUIWebOfferStart::MakeDialogButtonHash(int button)
{
    return static_cast<unsigned int>(button)|FE_KEY_OFFER_BUTTON_BASE;
}

inline void CUIWebOfferStart::SetNextPackages(const char* pSuccessPackage,const char* pFailPackage)
{
    bStrNCpy(m_NextPackageSuccess,pSuccessPackage,31);
    bStrNCpy(m_NextPackageFail,pFailPackage,31);
}
