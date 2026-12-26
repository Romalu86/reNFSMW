#include "../Identifiers/Network.hpp"
#include "WebOffer.hpp"
#include "../../bware/inc/bware.hpp"
extern "C" {
    WebOfferT* WebOfferCreate(unsigned int scriptSize);
    int WebOfferDestroy(WebOfferT* offer);
    void WebOfferSetup(WebOfferT* offer,const WebOfferSetupT* setup);
    void WebOfferExecute(WebOfferT* webOfferT,const char* script);
    WebOfferCommandT* WebOfferCommand(WebOfferT* offer);
    void WebOfferGetAlert(WebOfferT* offer,WebOfferAlertT* data);
    void WebOfferGetPromo(WebOfferT* offer,WebOfferPromoT* data);
    void WebOfferGetCredit(WebOfferT* offer,WebOfferCreditT* data);
    void WebOfferGetBusy(WebOfferT* offer,WebOfferBusyT* data);
    const char* WebOfferGetNews(WebOfferT* offer,WebOfferNewsT* data);
    void WebOfferHttp(WebOfferT* offer);
    void WebOfferAction(WebOfferT* offer,int action);
    void WebOfferSetPromo(WebOfferT* offer,const WebOfferPromoT* data);
    void WebOfferSetCredit(WebOfferT* offer,const WebOfferCreditT* data);
    int WebOfferHttpComplete(WebOfferT* offer);
    int WebOfferResultData(WebOfferT* offer,char* result,int capacity);
}

CWebOffer::CWebOffer()
{
    m_pWebOfferAPI=0;
    m_pCurrentCommand=0;
    m_bProcessingCommand=false;
}

CWebOffer::~CWebOffer()
{
    Shutdown();
}

bool CWebOffer::Initialise(unsigned int MaxScriptSize)
{
    m_pWebOfferAPI=WebOfferCreate(MaxScriptSize);
    return m_pWebOfferAPI!=0;
}

void CWebOffer::Shutdown()
{
    if(m_pWebOfferAPI) {
        WebOfferDestroy(m_pWebOfferAPI);
        m_pWebOfferAPI=0;
    }
}

bool CWebOffer::Start(SOfferData& OfferData)
{
    bool started=false;
    if(m_pWebOfferAPI) {
        bStrNCpy(m_WebOfferSetup.strPersona,OfferData.pPersonaName,19);
        bStrNCpy(m_WebOfferSetup.strProduct,OfferData.pProductName,31);
        bStrNCpy(m_WebOfferSetup.strPlatform,OfferData.pPlatformName,31);
        bStrNCpy(m_WebOfferSetup.strLanguage,OfferData.pLanguage,3);
        bStrNCpy(m_WebOfferSetup.strCountry,OfferData.pCountry,3);
        bStrNCpy(m_WebOfferSetup.strSlusCode,OfferData.pSLUSCode,31);
        bStrNCpy(m_WebOfferSetup.strLKey,OfferData.pLobbyKey,39);
        m_WebOfferSetup.strFavTeam[0]=0;
        WebOfferSetup(m_pWebOfferAPI,&m_WebOfferSetup);
        WebOfferExecute(m_pWebOfferAPI,OfferData.pOfferURL);
        m_bProcessingCommand=false;
        started=true;
    }
    return started;
}

void CWebOffer::Tick()
{
    if(m_pWebOfferAPI) {
        if(m_bProcessingCommand)ProcessCommand();
        else StartNextCommand();
    }
}

void CWebOffer::StartNextCommand()
{
    m_pCurrentCommand=WebOfferCommand(m_pWebOfferAPI);
    if(m_pCurrentCommand) {
    switch(m_pCurrentCommand->iCommand) {
        case NET_TAG_ALERT: _StartAlert(); break;
        case NET_TAG_CARD: _StartCredit(); break;
        case NET_TAG_HTTP: _StartHTTP(); break;
        case NET_TAG_NEWS: _StartNews(); break;
        case NET_TAG_PROMOTE: _StartPromo(); break;
        default: break;
    }
    } else _Finished();
}

void CWebOffer::ProcessCommand()
{
    switch(m_pCurrentCommand->iCommand) {
        case NET_TAG_ALERT: _ProcessAlert(); break;
        case NET_TAG_CARD: _ProcessCredit(); break;
        case NET_TAG_HTTP: _ProcessHTTP(); break;
        case NET_TAG_NEWS: _ProcessNews(); break;
        case NET_TAG_PROMOTE: _ProcessPromo(); break;
        default: break;
    }
}

