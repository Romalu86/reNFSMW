#pragma once
#include "WebOffer.hpp"
#include "../frontend/menuscreens/common/FEMenuScreen.hpp"
#include "../../bware/inc/bware.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include <cstdint>
#include "../frontend/menuscreens/Common/feWidget.hpp"
char* GetLocalizedString(unsigned int);
class CWebOfferUG2 : public CWebOffer
{
public:
    struct SFEngNewsScreenData { MenuScreen* pParentScreen; const char* pNewsText; WebOfferNewsT WebOfferNews; };
    SFEngNewsScreenData m_NewsData; WebOfferAlertT m_AlertData;
    CWebOfferUG2();
    void SetOwner(MenuScreen*); void SetPendingAction(EProcessAction); void DismissDialog();
    const char* DecodeString(const char*,bool*);
protected:
    void StartAlert(const WebOfferAlertT&) ;
    void StartHTTP(const WebOfferBusyT&) ;
    void StartNews(const char*,const WebOfferNewsT&) ;
    EProcessAction ProcessAlert() ; EProcessAction ProcessHTTP() ; EProcessAction ProcessNews() ;
    void EndAlert() ; void EndHTTP() ; void EndNews() ; void Finished(int) ;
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
    CUIWebOfferStart(ScreenConstructorData*); ~CUIWebOfferStart() ;
    void Shutdown(); static void SetNextPackages(const char*,const char*);
    static void MakeURLScript2(const char*,int,int,int,int,int,int);
    static void MakeURLScript(const char*,int,int,int,int);
    static unsigned int MakeDialogButtonHash(int);
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    CWebOfferUG2 m_WebOffer;
    MenuScreen* m_pCurrentWebOfferScreen;
    static char m_NextPackageSuccess[],m_NextPackageFail[],m_WebOfferScript[];
};

class CUIWebOfferScreen : public MenuScreen
{
public:
    struct SButtonInit { char* pButtonText; };
    CUIWebOfferScreen(ScreenConstructorData*);
    void InitialiseButtons(int,SButtonInit*,int);
    CWebOffer::EProcessAction TestButtonMessage(unsigned int,FEObject*);
protected:
    struct SButtons { unsigned int NameHash,HighlightNameHash; CWebOffer::EProcessAction Action; };
    SButtons m_Buttons[2]; unsigned char m_NumButtons;
};
class CUIWebOfferNews : public CUIWebOfferScreen
{
public:
    CUIWebOfferNews(ScreenConstructorData*); ~CUIWebOfferNews() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    MenuScreen* m_pOwner; FEScrollBar m_ScrollBar; CTextScroller m_TextScroller;
    int m_iLastTopLine;
};
class CUIWebOfferForeignReg : public CUIWebOfferScreen
{
public:
    CUIWebOfferForeignReg(ScreenConstructorData*); ~CUIWebOfferForeignReg() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    FEScrollBar m_ScrollBar;
    CTextScroller m_TextScroller;
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(CUIWebOfferScreen)==72,"Web offer screen fields");
static_assert(sizeof(CUIWebOfferNews)==256,"Web offer news allocation fields");
static_assert(sizeof(CUIWebOfferForeignReg)==248,"Web offer registration allocation fields");
#endif

inline CWebOfferUG2::CWebOfferUG2() : CWebOffer(),m_PendingAction(eProcessAction_Nothing),m_pCurrentFEngPackage(0),m_pOwner(0)
{

}

inline void CWebOfferUG2::SetOwner(MenuScreen* owner)
{
    m_pOwner=owner;
}

inline void CWebOfferUG2::SetPendingAction(CWebOffer::EProcessAction action)
{
    m_PendingAction=action;
}

inline const char* CWebOfferUG2::DecodeString(const char* text, bool* localized)
{
    if (text && text[0]=='0' && text[1]=='x') {
        unsigned int hash=static_cast<unsigned int>(bStrToLong(text));
        if (localized) *localized=true;
        return GetLocalizedString(hash);
    }
    if (localized) *localized=false;
    return text;
}

#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../misc/BuildRegion.hpp"
const char* OLGetProductName(); const char* OLGetPlatform();
class ISOCodes { public: static const char* GetLanguageISOCode(); static const char* GetCountryISOCode(); };

inline CUIWebOfferStart::CUIWebOfferStart(ScreenConstructorData* sd) : MenuScreen(sd),m_WebOffer(),m_pCurrentWebOfferScreen(0)
{
    m_WebOffer.SetOwner(this); m_WebOffer.Initialise(0x40000u);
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

inline void CUIWebOfferStart::NotificationMessage(unsigned int msg, FEObject*, unsigned int param1, unsigned int)
{
    switch(msg) {
    case 0xB19BA115u:
        if (!param1) cFEng::Get()->QueuePackageSwitch(m_NextPackageSuccess,0,0,false);
        else cFEng::Get()->QueuePackageSwitch(m_NextPackageFail,0,0,false);
        return;
    case 0xB19B00B5u:m_pCurrentWebOfferScreen=reinterpret_cast<MenuScreen*>(static_cast<std::uintptr_t>(param1));return;
    case 0xC98356BAu:m_WebOffer.Tick();return;
    case 0xD09F00D5u:if (m_pCurrentWebOfferScreen) m_pCurrentWebOfferScreen->NotificationMessage(0xB19BA115u,0,0,0);return;
    case 0xD15554ECu:case 0xD25504ECu:return;
    case 0xDEAD900Du:m_WebOffer.SetPendingAction(static_cast<CWebOffer::EProcessAction>(param1));return;
    case 0xD15C04ECu:Shutdown();return;
    default:if ((msg&0x0EB0FFE0u)==0x0EB0FFE0u) m_WebOffer.SetPendingAction(static_cast<CWebOffer::EProcessAction>(msg&0xF14F001Fu));return;
    }
}

inline unsigned int CUIWebOfferStart::MakeDialogButtonHash(int button)
{
    return static_cast<unsigned int>(button)|0x0EB0FFE0u;
}

inline void CUIWebOfferStart::SetNextPackages(const char* success,const char* failure)
{
    bStrNCpy(m_NextPackageSuccess,success,31);
    bStrNCpy(m_NextPackageFail,failure,31);
}
