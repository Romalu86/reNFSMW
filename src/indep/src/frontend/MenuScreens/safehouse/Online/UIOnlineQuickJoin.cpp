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

unsigned char FEngGetLastButton(const char*);
char* GetLocalizedString(unsigned int);
int FEngMapJoyportToJoyParam(int);

enum eDialogTitle { dialog_none=0, dialog_alert=1, dialog_info=2, dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0, first_dialog_button2=1, first_dialog_button3=2 };
class DialogInterface
{
public:
    static void DismissDialog(int);
    static int ShowThreeButtons(const char*, const char*, eDialogTitle, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, eDialogFirstButtons,
        unsigned int, ...);
    static int ShowOneButton(const char*, const char*, eDialogTitle, unsigned int,
                             unsigned int, unsigned int, const char*, ...);
    static int ShowTwoButtons(const char*, const char*, eDialogTitle, unsigned int, unsigned int,
                              unsigned int, unsigned int, unsigned int, eDialogFirstButtons,
                              const char*, ...);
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
    CSprintMenu(unsigned int, unsigned int, unsigned int);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
};
class CDragMenu : public IconOption
{
public:
    CDragMenu(unsigned int, unsigned int, unsigned int);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
};
class CCircuitMenu : public IconOption
{
public:
    CCircuitMenu(unsigned int, unsigned int, unsigned int);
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
    static_assert(sizeof(T)==0x4C,"Native race mode option fields");
    void* memory=::operator new[](sizeof(T));
    try { return memory ? ::new(memory) T(texture,name,0) : 0; }
    catch (...) { ::operator delete[](memory); throw; }
}

void CSprintMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                        unsigned int param1 , unsigned int param2 )
{
    if (data == 0x0C407210u)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(0);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

void CDragMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                     unsigned int param1 , unsigned int param2 )
{
    if (data == 0x0C407210u)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(2);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

void CCircuitMenu::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                        unsigned int param1 , unsigned int param2 )
{
    if (data == 0x0C407210u)
    {
        FEDatabase->GetOnlineSettings()->RaceMode = static_cast<GRace::Type>(1);
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    }
}

UIOnlineQuickJoin::UIOnlineQuickJoin(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    m_boLaunchMatchList = false;
    FEngSetLanguageHash(GetPackageName(), 0xB71B576Du, 0xCDF0CC03u);
    Setup();
}

