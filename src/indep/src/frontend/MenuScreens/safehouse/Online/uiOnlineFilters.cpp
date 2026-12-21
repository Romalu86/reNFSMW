#include "../../common/feUIWidgetMenu.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/LobbyGameSessions.hpp"

class DialogInterface
{
public:
    static void DismissDialog(int);
};

#include "../../../../online/LobbyCore.hpp"
#include "../../../../world/OnlineManager.hpp"
extern const char* const g_LOBBY_ROOM_SCREEN;
extern const char* g_ONLINE_MAIN_MENU;

// PC constructs each toggle directly from its enable flag.

class OL_GameModeWidget : public FEToggleWidget
{
public:
    OL_GameModeWidget(bVector2&, bVector2&, bVector2&, bVector2&, bool);
    explicit OL_GameModeWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_RankedGameWidget : public FEToggleWidget
{
public:
    OL_RankedGameWidget(bVector2&, bVector2&, bVector2&, bVector2&, bool);
    explicit OL_RankedGameWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_CollisionDetectionWidget : public FEToggleWidget
{
public:
    OL_CollisionDetectionWidget(bVector2&, bVector2&, bVector2&, bVector2&, bool);
    explicit OL_CollisionDetectionWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};
class OL_PerformanceMatchingWidget : public FEToggleWidget
{
public:
    OL_PerformanceMatchingWidget(bVector2&, bVector2&, bVector2&, bVector2&, bool);
    explicit OL_PerformanceMatchingWidget(bool enabled) : FEToggleWidget(enabled) { SetBackingOffsetX(-235.0f); }
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

// Native size0x128: full UIWidgetMenu0x124 and the original dialog handle.
class UIOnlineFilters : public UIWidgetMenu
{
public:
    UIOnlineFilters(ScreenConstructorData*);
    ~UIOnlineFilters() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
private:
    void Setup() ;
    int msgHandle;
};

// PC 00523C90.
void OL_GameModeWidget::Act(const char* parent_pkg, unsigned int data)
{
    int mode = static_cast<int>(OnlineSessionFilter.gameMode);
    if (data == 0x9120409Eu)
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
    else if (data == 0xB5971BF1u)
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
    cFEng::Get()->SendGameNotification(0x92B703B5u, parent_pkg, 0xFFu);
}

// PC 00523D10, including the native switch table.
void OL_GameModeWidget::Draw()
{
    int hash = 0;
    switch (static_cast<int>(OnlineSessionFilter.gameMode))
    {
    case static_cast<GRace::Type>(1): hash = 0x034FA2C1; break;
    case static_cast<GRace::Type>(0): hash = static_cast<int>(0xB94FD70Eu); break;
    case static_cast<GRace::Type>(2): hash = 0x6F547E4C; break;
    case static_cast<GRace::Type>(11): hash = 0x7105FB23; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), 0xFD81B9F7u);
}

// PC 00523DF0.
void OL_RankedGameWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.rankedGames);
    if (data == 0x9120409Eu)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == 0xB5971BF1u)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.rankedGames = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

// PC 00523E40.
void OL_RankedGameWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.rankedGames)
    {
    case YES: hash = 0x66CF56AE; break;
    case NO: hash = 0x0E1F1271; break;
    case ANY: hash = 0x7105FB23; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), 0xFD85BCB4u);
}

// PC 00523EF0.
void OL_CollisionDetectionWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.collisionDetection);
    if (data == 0x9120409Eu)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == 0xB5971BF1u)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.collisionDetection = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

// PC 00523F40.
void OL_CollisionDetectionWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.collisionDetection)
    {
    case YES: hash = 0x417B2604; break;
    case NO: hash = 0x70DFE5C2; break;
    case ANY: hash = 0x7105FB23; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), 0x7712E575u);
}

// PC 00523FF0.
void OL_PerformanceMatchingWidget::Act(const char* parent_pkg , unsigned int data)
{
    int value = static_cast<int>(OnlineSessionFilter.performanceMatching);
    if (data == 0x9120409Eu)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) - 1u);
        if (value < 0) value = 2;
    }
    else if (data == 0xB5971BF1u)
    {
        value = static_cast<int>(static_cast<unsigned int>(value) + 1u);
        if (value > 2) value = 0;
    }
    OnlineSessionFilter.performanceMatching = static_cast<YesNoAny>(value);
    bMovedLastUpdate = true;
    BlinkArrows(data);
    Draw();
}

// PC 00524040.
void OL_PerformanceMatchingWidget::Draw()
{
    int hash = 0;
    switch (OnlineSessionFilter.performanceMatching)
    {
    case YES: hash = 0x417B2604; break;
    case NO: hash = 0x70DFE5C2; break;
    case ANY: hash = 0x7105FB23; break;
    default: break;
    }
    FEngAssignStringLanguage(GetDataObject(), static_cast<unsigned int>(hash));
    FEngAssignStringLanguage(GetTitleObject(), 0x711179F7u);
}

// PC 00513A60.
void UIOnlineFilters::Setup()
{
    OnlineSessionFilter.gameMode = static_cast<GRace::Type>(11);
    OnlineSessionFilter.collisionDetection = ANY;
    OnlineSessionFilter.performanceMatching = ANY;
    OnlineSessionFilter.rankedGames = FEDatabase->IsLANMode() ? NO : ANY;
}

// PC 0053DF40; deleting destructor54BB70 is excluded.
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
    case 0x911AB364u:
        cFEng::Get()->QueuePackageSwitch(FEDatabase->GetOnlineSettings()->ePrevPage == ePrevPage_LobbyRoom
            ? g_LOBBY_ROOM_SCREEN : g_ONLINE_MAIN_MENU, 0, 0, false);
        FEDatabase->GetOnlineSettings()->ePrevPage = ePrevPage_None;
        break;

    case 0x406415E3u:
        FEDatabase->GetOnlineSettings()->ePrevPage = ePrevPage_None;
        FEDatabase->GetOnlineSettings()->SelectedConnectingScreen = 3;
        cFEng::Get()->QueuePackageSwitch("OL_Find_Session.fng", 0, 0, false);
        break;

    case 0x9120409Eu:
    case 0xB5971BF1u:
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

static_assert(sizeof(UIOnlineFilters) == 0x128, "PC online filter screen size");
static_assert(sizeof(OL_RankedGameWidget) == 0x5c, "PC online toggle size");
MenuScreen* CreateOnlineFilters(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineFilters", 0) UIOnlineFilters(sd);
}
