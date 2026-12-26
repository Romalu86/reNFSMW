#include "../../../../Identifiers/Menus.hpp"
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/LobbyGameSessions.hpp"

class DialogInterface
{
public:
    static void DismissDialog(int handle);
};

#include "../../../../online/LobbyCore.hpp"
#include "../../../../world/OnlineManager.hpp"
extern const char* const g_LOBBY_ROOM_SCREEN;
extern const char* g_ONLINE_MAIN_MENU;

class OL_GameModeWidget : public FEToggleWidget
{
public:
    OL_GameModeWidget(bVector2& labelPosition, bVector2& valuePosition, bVector2& leftArrowPosition, bVector2& rightArrowPosition, bool enabled);
    explicit OL_GameModeWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_RankedGameWidget : public FEToggleWidget
{
public:
    OL_RankedGameWidget(bVector2& labelPosition, bVector2& valuePosition, bVector2& leftArrowPosition, bVector2& rightArrowPosition, bool enabled);
    explicit OL_RankedGameWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_CollisionDetectionWidget : public FEToggleWidget
{
public:
    OL_CollisionDetectionWidget(bVector2& labelPosition, bVector2& valuePosition, bVector2& leftArrowPosition, bVector2& rightArrowPosition, bool enabled);
    explicit OL_CollisionDetectionWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_PerformanceMatchingWidget : public FEToggleWidget
{
public:
    OL_PerformanceMatchingWidget(bVector2& labelPosition, bVector2& valuePosition, bVector2& leftArrowPosition, bVector2& rightArrowPosition, bool enabled);
    explicit OL_PerformanceMatchingWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class UIOnlineFilters : public UIWidgetMenu
{
public:
    UIOnlineFilters(ScreenConstructorData* sd);
    ~UIOnlineFilters() ;
    void NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2) ;
private:
    void Setup() ;
    int msgHandle;
};

void OL_GameModeWidget::Act(const char* parent_pkg, unsigned int data)
{
    int mode = static_cast<int>(OnlineSessionFilter.gameMode);
    if (data == FE_MSG_PAD_LEFT)
    {
        if (mode == 0)
            mode = 11;
        else
        {
            mode = static_cast<int>(static_cast<unsigned int>(mode) - 1u);
            if (mode < 0)
                mode = 0;
            else if (mode > 2)
                mode = 2;
        }
    }
    else if (data == FE_MSG_PAD_RIGHT)
    {
        if (mode == 11)
            mode = 0;
        else
        {
            mode = static_cast<int>(static_cast<unsigned int>(mode) + 1u);
            if (mode > 2)
                mode = 11;
        }
    }
    OnlineSessionFilter.gameMode = static_cast<GRace::Type>(mode);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
    cFEng::Get()->SendGameNotification(FE_MSG_FEMSG_REFRESH_WIDGETS, parent_pkg, FE_MSG_ALL_PLAYERS_UINT);
}

void OL_GameModeWidget::Draw()
{
    int hash = 0;
    switch (static_cast<int>(OnlineSessionFilter.gameMode))
    {
    case static_cast<GRace::Type>(1): hash = FE_TEXT_CIRCUIT_INT; break;
    case static_cast<GRace::Type>(0): hash = static_cast<int>(FE_TEXT_SPRINT); break;
    case static_cast<GRace::Type>(2): hash = FE_TEXT_DRAG_INT; break;
    case static_cast<GRace::Type>(11): hash = FE_TEXT_ANY; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), FE_KEY_OL_GAME_MODE);
}

void OL_RankedGameWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.rankedGames);
    if (data == FE_MSG_PAD_LEFT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == FE_MSG_PAD_RIGHT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.rankedGames = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

void OL_RankedGameWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.rankedGames)
    {
    case YES: hash = FE_KEY_OL_RANKED_INT; break;
    case NO: hash = FE_KEY_OL_UNRANKED_INT; break;
    case ANY: hash = FE_TEXT_ANY; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), FE_KEY_OL_GAME_TYPE);
}

