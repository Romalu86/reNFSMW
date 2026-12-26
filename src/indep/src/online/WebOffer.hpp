#pragma once
struct WebOfferT;
struct WebOfferSetupT {
    char strPersona[20],strFavTeam[32],strProduct[32],strPlatform[32];
    char strLanguage[4],strCountry[4],strSlusCode[32],strLKey[40],strSkuCode[32];
};
struct WebOfferCommandT { int iCommand; char strParms[4096]; };
struct WebOfferColorT { unsigned char uRed,uGreen,uBlue,uAlpha; };
struct WebOfferButtonT { char strType[1],strText[40]; WebOfferColorT Color; };
struct WebOfferAlertT {
    char strTitle[64],strImage[32],strMessage[1024];
    WebOfferColorT MsgColor; WebOfferButtonT Button[4];
};
struct WebOfferPromoT {
    char strTitle[64],strMessage[1024]; WebOfferColorT MsgColor;
    WebOfferButtonT Button[4]; char strPromo[200],strPromoKPopTitle[64];
};
struct WebOfferCreditT {
    char strTitle[64],strMessage[1024]; WebOfferColorT MsgColor;
    WebOfferButtonT Button[4];
    char strFirstName[100],strLastName[100],strNameOnCard[200],strAddress[2][100];
    char strCity[100],strState[40],strPostCode[40];
    const char* pCountryList;
    char strCountry[50],strEmail[100];
    const char* pCardList;
    char strCardType[80],strCardNumber[40]; int iExpiryMonth,iExpiryYear;
};
struct WebOfferBusyT {
    char strTitle[64],strMessage[1024]; WebOfferColorT MsgColor; WebOfferButtonT Button[1];
};
struct WebOfferNewsT {
    char strTitle[64],strImage[32]; WebOfferButtonT Button[4];
    WebOfferColorT NewsColor; const char* pNews;
};
class CWebOffer {
public:
    enum EProcessAction { eProcessAction_Nothing=10,eProcessAction_AbortScript=0,
        eProcessAction_Button1=1,eProcessAction_Button2=2,eProcessAction_Button3=3,eProcessAction_Button4=4 };
    struct SOfferData {
        const char *pPersonaName,*pProductName,*pPlatformName,*pLanguage,*pCountry,*pSLUSCode,*pLobbyKey,*pOfferURL;
    };
    CWebOffer();
    virtual ~CWebOffer();
    bool Initialise(unsigned int MaxScriptSize);
    void Shutdown();
    bool Start(SOfferData& OfferData);
    void Tick();
protected:
    virtual void StartAlert(const WebOfferAlertT& AlertData);
    virtual void StartPromo(const WebOfferPromoT& PromoData);
    virtual void StartCredit(const WebOfferCreditT& CreditData);
    virtual void StartHTTP(const WebOfferBusyT& BusyData);
    virtual void StartNews(const char* pNewsText,const WebOfferNewsT& NewsData);
    virtual EProcessAction ProcessAlert();
    virtual EProcessAction ProcessPromo();
    virtual EProcessAction ProcessCredit();
    virtual EProcessAction ProcessHTTP();
    virtual EProcessAction ProcessNews();
    virtual void EndAlert();
    virtual void EndPromo();
    virtual void EndCredit();
    virtual void EndHTTP();
    virtual void EndNews();
    virtual bool FillInPromoSubmitData(char* pDestPromoData,int MaxLength);
    virtual bool FillInCreditCardSubmitData(WebOfferCreditT& CreditData);
    virtual void Finished(int ResultCode);
    WebOfferT* m_pWebOfferAPI;
    WebOfferCommandT* m_pCurrentCommand;
    WebOfferSetupT m_WebOfferSetup;
private:
    bool m_bProcessingCommand;
    void StartNextCommand();
    void ProcessCommand();
    void _StartAlert(); void _StartPromo(); void _StartCredit(); void _StartHTTP(); void _StartNews();
    void _ProcessAlert(); void _ProcessPromo(); void _ProcessCredit(); void _ProcessHTTP(); void _ProcessNews();
    void _Finished();
};

inline void CWebOffer::StartAlert(const WebOfferAlertT& AlertData) {  }

inline void CWebOffer::StartPromo(const WebOfferPromoT& PromoData) {  }

inline void CWebOffer::StartCredit(const WebOfferCreditT& CreditData) {  }

inline void CWebOffer::StartHTTP(const WebOfferBusyT& BusyData) {  }

inline void CWebOffer::StartNews(const char* pNewsText,const WebOfferNewsT& NewsData) {  }

inline CWebOffer::EProcessAction CWebOffer::ProcessAlert() { return eProcessAction_AbortScript; }

inline CWebOffer::EProcessAction CWebOffer::ProcessPromo() { return eProcessAction_AbortScript; }

inline CWebOffer::EProcessAction CWebOffer::ProcessCredit() { return eProcessAction_AbortScript; }

inline CWebOffer::EProcessAction CWebOffer::ProcessHTTP() { return eProcessAction_AbortScript; }

inline CWebOffer::EProcessAction CWebOffer::ProcessNews() { return eProcessAction_AbortScript; }

inline void CWebOffer::EndAlert() {  }

inline void CWebOffer::EndPromo() {  }

inline void CWebOffer::EndCredit() {  }

inline void CWebOffer::EndHTTP() {  }

inline void CWebOffer::EndNews() {  }

inline bool CWebOffer::FillInPromoSubmitData(char* pDestPromoData,int MaxLength) { return false; }

inline bool CWebOffer::FillInCreditCardSubmitData(WebOfferCreditT& CreditData) { return false; }

inline void CWebOffer::Finished(int ResultCode) {  }