void CWebOffer::_StartAlert()
{
    WebOfferAlertT AlertData;
    WebOfferGetAlert(m_pWebOfferAPI,&AlertData);
    StartAlert(AlertData);
    m_bProcessingCommand=true;
}

void CWebOffer::_StartPromo()
{
    WebOfferPromoT PromoData;
    WebOfferGetPromo(m_pWebOfferAPI,&PromoData);
    StartPromo(PromoData);
    m_bProcessingCommand=true;
}

void CWebOffer::_StartCredit()
{
    WebOfferCreditT CreditData;
    WebOfferGetCredit(m_pWebOfferAPI,&CreditData);
    StartCredit(CreditData);
    m_bProcessingCommand=true;
}

void CWebOffer::_StartHTTP()
{
    WebOfferBusyT BusyData;
    WebOfferGetBusy(m_pWebOfferAPI,&BusyData);
    StartHTTP(BusyData);
    WebOfferHttp(m_pWebOfferAPI);
    m_bProcessingCommand=true;
}

void CWebOffer::_StartNews()
{
    WebOfferNewsT NewsData;
    const char* news=WebOfferGetNews(m_pWebOfferAPI,&NewsData);
    StartNews(news,NewsData);
    m_bProcessingCommand=true;
}

void CWebOffer::_ProcessAlert()
{
    const int Action=ProcessAlert();
    if(Action<eProcessAction_Nothing) {
        WebOfferAction(m_pWebOfferAPI,Action);
        m_bProcessingCommand=false;
        EndAlert();
    }
}

void CWebOffer::_ProcessNews()
{
    const int Action=ProcessNews();
    if(Action<eProcessAction_Nothing) {
        WebOfferAction(m_pWebOfferAPI,Action);
        m_bProcessingCommand=false;
        EndNews();
    }
}

void CWebOffer::_ProcessPromo()
{
    const int Action=ProcessPromo();
    if(Action<eProcessAction_Nothing) {
        WebOfferPromoT PromoData;
        WebOfferGetPromo(m_pWebOfferAPI,&PromoData);
        char buttonType=0;
        if(Action==eProcessAction_Button1) buttonType=PromoData.Button[0].strType[0];
        else if(Action==eProcessAction_Button2) buttonType=PromoData.Button[1].strType[0];
        else if(Action==eProcessAction_Button3) buttonType=PromoData.Button[2].strType[0];
        else if(Action==eProcessAction_Button4) buttonType=PromoData.Button[3].strType[0];
        if(buttonType=='^' && FillInPromoSubmitData(PromoData.strPromo,200))WebOfferSetPromo(m_pWebOfferAPI,&PromoData);
        WebOfferAction(m_pWebOfferAPI,Action);
        m_bProcessingCommand=false;
        EndPromo();
    }
}

void CWebOffer::_ProcessCredit()
{
    const int Action=ProcessCredit();
    if(Action<eProcessAction_Nothing) {
        WebOfferCreditT CreditData;
        WebOfferGetCredit(m_pWebOfferAPI,&CreditData);
        char buttonType=0;
        if(Action==eProcessAction_Button1) buttonType=CreditData.Button[0].strType[0];
        else if(Action==eProcessAction_Button2) buttonType=CreditData.Button[1].strType[0];
        else if(Action==eProcessAction_Button3) buttonType=CreditData.Button[2].strType[0];
        else if(Action==eProcessAction_Button4) buttonType=CreditData.Button[3].strType[0];
        if(buttonType=='^' && FillInCreditCardSubmitData(CreditData))WebOfferSetCredit(m_pWebOfferAPI,&CreditData);
        WebOfferAction(m_pWebOfferAPI,Action);
        m_bProcessingCommand=false;
        EndCredit();
    }
}

void CWebOffer::_ProcessHTTP()
{
    const int Action=ProcessHTTP();
    const bool bComplete=WebOfferHttpComplete(m_pWebOfferAPI)!=0;
    const bool bAction=Action<eProcessAction_Nothing;
    if(bAction)WebOfferAction(m_pWebOfferAPI,Action);
    if(bComplete || bAction) {
        m_bProcessingCommand=false;
        EndHTTP();
    }
}

void CWebOffer::_Finished()
{
    const int result=WebOfferResultData(m_pWebOfferAPI,0,0);
    Finished(result);
}