void OL_CollisionDetectionWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.collisionDetection);
    if (data == FE_MSG_PAD_LEFT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == FE_MSG_PAD_RIGHT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.collisionDetection = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

void OL_CollisionDetectionWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.collisionDetection)
    {
    case YES: hash = FE_KEY_COMMON_ON_INT; break;
    case NO: hash = FE_KEY_COMMON_OFF_INT; break;
    case ANY: hash = FE_TEXT_ANY; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), FE_TEXT_COLLISION_DETECTION);
}

void OL_PerformanceMatchingWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.performanceMatching);
    if (data == FE_MSG_PAD_LEFT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == FE_MSG_PAD_RIGHT)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.performanceMatching = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

void OL_PerformanceMatchingWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.performanceMatching)
    {
    case YES: hash = FE_KEY_COMMON_ON_INT; break;
    case NO: hash = FE_KEY_COMMON_OFF_INT; break;
    case ANY: hash = FE_TEXT_ANY; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), FE_TEXT_PERFORMANCE_MATCHING);
}

void UIOnlineFilters::Setup()
{
    OnlineSessionFilter.gameMode = static_cast<GRace::Type>(11);
    OnlineSessionFilter.collisionDetection = ANY;
    OnlineSessionFilter.performanceMatching = ANY;
    OnlineSessionFilter.rankedGames = FEDatabase->IsLANMode() ? NO : ANY;
}

UIOnlineFilters::~UIOnlineFilters()
{
    if (msgHandle)
    {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle = 0;
    }
}

UIOnlineFilters::UIOnlineFilters(ScreenConstructorData* sd)
    : UIWidgetMenu(sd), msgHandle(0)
{
    if (TheOnlineManager.GetState() != OLS_LOBBY_IN_LOBBY)
    {
        LobbyCore::Instance().Resume(true);
        TheOnlineManager.StartLobby();
    }
    Setup();
    if (!FEDatabase->IsLANMode())
        AddToggleOption(new OL_RankedGameWidget(true), true);
    AddToggleOption(new OL_GameModeWidget(true), true);
    AddToggleOption(new OL_CollisionDetectionWidget(true), true);
    AddToggleOption(new OL_PerformanceMatchingWidget(true), true);
    SetInitialOption(0);
}

void UIOnlineFilters::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg, obj, param1, param2);
    switch (msg)
    {
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackageSwitch(FEDatabase->GetOnlineSettings()->ePrevPage == ePrevPage_LobbyRoom
            ? g_LOBBY_ROOM_SCREEN : g_ONLINE_MAIN_MENU, 0, 0, false);
        FEDatabase->GetOnlineSettings()->ePrevPage = ePrevPage_None;
        break;

    case FE_MSG_PAD_ACCEPT:
        FEDatabase->GetOnlineSettings()->ePrevPage = ePrevPage_None;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 3;
        cFEng::Get()->QueuePackageSwitch("OL_Find_Session.fng", 0, 0, false);
        break;

    case FE_MSG_PAD_LEFT:
    case FE_MSG_PAD_RIGHT:
        if (!FEDatabase->IsLANMode() && pCurrentOption && pCurrentOption == GetWidget(1))
        {
            if (OnlineSessionFilter.rankedGames == YES)
            {
                OnlineSessionFilter.collisionDetection = YES;
                GetWidget(3)->Draw();
                GetWidget(3)->Disable();
                OnlineSessionFilter.performanceMatching = YES;
                GetWidget(4)->Draw();
                GetWidget(4)->Disable();
            }
            else
            {
                GetWidget(3)->Enable();
                GetWidget(3)->Draw();
                GetWidget(4)->Enable();
                GetWidget(4)->Draw();
            }
        }
        break;
    }
}

MenuScreen* CreateOnlineFilters(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineFilters", 0) UIOnlineFilters(sd);
}