void UIOnlineQuickJoin::Setup()
{
    if (TheOnlineManager.GetState() != OLS_LOBBY_IN_LOBBY)
    {
        LobbyCore::Instance().Resume(true);
        TheOnlineManager.StartLobby();
    }
    AddOption(::new ("CCircuitMenu",0) CCircuitMenu(0xE9638D3Eu,0x034FA2C1u,0));
    AddOption(::new ("CSprintMenu",0) CSprintMenu(0x2521E5EBu,0xB94FD70Eu,0));
    AddOption(::new ("CDragMenu",0) CDragMenu(0xAAAB31E9u,0x6F547E4Cu,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    RefreshHeader();
}

MenuScreen* CreateOnlineQuickJoin(ScreenConstructorData* data)
{
    static_assert(sizeof(UIOnlineQuickJoin)==0x14C,"Native complete allocation extent");
    return ::new ("UIOnlineQuickJoin",0) UIOnlineQuickJoin(data);
}

void UIOnlineQuickJoin::NotificationMessage(unsigned int msg, FEObject* obj,
                                            unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg, obj, param1, param2);
    switch (msg)
    {
    case 0x0C407210u:
    case 0x406415E3u:
        if (m_boLaunchMatchList)
            return;
        if (!FEDatabase->IsLANMode())
        {
            bEnableEAMessenger = false;
            const char* currentPackageName = GetPackageName();
            const char* text = GetLocalizedString(0xD157C200u);
            DialogInterface::ShowTwoButtons(currentPackageName, "", dialog_alert,
                0x417B2601u, 0x1A294DADu, 0xBB737C09u, 0x34DC1BCFu,
                0x34DC1BCFu, first_dialog_button1, text);
            return;
        }
        m_boLaunchMatchList = true;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 2;
        cFEng::Get()->SendPackageNotification(0x587C018Bu, GetPackageName(), 0);
        return;
    case 0x34DC1BCFu:
        bEnableEAMessenger = true;
        m_boLaunchMatchList = false;
        return;
    case 0x911AB364u:
        m_boLaunchMatchList = false;
        cFEng::Get()->SendPackageNotification(0x587C018Bu, GetPackageName(), 0);
        return;
    case 0xBB737C09u:
        m_boLaunchMatchList = true;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 2;
        cFEng::Get()->SendPackageNotification(0x587C018Bu, GetPackageName(), 0);
        return;
    case 0xE1FDE1D1u:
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
        GRaceParameters* param = database.GetRaceParameters(i);
        if (param->GetIsAvailable(static_cast<GRace::Context>(1)) &&
            UnlockSystem::IsEventAvailable(param->GetEventHash()) &&
            UnlockSystem::IsTrackUnlocked(static_cast<eUnlockFilters>(7), param->GetEventHash(), 0))
        {
            if (gamemode == static_cast<GRace::Type>(11))
            {
                if (param->GetRaceType() == static_cast<GRace::Type>(1) ||
                    param->GetRaceType() == static_cast<GRace::Type>(0) ||
                    param->GetRaceType() == static_cast<GRace::Type>(2))
                    matches[matchcount++] = param;
            }
            else if (gamemode == param->GetRaceType())
                matches[matchcount++] = param;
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
    const char* text = GetLocalizedString(0xDE5FF65Fu);
    FEPrintf(currentPackageName, 0x1AB2B613, text);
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
                0x417B2601u, 1, 1, GetLocalizedString(0xF77B0D99u));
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
    cFEng::Get()->SendGameNotification(0x4EBED0A1u,
        static_cast<UIOnlineGameSessionSearch*>(context)->GetPackageName(), 0xFFu);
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
extern unsigned int pcRaceResultsBlockState;

static void LeaveSearchSessionCB(LobbyApiMsgT* msg, void*)
{
    if (!msg->code || msg->code == 0x6E666E64 || msg->code == 0x6A6F696E)
        ConnectionCore::Instance().LeaveSession();
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_LOBBY_IDLE);
}

static void ShowJoiningSession(const char* package)
{
    FEPrintf(package, 0x1AB2B613, GetLocalizedString(0x984B3ECBu));
    FEngSetScript(package, 0xB8A7C6CCu, 0x00163C76u, true);
    FEngSetScript(package, 0xF9363F30u, 0x00163C76u, true);
    FEngSetInvisible(FEngFindObject(package, 0x07F9DCA9u));
    FEngDisableButton(package, 0xB8A7C6CCu);
}

void UIOnlineGameSessionSearch::NotificationMessage(unsigned int msg, FEObject*, unsigned int, unsigned int)
{
    switch (msg)
    {
    case 0x35F8620Bu:
        FEngSetCurrentButton(GetPackageName(), 0xB8A7C6CCu);
        return;
    case 0xE1FDE1D1u:
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        dialogactive = true;
        return;
    case 0x87F32B2Au:
    case 0x0C407210u:
    case 0x911AB364u:
        if (m_bWaitingForJoinResult || sessionstarted || dialogactive || LobbyGameSessions::Instance().GetMySession())
            return;
        break;

    case 0xC98356BAu:
        if (dialogactive || pcRaceResultsBlockState || NetworkCore::Instance().GetConnectionStatusPC())
            return;
        if (m_bWaitingToExit)
        {
            if (m_bWaitingForJoinResult)
                return;
            break;
        }
        if (!searcherror)
        {
            if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
            {
                if (sessionstarted && m_numSessions > 0 && !m_bJoinSessionOK)
                    ShowJoiningSession(GetPackageName());
                if (m_bJoinSessionOK && m_numSessions > 0)
                {
                    FEManager::Get()->AllowControllerError(true);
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
                0x96D7D398u, 0x5E112210u, 0x1A294DADu, 2, 3, 1, 1, first_dialog_button1, 0xE7C1621Au);
        }
        return;
    case 1:
    case 2:
    case 3:
        if (m_dialogHandle) DialogInterface::DismissDialog(m_dialogHandle);
        m_dialogHandle = 0;
        searchactive = false;
        searcherror = false;
        if (msg == 1)
            cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        else if (msg == 2)
            createsession();
        else if (m_eSearchSection == static_cast<eOnlineConnectingType>(2))
        {
            FEngSetCurrentButton(GetPackageName(), 0xB8A7C6CCu);
            LobbyCore::Instance().AbortCommand(FindSessionsCB, true);
            startsearch();
        }
        else
            cFEng::Get()->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng", 0, 0, false);
        return;
    case 0x4EBED0A1u:
        if (m_dialogHandle)
        {
            DialogInterface::DismissDialog(m_dialogHandle);
            m_dialogHandle = 0;
        }
        if (m_nDiscPercCBRetCode)
            m_dialogHandle = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 1, 1, GetLocalizedString(0xF77B0D99u));
        else
            startsearch();
        return;
    default:
        return;
    }
    cFEng::Get()->SendPackageNotification(0x587C018Bu, GetPackageName(), 0);
    dialogactive = true;
}
