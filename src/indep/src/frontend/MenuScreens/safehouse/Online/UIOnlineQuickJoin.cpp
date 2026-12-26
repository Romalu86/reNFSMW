#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "uiOnlineQuickJoin.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/LobbyCore.hpp"
#include "../../../../online/LobbyGameSessions.hpp"
#include "../../../../online/LobbyUsers.hpp"
#include "../../../../world/OnlineManager.hpp"
#include "../../../FEManager.hpp"
#include <new>

unsigned char FEngGetLastButton(const char* pkg_name);
char* GetLocalizedString(unsigned int string_label);
int FEngMapJoyportToJoyParam(int joyport);

enum eDialogTitle { dialog_none=0, dialog_alert=1, dialog_info=2, dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0, first_dialog_button2=1, first_dialog_button3=2 };
class DialogInterface
{
public:
    static void DismissDialog(int handle);
    static int ShowThreeButtons(const char* from_pkg, const char* dlg_pkg, eDialogTitle title, unsigned int button1_text_hash, unsigned int button2_text_hash,
        unsigned int button3_text_hash, unsigned int button1_pressed_message, unsigned int button2_pressed_message, unsigned int button3_pressed_message, unsigned int cancel_message, eDialogFirstButtons first_button,
        unsigned int blurb_fmt, ...);
    static int ShowOneButton(const char* from_pkg, const char* dlg_pkg, eDialogTitle title, unsigned int button_text_hash,
                             unsigned int button_pressed_message, unsigned int cancel_message, const char* fmt, ...);
    static int ShowTwoButtons(const char* from_pkg, const char* dlg_pkg, eDialogTitle title, unsigned int button1_text_hash, unsigned int button2_text_hash,
                              unsigned int button1_pressed_message, unsigned int button2_pressed_message, unsigned int cancel_message, eDialogFirstButtons first_button,
                              const char* fmt, ...);
};

template<class T, void (T::*method)(LobbyApiMsgT*)>
struct lobby_callback_functor
{
    static void invoke(LobbyApiMsgT* msg, void* context)
    {
        (static_cast<T*>(context)->*method)(msg);
    }
};

class CSprintMenu : public IconOption
{
public:
    CSprintMenu(unsigned int texture, unsigned int name, unsigned int description);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
};
class CDragMenu : public IconOption
{
public:
    CDragMenu(unsigned int texture, unsigned int name, unsigned int description);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
};
class CCircuitMenu : public IconOption
{
public:
    CCircuitMenu(unsigned int texture, unsigned int name, unsigned int description);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
};

CSprintMenu::CSprintMenu(unsigned int texture,unsigned int name,unsigned int description)
    : IconOption(texture,name,description) { SetReactImmediately(true); }
CDragMenu::CDragMenu(unsigned int texture,unsigned int name,unsigned int description)
    : IconOption(texture,name,description) { SetReactImmediately(true); }
CCircuitMenu::CCircuitMenu(unsigned int texture,unsigned int name,unsigned int description)
    : IconOption(texture,name,description) { SetReactImmediately(true); }

template<class T> static T* CreateRaceModeOption(unsigned int texture,unsigned int name)
{

    void* memory=::operator new[](sizeof(T));
    try { return memory ? ::new(memory) T(texture,name,0) : 0; }
    catch (...) { ::operator delete[](memory); throw; }
}

void CSprintMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                        unsigned int param1 , unsigned int param2 )
{
    if (data == FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(0);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

void CDragMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                     unsigned int param1 , unsigned int param2 )
{
    if (data == FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(2);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

void CCircuitMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                        unsigned int param1 , unsigned int param2 )
{
    if (data == FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(1);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

UIOnlineQuickJoin::UIOnlineQuickJoin(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    m_boLaunchMatchList = false;
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE_GROUP, FE_KEY_TITLE_QR);
    Setup();
}

void UIOnlineQuickJoin::Setup()
{
    if (TheOnlineManager.GetState() != OLS_LOBBY_IN_LOBBY)
    {
        LobbyCore::Instance().Resume(true);
        TheOnlineManager.StartLobby();
    }
    AddOption(::new ("CCircuitMenu",0) CCircuitMenu(FE_ICON_CIRCUIT,FE_TEXT_CIRCUIT,0));
    AddOption(::new ("CSprintMenu",0) CSprintMenu(FE_ICON_SPRINT,FE_TEXT_SPRINT,0));
    AddOption(::new ("CDragMenu",0) CDragMenu(FE_ICON_DRAG,FE_TEXT_DRAG,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    RefreshHeader();
}

MenuScreen* CreateOnlineQuickJoin(ScreenConstructorData* data)
{

    return ::new ("UIOnlineQuickJoin",0) UIOnlineQuickJoin(data);
}

void UIOnlineQuickJoin::NotificationMessage(unsigned int msg, FEObject* obj,
                                            unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg, obj, param1, param2);
    switch (msg)
    {
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if (m_boLaunchMatchList)
            return;
        if (!FEDatabase->IsLANMode())
        {
            bEnableEAMessenger = false;
            const char* currentPackageName = GetPackageName();
            const char* text = GetLocalizedString(FE_TEXT_UNREAD_MESSAGES_WARNING);
            DialogInterface::ShowTwoButtons(currentPackageName, "", dialog_alert,
                text_hash_ok, text_hash_cancel, FE_ONLINE_CONFIRM_QUICK_JOIN, dialog_message_no,
                dialog_message_no, first_dialog_button1, text);
            return;
        }
        m_boLaunchMatchList = true;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 2;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        return;
    case dialog_message_no:
        bEnableEAMessenger = true;
        m_boLaunchMatchList = false;
        return;
    case FE_KEY_PAD_BACK:
        m_boLaunchMatchList = false;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        return;
    case FE_ONLINE_CONFIRM_QUICK_JOIN:
        m_boLaunchMatchList = true;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 2;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        return;
    case FE_KEY_EXIT_COMPLETE:
        if (m_boLaunchMatchList)
        {
            m_boLaunchMatchList = false;
            cFEng::Get()->QueuePackageSwitch("OL_Find_Session.fng", 0, 0, false);
        }
        else
            cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        return;
    default:
        return;
    }
}

unsigned int UIOnlineGameSessionSearch::pick_random_event(GRace::Type& gamemode)
{
    GRaceDatabase& database = GRaceDatabase::Get();
    unsigned int racecount = database.GetRaceCount();
    GRaceParameters** matches = ::new GRaceParameters*[racecount];
    int matchcount = 0;
    unsigned int i;
    for (i = 0; i < racecount; ++i)
    {
        GRaceParameters* raceParameters = database.GetRaceParameters(i);
        if (raceParameters->GetIsAvailable(static_cast<GRace::Context>(1)) &&
            UnlockSystem::IsEventAvailable(raceParameters->GetEventHash()) &&
            UnlockSystem::IsTrackUnlocked(static_cast<eUnlockFilters>(7), raceParameters->GetEventHash(), 0))
        {
            if (gamemode == static_cast<GRace::Type>(11))
            {
                if (raceParameters->GetRaceType() == static_cast<GRace::Type>(1) ||
                    raceParameters->GetRaceType() == static_cast<GRace::Type>(0) ||
                    raceParameters->GetRaceType() == static_cast<GRace::Type>(2))
                    matches[matchcount++] = raceParameters;
            }
            else if (gamemode == raceParameters->GetRaceType())
                matches[matchcount++] = raceParameters;
        }
    }
    i = bRandom(matchcount);
    unsigned int eventhash = matches[i]->GetEventHash();
    gamemode = matches[i]->GetRaceType();
    ::delete[] matches;
    return eventhash;
}

void UIOnlineGameSessionSearch::createsession()
{
    sessionstarted = true;
    cOnlineSettings* onlineSettings = FEDatabase->GetOnlineSettings();
    GRace::Type gamemode;
    if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
    {
        gamemode = FEDatabase->GetOnlineSettings()->RaceMode;
        if (!FEDatabase->IsLANMode())
            onlineSettings->RankedGame = true;
        onlineSettings->CollisionDetection = true;
        onlineSettings->PerformanceMatching = true;
    }
    else
    {
        gamemode = OnlineSessionFilter.gameMode;
        if (OnlineSessionFilter.rankedGames == YES)
            onlineSettings->RankedGame = true;
        else
            onlineSettings->RankedGame = OnlineSessionFilter.rankedGames != NO;
        if (OnlineSessionFilter.collisionDetection == YES)
            onlineSettings->CollisionDetection = true;
        else
            onlineSettings->CollisionDetection = OnlineSessionFilter.collisionDetection != NO;
        if (OnlineSessionFilter.performanceMatching == YES)
            onlineSettings->PerformanceMatching = true;
        else
            onlineSettings->PerformanceMatching = OnlineSessionFilter.performanceMatching != NO;
    }
    onlineSettings->GetRaceSettings()->TrackDirection = 0;
    onlineSettings->GetRaceSettings()->NumLaps = gamemode == static_cast<GRace::Type>(1) ? 3 : 1;
    onlineSettings->GetRaceSettings()->EventHash = pick_random_event(gamemode);
    onlineSettings->RaceMode = gamemode;
    onlineSettings->UseNOS = true;
    onlineSettings->AnyCarClassAllowed = true;
    onlineSettings->MinOnlinePlayers = 2;
    onlineSettings->Passworded = false;
    onlineSettings->IsPrivateRoom = false;
    onlineSettings->GameDetails = eHOSTING;
    onlineSettings->DisconnectPerc = onlineSettings->CurrPlayerDisconnectPerc > OLS_DISCONNECT_PERC_50
        ? OLS_DISCONNECT_PERC_ANY : OLS_DISCONNECT_PERC_50;
    FEManager::mInstance->AllowControllerError(true);
    int joyParam = FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    cFEng::Get()->QueuePackageSwitch("OL_GameRoom.fng", 0, joyParam, true);
    dialogactive = true;
}

UIOnlineGameSessionSearch::UIOnlineGameSessionSearch(ScreenConstructorData* sd,
                                                    const eOnlineConnectingType& eSearchSection)
    : MenuScreen(sd), dialogactive(false), sessionstarted(false), searchactive(false),
      searcherror(false), searchtimeout(), m_bWaitingToExit(false),
      m_bWaitingForJoinResult(false), m_bJoinSessionOK(false), m_numSessions(0),
      m_dialogHandle(0), m_eSearchSection(eSearchSection), m_nDiscPercCBRetCode(0)
{
    bEnableEAMessenger = false;
    FEDatabase->GetOnlineSettings()->QuickJoinRace = m_eSearchSection == static_cast<eOnlineConnectingType>(2);
    const char* currentPackageName = GetPackageName();
    const char* text = GetLocalizedString(FE_KEY_OL_SEARCHING_FOR_GAMES);
    FEPrintf(currentPackageName, FE_ONLINE_QUICK_JOIN_STATUS, text);
    startsearch();
}

MenuScreen* CreateOnlineGameSessionSearch(ScreenConstructorData* sd,
                                         const eOnlineConnectingType& eSearchSection)
{
    return ::new ("UIOnlineGameSessionSearch", 0) UIOnlineGameSessionSearch(sd, eSearchSection);
}

eOnlineDisconnectPerc GetDiconnectPercentageThreshold(const int& nDisconnectPercentage)
{
    if (nDisconnectPercentage >= 0 && nDisconnectPercentage < 5)
        return OLS_DISCONNECT_PERC_5;
    if (nDisconnectPercentage >= 5 && nDisconnectPercentage < 10)
        return OLS_DISCONNECT_PERC_10;
    if (nDisconnectPercentage >= 10 && nDisconnectPercentage < 15)
        return OLS_DISCONNECT_PERC_15;
    if (nDisconnectPercentage >= 15 && nDisconnectPercentage < 20)
        return OLS_DISCONNECT_PERC_20;
    if (nDisconnectPercentage >= 20 && nDisconnectPercentage < 25)
        return OLS_DISCONNECT_PERC_25;
    if (nDisconnectPercentage >= 25 && nDisconnectPercentage < 50)
        return OLS_DISCONNECT_PERC_50;
    return OLS_DISCONNECT_PERC_ANY;
}

UIOnlineGameSessionSearch::~UIOnlineGameSessionSearch()
{
    if (FEDatabase->GetOnlineSettings()->GetState() >= cOnlineSettings::OLS_LOBBY_LOGGED_IN)
    {
        LobbyGameSessions::Instance().SetSessionUpdateCB(0, 0);
        LobbyCore::Instance().AbortCommand(FindSessionsCB, true);
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_LOGGED_IN);
    }
}

int UIOnlineGameSessionSearch::GetDisconnectPercentage(int* pDisconnectPercentage)
{
    PlayerDataT MyStats;
    int rc = LobbyUsers::Instance().GetMyUserStats(MyStats, GetExtendedStatsCB, this);
    if (rc != 0)
    {
        if (rc < 0)
        {
            const char* currentPackageName = GetPackageName();
            m_dialogHandle = DialogInterface::ShowOneButton(currentPackageName, "", dialog_alert,
                text_hash_ok, 1, 1, GetLocalizedString(FE_TEXT_DISCONNECT_RATE_ERROR));
        }
        return rc;
    }
    if (MyStats.GetTotalGamesPlayed(3) < 20u)
        *pDisconnectPercentage = 0;
    else
        *pDisconnectPercentage = static_cast<int>(MyStats.GetTotalDisconnectPercentage());
    return 0;
}

void UIOnlineGameSessionSearch::GetExtendedStatsCB(LobbyApiMsgT* msg, void* context)
{
    static_cast<UIOnlineGameSessionSearch*>(context)->m_nDiscPercCBRetCode = msg->code;
    cFEng::Get()->SendGameNotification(FE_RANKING_REFRESH,
        static_cast<UIOnlineGameSessionSearch*>(context)->GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
}

void UIOnlineGameSessionSearch::FindSessionsCB(LobbyApiMsgT* msg, void* context)
{
    UIOnlineGameSessionSearch* pclSessionSearch = static_cast<UIOnlineGameSessionSearch*>(context);
    if (msg->code != 0)
        pclSessionSearch->searcherror = true;
    else
    {
        pclSessionSearch->searchactive = true;
        pclSessionSearch->searcherror = false;
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
    }
}

void UIOnlineGameSessionSearch::checksessions()
{
    if (sessionstarted || dialogactive || !searchactive || searcherror)
        return;
    m_numSessions = LobbyGameSessions::Instance().GetNumSessions();
    if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
    {
        int bestsession = -1;
        int sessioncount = 0;
        for (int i = 0; i < m_numSessions; ++i)
        {
            const LobbyApiUserSetT* session = LobbyGameSessions::Instance().GetSessionByIndex(i);
            if (session->iCount < session->iSize)
            {
                ++sessioncount;
                if (bestsession < 0 || bRandom(sessioncount) == 0)
                    bestsession = i;
            }
        }
        if (bestsession >= 0)
            joinsession(LobbyGameSessions::Instance().GetSessionByIndex(bestsession));
    }
}

void UIOnlineGameSessionSearch::UpdateCallback(LobbyGameSessionsN::SessionStatusCode code,
                                              const LobbyApiUserSetT* session )
{
    if (code == static_cast<LobbyGameSessionsN::SessionStatusCode>(2))
        checksessions();
}

void UIOnlineGameSessionSearch::JoinSessionCallback(LobbyApiMsgT* msg)
{
    m_bWaitingForJoinResult = false;
    if (msg->code == 0)
    {
        if (m_bWaitingToExit)
            LobbyGameSessions::Instance().LeaveSession(0, 0);
        else
        {
            m_bJoinSessionOK = true;
            FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_LOGGED_IN);
        }
    }
    else if (!m_bWaitingToExit)
    {
        sessionstarted = false;
        searcherror = true;
    }
}

void UIOnlineGameSessionSearch::joinsession(const LobbyApiUserSetT* session)
{
    typedef lobby_callback_functor<UIOnlineGameSessionSearch,
        &UIOnlineGameSessionSearch::JoinSessionCallback> call_back;
    FEDatabase->GetOnlineSettings()->GameDetails = eJOINING;
    if (LobbyGameSessions::Instance().JoinSession(session->strName, "", call_back::invoke, this) < 0)
        dialogactive = true;
    else
    {
        sessionstarted = true;
        m_bWaitingForJoinResult = true;
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
    }
}

void FindMatchUpdateCB(LobbyGameSessionsN::SessionStatusCode code,
                       const LobbyApiUserSetT* session,void* context)
{
    static_cast<UIOnlineGameSessionSearch*>(context)->UpdateCallback(code,session);
}

#include "../../../../online/OnlineMenuRuntime.hpp"

void UIOnlineGameSessionSearch::startsearch()
{
    searchtimeout = RealTimer + Timer(20000);
    int percentage = 0;
    if (!FEDatabase->IsLANMode() && GetDisconnectPercentage(&percentage) != 0)
        return;

    LobbyGameSessions::Instance().SetSessionUpdateCB(0, 0);
    LobbyGameSessions::Instance().SetSessionUpdateCB(FindMatchUpdateCB, this);
    if (!FEDatabase->IsLANMode())
        FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc = GetDiconnectPercentageThreshold(percentage);
    else
        FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc = OLS_DISCONNECT_PERC_ANY;

    int result;
    if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
    {
        FilterGameSessionParamsT filter(100, FEDatabase->GetOnlineSettings()->RaceMode, FEDatabase->GetOnlineSettings()->RankedGame ? YES : NO,
            YES, YES, FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc, NO);
        result = LobbyGameSessions::Instance().FindSessions(filter, FindSessionsCB, this);
    }
    else
    {
        OnlineSessionFilter.disconnectPerc = FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc;
        result = LobbyGameSessions::Instance().FindSessions(OnlineSessionFilter, FindSessionsCB, this);
    }

    if (result < 0)
        searcherror = true;
    else
    {
        searchactive = true;
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_REQUEST_PENDING);
    }
}

#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/NetworkCore.hpp"
#include "../../../../online/ConnectionCore.hpp"
extern unsigned int pcOnlineErrorDialogHandle;

static void LeaveSearchSessionCB(LobbyApiMsgT* msg, void* context)
{
    if (!msg->code || msg->code == FE_ONLINE_SESSION_NOT_FOUND || msg->code == NET_TAG_JOIN)
        ConnectionCore::Instance().LeaveSession();
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

void UIOnlineGameSessionSearch::ShowJoiningSession()
{
    const char* package=GetPackageName();
    FEPrintf(package, FE_ONLINE_QUICK_JOIN_STATUS, GetLocalizedString(FE_TEXT_JOINING_SESSION));
    FEngApplyScript(GetPackageName(), FE_KEY_BUTTON1, FE_KEY_GREY, true);
    FEngApplyScript(GetPackageName(), FE_KEY_PRIMARY_BUTTON_LABEL, FE_KEY_GREY, true);
    FEngSetInvisible(GetPackageName(), FE_KEY_DIALOG_DECORATION);
    FEngDisableButton(GetPackageName(), FE_KEY_BUTTON1);
}

void UIOnlineGameSessionSearch::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (msg == FE_KEY_INIT_COMPLETE)
    {
        FEngSetCurrentButton(GetPackageName(), FE_KEY_BUTTON1);
        return;
    }
    if (msg == FE_KEY_EXIT_COMPLETE)
    {
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        dialogactive = true;
        return;
    }
    if (msg == FE_ONLINE_QUICK_JOIN_RESPONSE || msg == FE_KEY_BUTTON_PRESSED || msg == FE_KEY_PAD_BACK)
    {
        if (m_bWaitingForJoinResult || sessionstarted || dialogactive || LobbyGameSessions::Instance().GetMySession())
            return;
    }
    else if (msg == FE_KEY_INPUT_NOTIFICATION)
    {
        if (dialogactive || pcOnlineErrorDialogHandle || NetworkCore::Instance().GetConnectionStatusPC())
            return;
        if (m_bWaitingToExit)
        {
            if (m_bWaitingForJoinResult)
                return;
        }
        else
        {
            if (!searcherror)
            {
                if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
                {
                    if (sessionstarted && m_numSessions > 0 && !m_bJoinSessionOK)
                        ShowJoiningSession();
                    if (m_bJoinSessionOK && m_numSessions > 0)
                    {
                        FEManager::mInstance->AllowControllerError(true);
                        cFEng::Get()->QueuePackageSwitch("OL_GameRoom.fng", 0, 0, false);
                        dialogactive = true;
                        return;
                    }
                }
                else if (m_numSessions > 0)
                {
                    cFEng::Get()->QueuePackageSwitch("OL_LobbyRoom.fng", 0, 0, false);
                    dialogactive = true;
                    return;
                }
            }
            if (searchtimeout < RealTimer && (searchactive || searcherror) && !m_dialogHandle)
            {
                if (m_bJoinSessionOK)
                {
                    LobbyGameSessions::Instance().LeaveSession(LeaveSearchSessionCB, this);
                    m_bJoinSessionOK = false;
                }
                m_dialogHandle = DialogInterface::ShowThreeButtons(GetPackageName(), "3buttons_stacked", dialog_confirmation,
                    FE_TEXT_UI_ONLINE_QUICK_JOIN_CREATE_GAME, FE_TEXT_SEARCH_AGAIN, text_hash_cancel, 2, 3, 1, 1, first_dialog_button1, FE_TEXT_MATCH_SEARCH_EMPTY);
            }
            return;
        }
    }
    else if (msg == 1)
    {
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        searchactive = false;
        searcherror = false;
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        return;
    }
    else if (msg == 2)
    {
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        searchactive = false;
        searcherror = false;
        createsession();
        return;
    }
    else if (msg == 3)
    {
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        searchactive = false;
        searcherror = false;
        if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
        {
            FEngSetCurrentButton(GetPackageName(), FE_KEY_BUTTON1);
            LobbyCore::Instance().AbortCommand(FindSessionsCB, true);
            startsearch();
        }
        else
            cFEng::Get()->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng", 0, 0, false);
        return;
    }
    else if (msg == FE_RANKING_REFRESH)
    {
        if (m_dialogHandle)
        {
            DialogInterface::DismissDialog(m_dialogHandle);
            m_dialogHandle = 0;
        }
        if (m_nDiscPercCBRetCode)
            m_dialogHandle = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                text_hash_ok, 1, 1, GetLocalizedString(FE_TEXT_DISCONNECT_RATE_ERROR));
        else
            startsearch();
        return;
    }
    else
        return;
    cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
    dialogactive = true;
}
