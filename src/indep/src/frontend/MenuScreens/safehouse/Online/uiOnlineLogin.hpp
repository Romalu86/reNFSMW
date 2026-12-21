#pragma once
#include "../../../../../bware/inc/bList.hpp"
enum eEALoginOutcomes { OUTCOME_UNSET=-1,WANTS_NEW_ACCOUNT=0,WANTS_EXISTING_ACCOUNT=1,USE_FOUND_ACCOUNT=2 };
// Original fields; PC char/bool packing gives size114. No lifecycle body inferred.
enum eEACreateUserOutcomes { CREATE_USER_ALL_IS_GOOD=0,CREATE_USER_PASSWORDS_DONT_MATCH=1,CREATE_USER_TOO_YOUNG=2,CREATE_USER_PARENTAL_CONSENT_REQUIRED=3,CREATE_USER_INVALID_BIRTHDAY=4 };
struct CreateAccountSettings {
    char AccountName[64],Password[32],ConfirmPassword[32],Email[64],ParentEmail[64];
    int CountryIndex,birthDay,birthMonth,birthYear;
    bool IsFemale,ShareInfo,InformEA;
    void Clear();
    eEACreateUserOutcomes Validate(); bool AllDataHasBeenGathered();
};
// Native layout: vptr0, outcome4, bools8..12, char[20]13/27,
// account settings3C, ScreenList150, CurrentScreen158, doors15C/160.
class OnlineLoginScreenManager {
public:
    eEALoginOutcomes EALoginOutcome;
    bool EATermsAnswered,EATermsAccepted,NeedToAcceptEATerms,TOSFromCreateAccount;
    bool NeedToChoosePersona,HasChosenPersona,m_boDoContextLogin,hasShownParentEmail;
    bool NeedToChooseNetworkConfig,NeedToDNASAuthenticate,NoNetworkConfig;
    char ValidExistingAccountName[20],ValidExistingPassword[20];
    static OnlineLoginScreenManager* Instance();
    static void CommitSuicide();
    OnlineLoginScreenManager(const char*,const char*,const char*);
    virtual ~OnlineLoginScreenManager();
    void Start(const char*,const char*);
    static void EnterFront(const char*);
    static void ExitToScreen(const char*);
    static CreateAccountSettings* GetCreateAccountSettings();
    const char* GetCurrentScreen();
    void ChangeToNextScreen(); void ChangeToPrevScreen(); void SetDefaultFlags();
private:
    struct ScreenNode : bTNode<ScreenNode> {
        const char* Package;
        const char* (OnlineLoginScreenManager::*ForwardFunction)();
        const char* (OnlineLoginScreenManager::*BackwardFunction)();
        ScreenNode(const char*,const char* (OnlineLoginScreenManager::*)(),const char* (OnlineLoginScreenManager::*)());
        ~ScreenNode();
    };
    CreateAccountSettings mCreateAccountSettings;
    bTList<ScreenNode> ScreenList;
    ScreenNode* CurrentScreen;
    const char* Frontdoor;
    const char* Backdoor;
    friend void ExitOnlineMode(const char*);
    static OnlineLoginScreenManager* pInstance;
    ScreenNode* FindScreen(const char*);
    void AddScreen(const char*,const char* (OnlineLoginScreenManager::*)(),const char* (OnlineLoginScreenManager::*)());
    bool IsFrontdoor(const char*); bool IsBackdoor(const char*);
    const char* CalcNextScreenFromNetSelect(); const char* CalcNextScreenFromOnlineLogin();
    const char* CalcNextScreenFromAuthDNAS(); const char* CalcNextScreenFromEALogin();
    const char* CalcNextScreenFromEATerms(); const char* CalcNextScreenFromSelectPersona();
    const char* CalcNextScreenFromCreateUserA(); const char* CalcNextScreenFromCreateUserB();
    const char* CalcNextScreenFromUseExisting();
    const char* PcNextScreenFromRegistration();
    const char* PcPrevScreenFromRegistration();
    const char* CalcPrevScreenFromNetSelect(); const char* CalcPrevScreenFromOnlineLogin();
    const char* CalcPrevScreenFromAuthDNAS(); const char* CalcPrevScreenFromEALogin();
    const char* CalcPrevScreenFromEATerms(); const char* CalcPrevScreenFromSelectPersona();
    const char* CalcPrevScreenFromCreateUserA(); const char* CalcPrevScreenFromCreateUserB();
    const char* CalcPrevScreenFromUseExisting();
};


inline const char* OnlineLoginScreenManager::GetCurrentScreen() { return CurrentScreen->Package; }


inline CreateAccountSettings* OnlineLoginScreenManager::GetCreateAccountSettings() { return &pInstance->mCreateAccountSettings; }


inline OnlineLoginScreenManager::ScreenNode::ScreenNode(const char* pkg,const char* (OnlineLoginScreenManager::*fwd)(),const char* (OnlineLoginScreenManager::*back)())
    : Package(pkg),ForwardFunction(fwd),BackwardFunction(back) {}


inline bool CreateAccountSettings::AllDataHasBeenGathered() { return AccountName[0]!=0 && Password[0]!=0 && ConfirmPassword[0]!=0 && Email[0]!=0; }
