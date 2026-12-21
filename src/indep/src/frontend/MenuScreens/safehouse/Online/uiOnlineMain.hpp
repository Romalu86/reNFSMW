#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include <cstdint>
class FEngFont;
class RideInfo;
class FECarRecord;
struct LobbyApiMsgT;
class PlayerScrollerDatum : public ScrollerDatum
{
public:
    PlayerScrollerDatum();
    ~PlayerScrollerDatum() ;
    unsigned int carNameHash;
    Physics::Info::Performance carPerformance;
    bool hasCompletedCareer,makingChanges;
    char name[16];
    unsigned int points;
    bool m_bValidData;
};
static_assert(sizeof(PlayerScrollerDatum)==68,"Native player datum geometry");

inline PlayerScrollerDatum::PlayerScrollerDatum()
    : ScrollerDatum(),carNameHash(0),hasCompletedCareer(false),makingChanges(false),
      points(0xFFFFFFFFu),m_bValidData(false)
{
    name[0]=0;
}

class UIOLGameRoom : public MenuScreen
{
    friend class OnlineGameRoomPlayerDetailsScreen;
public:
    UIOLGameRoom(ScreenConstructorData* sd);
    ~UIOLGameRoom() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static void DisplayGameDetails(MenuScreen* pGameRoom);
private:
    static PlayerScrollerDatum* mSelectedPlayerDatum;
    class ChatBuffer
    {
    public:
        ChatBuffer(const char* packagename);
        ~ChatBuffer();
        void Receive(char* message);
        void ScrollChatBodyUp();
        void ScrollChatBodyDown();
        char* GetChatBuffer();
        FEObject* mpArrow1;
        FEObject* mpArrow2;
        FEScrollBar mScrollBar;
    private:
        int WordWrap(char* message);
        void AddLine(char* message,int size);
        void Display();
        FEString* mpChatBody;
        FEngFont* mpFont;
        int mWidth,mFlags,mScroll,mLines;
        char mBuffer[4096];
    };
    static_assert(sizeof(ChatBuffer)==4220,"Native complete ChatBuffer geometry");
    static void ReceiveChatCB(void* online_chat_panel,char* message,bool is_private,bool is_special,bool is_local);
    void Setup();
    void LeaveSession();
    void UpdateCountdown();
    void UpdateRoomConnections();
    bool HandleSessionMessage(unsigned int message,FEObject* obj);
    void SetRoomConnecting(int row,bool connecting);
    void SetRoomPing(int row,int strength,bool pending);
    void BeginChat(bool);
    void VerifyMyCar();
    void SetDelayedDialog(unsigned int titleHash,unsigned int pressMessage,unsigned int cancelMessage,const char* text);
    void MaybeShowDelayedDialog();
    void MaybeDismissDialog();
    void MaybeSwitchToLobby();
    static void StartGameCB(LobbyApiMsgT* msg,void* context);
    static void CreateSessionCB(LobbyApiMsgT* msg,void* context);
    static void LeaveSessionCB(LobbyApiMsgT* msg,void* context);
    static void GetUserOnlineRecordCB(LobbyApiMsgT* msg,void* context);
    void SubmitComplaintCB(LobbyApiMsgT* msg);
    void ExitToOnlineMain();
    void Redraw();
    void InitializePlayerList();
    void PopulatePlayerList();
    void MaybeUpdateSession();
    void MaybeCreateGameInSession();
    void SendChallengeInvite(char* name);
    void AddOpenSlotAtIndex(int index);
    void AddSessionPlayers();
    void ScrollPlayerList(int direction);
    Timer m_InfoBoxTimer;
    Scrollerina playerScroller;
    ChatBuffer mChat;
    bool startButtonEnabled;
    FEObject* the_type_area;
    int msgHandle;
    // Real native DWORD at116C, cleared by the constructor. Its source name and
    // semantic type remain unknown; this is observed storage, not padding.
    std::uint32_t unclassifiedRoomState;
    RideInfo* m_rideInfo;
    unsigned int m_carHandle;
    FECarRecord* m_carRecord;
    bool m_viewingModalDisplay,m_setDimState;
    Timer m_startGameTimer;
    bool m_bTestStartGameTimeOut,m_sendPrivateMsg;
    ScrollerSlot* m_startReadySlot;
    bool m_isPrivateRoom;
    int m_numPlayers;
    bool m_bWaitingToViewCar;
    unsigned int m_slotIndex;
    bool m_bShowingHostModal,m_bShowingClientModal,m_bSetSelectionToUser,
         m_bLocallyReady,m_bReadyButtonPressed,doUpdateSession,doDismissDialog,
         doSwitchToLobby,m_bChangingSettings;
    // Four separately observed byte stores. Their original identities and the
    // location of the PS2 host timer remain unresolved; no outer sizeof is claimed.
    std::uint8_t unclassifiedRoomFlagFirst,unclassifiedRoomFlagSecond,exitToParentAfterLeavingSession,unclassifiedRoomFlagLast;
    struct {
        bool showDialog;
        unsigned int dialogTitle,buttonPressedMessage,buttonCancelMessage;
        const char* dialogText;
    } delayedDialogDetails;
};
