#include "../../../../Identifiers/Menus.hpp"
#include "../../../FECarViewer.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "GameRoomSubMenus.hpp"
#include "uiOnlineMain.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../online/LobbyGameSessions.hpp"
#include "../../../../online/LobbyGames.hpp"
#include "../../../../world/OnlineManager.hpp"
#include "../../../../world/CarInfo.hpp"
#include "../../../../../bware/inc/bware.hpp"
extern const char* const g_GameRoomName;
bool DoesStringExist(unsigned int label);
char* GetLocalizedString(unsigned int string_label);






OL_GameRoomCarSelect::OL_GameRoomCarSelect(ScreenConstructorData* sd)
    : MenuScreen(sd),CarsList(),
      m_optionList(GetPackageName(),0,0,true,true,false,true),
      AccelerationSlider(),TopSpeedSlider(),HandlingSlider()
{
    LobbyGameSessions::Instance().StartSessionChanges();
    m_stable=FEDatabase->GetPlayerCarStable(0);
    Setup();
}


OL_GameRoomCarSelect::~OL_GameRoomCarSelect()
{
    cFEng::Get()->SendGameNotification(FE_GAME_ROOM_UPDATE_ROOM,g_GameRoomName,FE_MSG_ALL_PLAYERS_UINT);
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
        LobbyGameSessions::Instance().FinishSessionChanges();
}


void OL_GameRoomCarSelect::ClearCarList()
{
    CarsList.DeleteAllElements();
}


bool OL_GameRoomCarSelect::LookupCurrentList(int m_currentCarHandle)
{
    pCurrentNode=CarsList.GetHead();
    m_index=0;
    do
    {
        if (pCurrentNode->mHandle==static_cast<unsigned int>(m_currentCarHandle)) return true;
        ++m_index;
        pCurrentNode=CarsList.GetNextCircular(pCurrentNode);
    } while (pCurrentNode!=CarsList.GetHead());
    return false;
}


void OL_GameRoomCarSelect::FilterNext()
{
    unsigned int filter=m_filter&FE_CAR_FILTER_LIST_MASK;
    if (filter==8u) filter=1u;
    else filter<<=1;
    m_filter=filter;
    BuildCarList();
}

void OL_GameRoomCarSelect::FilterPrev()
{
    unsigned int filter=m_filter&FE_CAR_FILTER_LIST_MASK;
    if (filter==1u) filter=8u;
    else filter>>=1;
    m_filter=filter;
    BuildCarList();
}


void OL_GameRoomCarSelect::UpdateCarChoiceDisplay()
{
    ScrollerDatum* datum=m_optionList.FindDatumInSlot(m_optionList.GetSlot(1));
    FECarRecord* fe_car=m_stable->GetCarRecordByHandle(m_currentCarHandle);
    char* string;
    if (fe_car->GetNameHash()!=FE_TEXT_FENG_DEFAULT_STRING_ERROR && DoesStringExist(fe_car->GetNameHash()))
    {
        string=datum->Strings.GetHead()->String;
        bStrCpy(string,GetLocalizedString(fe_car->GetNameHash()));
    }
    else
    {
        string=datum->Strings.GetHead()->String;
        bStrCpy(string,fe_car->GetDebugName());
    }
}


void OL_GameRoomCarSelect::BuildRideAndUpdate()
{
    RideInfo ride;
    m_stable->BuildRideForPlayer(m_currentCarHandle,0,&ride);
    CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
    UpdateCarChoiceDisplay();
    UpdateCarListName();
    m_optionList.Update(true);
}


void OL_GameRoomCarSelect::EditOption(int direction)
{
    switch (m_optionList.GetSelectedDatumIndex())
    {
    case 1:
        if (direction)
        {
            FilterNext();
            while (CarsList.IsEmpty()) FilterNext();
        }
        else
        {
            FilterPrev();
            while (CarsList.IsEmpty()) FilterPrev();
        }
        pCurrentNode=CarsList.GetHead();
        m_currentCarHandle=pCurrentNode->mHandle;
        BuildRideAndUpdate();
        break;
    case 2:
        if (direction)
        {
            bNode* end=CarsList.EndOfList();
            bNode* next=pCurrentNode->GetNext();
            if (next==end) next=end->GetNext();
            pCurrentNode=static_cast<SelectableCar*>(next);
            ++m_index;
            if (m_index>=m_total) m_index=0;
        }
        else
        {
            bNode* end=CarsList.EndOfList();
            bNode* prev=pCurrentNode->GetPrev();
            if (prev==end) prev=end->GetPrev();
            pCurrentNode=static_cast<SelectableCar*>(prev);
            --m_index;
            if (m_index<0) m_index=m_total-1;
        }
        m_currentCarHandle=pCurrentNode->mHandle;
        BuildRideAndUpdate();
        break;
    }
    FEPrintf(GetPackageName(),FE_KEY_NUMBER,"%d",m_index+1);
    FEPrintf(GetPackageName(),FE_CUSTOM_MAXIMUM,"%d",m_total);
}


MenuScreen* CreateGameRoomCarSelectScreen(ScreenConstructorData* sd)
{
    return ::new ("OL_GameRoomCarSelect", 0) OL_GameRoomCarSelect(sd);
}


EditGameDetails::EditGameDetails(ScreenConstructorData* sd)
    : MenuScreen(sd),m_optionList(GetPackageName(),0,0,true,true,false,true),
      m_modelist(),m_CircuitTracks(),m_SprintTracks(),m_DragTracks()
{
    LobbyGameSessions::Instance().StartSessionChanges();
    Setup();
}


EditGameDetails::~EditGameDetails()
{
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
    {
        LobbyGameSessions::Instance().FinishSessionChanges();
        LobbyGameSessions::Instance().SettingsHaveChanged();
    }
}


void EditGameDetails::UpdateEditPosition()
{
    char buf[32]={0};
    m_optionList.HighlightSelected();
    unsigned int selected=m_optionList.GetSelectedDatumIndex();
    FEngSNPrintf(buf,sizeof(buf),"POS%d",selected);
    const char* currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,FE_KEY_WORLD_MAP_PRIMARY,FEHashUpper(buf),true);
    m_optionList.Update(true);
}

#include "../../../careers/UnlockSystem.hpp"
#include "../../../database/RaceDB.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
#include <new>
#include <utility>
extern int gQRSortPlayer;
int SortCarsByUnlock(SelectableCar* before,SelectableCar* after);
bool GetIsCollectorsEdition();

template<class T>
static T* CreateGameRoomComponent()
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(); }
    catch(...) { ::operator delete[](memory);throw; }
}
template<class T, class A0>
static T* CreateGameRoomComponent(A0 a0)
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(a0); }
    catch(...) { ::operator delete[](memory);throw; }
}
template<class T, class A0, class A1, class A2>
static T* CreateGameRoomComponent(A0 a0, A1 a1, A2 a2)
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new(memory) T(a0, a1, a2); }
    catch(...) { ::operator delete[](memory);throw; }
}

class GameRoomActionDatum : public ScrollerDatum
{
public:
    unsigned int message;
    GameRoomActionDatum() : ScrollerDatum(),message(0) {}
};

class OnlineGameRoomPlayerDetailsScreen : public MenuScreen
{
    Scrollerina options_;
    FEScrollBar scrollBar_;
    char playerName_[16];
    bool closing_;
    TwoStageSlider acceleration_,topSpeed_,handling_;
    void Setup();
public:
    explicit OnlineGameRoomPlayerDetailsScreen(ScreenConstructorData* data);
    ~OnlineGameRoomPlayerDetailsScreen() ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};

void FEngInitCarPerformanceSlidersPC(const char* package,TwoStageSlider* top_speed,TwoStageSlider* acceleration,TwoStageSlider* handling);
void FEngUpdateCarPerformanceSlidersPC(const char* package,TwoStageSlider* top_speed,TwoStageSlider* acceleration,TwoStageSlider* handling,Physics::Info::Performance performance);

OnlineGameRoomPlayerDetailsScreen::OnlineGameRoomPlayerDetailsScreen(ScreenConstructorData* data)
    : MenuScreen(data),options_(GetPackageName(),0,0,true,true,false,true),
      scrollBar_(GetPackageName(),"ScrollBar",true,false,false),closing_(false)
{
    LobbyGameSessions::Instance().StartSessionChanges();
    Setup();
    bStrCpy(playerName_,UIOLGameRoom::mSelectedPlayerDatum->name);
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_GAME_ROOM_MATCH_PRIMARY));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_GAME_ROOM_MATCH_STATUS));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_GAME_ROOM_MATCH_DETAILS));
}

OnlineGameRoomPlayerDetailsScreen::~OnlineGameRoomPlayerDetailsScreen()
{
    if(TheOnlineManager.GetState()!=OLS_DISCONNECTED)
        LobbyGameSessions::Instance().FinishSessionChanges();
    cFEng::Get()->QueueGameMessage(FE_GAME_ROOM_UPDATE_ROOM,g_GameRoomName,255);
    options_.DeleteScrollerData();
}

void OnlineGameRoomPlayerDetailsScreen::Setup()
{
    FEngInitCarPerformanceSlidersPC(GetPackageName(),&topSpeed_,&acceleration_,&handling_);
    Physics::Info::Performance performance=UIOLGameRoom::mSelectedPlayerDatum->carPerformance;
    FEngUpdateCarPerformanceSlidersPC(GetPackageName(),&topSpeed_,&acceleration_,&handling_,performance);
    unsigned int nameHash=UIOLGameRoom::mSelectedPlayerDatum->carNameHash;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_CAR_TYPE,nameHash);
    const char* name=UIOLGameRoom::mSelectedPlayerDatum->name;
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_PLAYER_NAME),name);
    const unsigned int points=UIOLGameRoom::mSelectedPlayerDatum->points;
    FEPrintf(GetPackageName(),FE_KEY_SKILL,"%d",points);
    const bool matching=FEDatabase->GetOnlineSettings()->PerformanceMatching;
    FEngSetScript(GetPackageName(),FE_GAME_ROOM_STATUS_OVERLAY,matching?FE_KEY_SHOW:FE_KEY_HIDE,true);
    for(unsigned int i=0;i<3;++i)
    {

        ScrollerSlot* slot=CreateGameRoomComponent<ScrollerSlot>();
        char objectName[36];
        FEngSNPrintf(objectName,36,"Option_%d",i+1);
        const char* package=GetPackageName();
        FEString* string=FEngFindString(package,static_cast<int>(FEHashUpper(objectName)));
        slot->AddData(string);
        options_.AddSlot(slot);
        if(i==0) options_.SetSelected(slot);
    }
    int emptyFrom=1;
    if(LobbyGames::Instance().GetMyGame())
    {

        GameRoomActionDatum* datum=CreateGameRoomComponent<GameRoomActionDatum>();
        datum->AddData(GetLocalizedString(FE_TEXT_SEND_PRIVATE_MESSAGE),0);
        datum->message=FE_KEY_SEND_PRIVATE_MESSAGE;
        options_.AddData(datum);
        options_.Enable(datum);
        emptyFrom=2;
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SCROLLER_PARENT_ITEM));
    for(int i=emptyFrom;i<=3;++i)
    {
        char objectName[36];
        FEngSNPrintf(objectName,36,"Option_%d",i);
        const char* package=GetPackageName();
        FEPrintf(package,static_cast<int>(FEHashUpper(objectName)),"%s"," ");
    }
    options_.HighlightSelected();
    options_.Update(true);
}

void OnlineGameRoomPlayerDetailsScreen::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(!closing_ && bStrCmp(playerName_,UIOLGameRoom::mSelectedPlayerDatum->name)!=0)
    {
        cFEng::Get()->QueuePackageMessage(FE_KEY_PAD_BACK,GetPackageName(),0);
        closing_=true;
    }
    switch(message)
    {
    case FE_KEY_PAD_UP:
        if(!closing_)
        {
            options_.ScrollNext();
            options_.HighlightSelected();
        }
        break;
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if(!closing_)
        {
            GameRoomActionDatum* selected=static_cast<GameRoomActionDatum*>(options_.GetSelectedDatum());
            if(selected) cFEng::Get()->QueueGameMessage(selected->message,g_GameRoomName,255);
            cFEng::Get()->QueuePackagePop(1);
            FEngSetScript(g_GameRoomName,FE_GAME_ROOM_INFO_GROUP,FE_KEY_SHOW,true);
            cFEng::Get()->QueueGameMessage(FE_GAME_ROOM_CHANGE_SELECTION,g_GameRoomName,255);
        }
        break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName,FE_GAME_ROOM_INFO_GROUP,FE_KEY_SHOW,true);
        cFEng::Get()->QueueGameMessage(FE_GAME_ROOM_CHANGE_SELECTION,g_GameRoomName,255);
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        {
            char objectName[32]={};
            options_.UpdateMousePC();
            const unsigned int index=options_.GetSelectedNodeIndex();
            FEngSNPrintf(objectName,32,"Host_High_Light_%d",index);
            const char* package=GetPackageName();
            if(FEngIsPrimaryPressedOverObjectPC(FEngFindObject(package,FEHashUpper(objectName))))
                cFEng::Get()->QueueGameMessage(FE_KEY_BUTTON_PRESSED,GetPackageName(),255);
        }
        break;
    case FE_KEY_PAD_DOWN:
        if(!closing_)
        {
            options_.ScrollPrev();
            options_.HighlightSelected();
        }
        break;
    }
}

MenuScreen* CreateOnlineGameRoomPlayerDetailsScreen(ScreenConstructorData* data)
{

    return CreateGameRoomComponent<OnlineGameRoomPlayerDetailsScreen>(data);
}


void FEngInitCarPerformanceSlidersPC(const char* package,TwoStageSlider* top_speed,TwoStageSlider* acceleration,TwoStageSlider* handling)
{
    acceleration->Init(package,"ACCELERATION",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    top_speed->Init(package,"TOPSPEED",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    handling->Init(package,"HANDLING",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
}

void FEngUpdateCarPerformanceSlidersPC(const char* package ,TwoStageSlider* top_speed,TwoStageSlider* acceleration,TwoStageSlider* handling,Physics::Info::Performance performance)
{
    acceleration->SetValue(performance.Acceleration);
    acceleration->fPreviewValue=bMath::Minimum(bMath::Maximum(performance.Acceleration,acceleration->fMinValue),acceleration->fMaxValue);
    acceleration->Draw();
    top_speed->SetValue(performance.TopSpeed);
    top_speed->fPreviewValue=bMath::Minimum(bMath::Maximum(performance.TopSpeed,top_speed->fMinValue),top_speed->fMaxValue);
    top_speed->Draw();
    handling->SetValue(performance.Handling);
    handling->fPreviewValue=bMath::Minimum(bMath::Maximum(performance.Handling,handling->fMinValue),handling->fMaxValue);
    handling->Draw();
}




void OL_GameRoomCarSelect::BuildBonusCarListPC()
{
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST15,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST15,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST14,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST14,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST13,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST13,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST12,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST12,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST11,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST11,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST10,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST10,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST9,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST9,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST8,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST8,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST7,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST7,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST6,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST6,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST5,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST5,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST4,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST4,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST3,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST3,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BLACKLIST2,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BLACKLIST2,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_KEY_E3_DEMO_BMW,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_KEY_E3_DEMO_BMW,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BONUS_REWARD,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BONUS_REWARD,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BMW_BONUS,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BMW_BONUS,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_CAR_BONUS_CHALLENGE,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_BONUS_CHALLENGE,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,FE_KEY_CASTROLGT,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_KEY_CASTROLGT,false):0;
            CarsList.AddTail(node);
        }
    if (GetIsCollectorsEdition())
    {
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_H,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_I,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_A,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_B,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_C,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_E,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_J,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_F,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_G,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(FE_CAR_COLLECTOR_SPECIALTY_D,false):0;
            CarsList.AddTail(node);
        }
    }
}

void OL_GameRoomCarSelect::BuildCarList()
{
    gQRSortPlayer=0;
    ClearCarList();
    m_total=0;
    if (m_filter&8) BuildBonusCarListPC();
    else
    {
        m_stable=FEDatabase->GetPlayerCarStable(0);
        m_filter|=FE_CAR_FILTER_REGION_ALL;
        for (int i=0;i<200;++i)
        {
            FECarRecord* fe_car=m_stable->GetCarByIndex(i);
            if (!fe_car->IsValid() || !fe_car->MatchesFilter(static_cast<int>(m_filter))) continue;
            const unsigned int handle=fe_car->Handle;
            const bool bCarUnLocked=UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(7),handle,0);
            if (bCarUnLocked)
                CarsList.AddTail(::new (__FILE__,__LINE__) SelectableCar(fe_car->Handle,false));
        }
    }
    m_total=CarsList.TraversebList(0);
    if (!CarsList.IsEmpty())
    {
        switch (m_filter&FE_CAR_FILTER_LIST_MASK)
        {
        case 1: case 2: case 8: case 16: CarsList.Sort(SortCarsByUnlock); break;
        }
        m_index=0;
        pCurrentNode=CarsList.GetHead();
    }
}

void OL_GameRoomCarSelect::UpdateCarListName()
{
    m_stable->GetCarRecordByHandle(m_currentCarHandle);
    unsigned int language_hash;
    switch (m_filter&FE_CAR_FILTER_LIST_MASK)
    {
    case 1: language_hash=FE_TEXT_GAME_ROOM_SUB_MENUS_STOCK; break;
    case 2: language_hash=FE_TEXT_CAREER; break;
    case 4: language_hash=FE_TEXT_CARS; break;
    case 8: language_hash=FE_TEXT_BONUS; break;
    case 16: language_hash=FE_TEXT_PRESET; break;
    case 32: language_hash=FE_TEXT_DEBUG; break;
    default: language_hash=0; break;
    }
    ScrollerDatum* datum=m_optionList.FindDatumInSlot(m_optionList.GetSlot(0));
    bStrCpy(datum->Strings.GetHead()->String,GetLocalizedString(language_hash));
    Physics::Info::Performance performance;
    FECarRecord* car=m_stable->GetCarRecordByHandle(m_currentCarHandle);
    Attrib::Gen::pvehicle vehicle(car->VehicleKey,0,0);
    if (car->Customization!=FE_RECORD_INVALID_HANDLE)
        m_stable->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(vehicle);
    Physics::Info::EstimatePerformance(vehicle,performance);
    FEngUpdateCarPerformanceSlidersPC(GetPackageName(),&TopSpeedSlider,&AccelerationSlider,&HandlingSlider,performance);
}

void OL_GameRoomCarSelect::Setup()
{
    FEngInitCarPerformanceSlidersPC(GetPackageName(),&TopSpeedSlider,&AccelerationSlider,&HandlingSlider);
    ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
    slot->AddData(FEngResolvePackageString(GetPackageName(),FE_GAME_ROOM_OPTION1_INT));
    m_optionList.AddSlot(slot);
    slot=::new (__FILE__,__LINE__) ScrollerSlot;
    slot->AddData(FEngResolvePackageString(GetPackageName(),FE_GAME_ROOM_OPTION2_INT));
    m_optionList.AddSlot(slot);
    ScrollerDatum* datum=::new (__FILE__,__LINE__) ScrollerDatum;
    datum->AddData("11",0);
    m_optionList.AddData(datum);
    m_optionList.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum;
    datum->AddData("22",0);
    m_optionList.AddData(datum);
    m_optionList.Enable(datum);
    m_currentCarHandle=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0);
    m_filter=1;
    BuildCarList();
    if (!LookupCurrentList(static_cast<int>(m_currentCarHandle)))
    {
        for (;;)
        {
            FilterNext();
            if (m_filter&1)
            {
                m_index=0;
                pCurrentNode=CarsList.GetHead();
                m_currentCarHandle=pCurrentNode->mHandle;
                break;
            }
            if (LookupCurrentList(static_cast<int>(m_currentCarHandle))) break;
        }
    }
    FEPrintf(GetPackageName(),FE_KEY_NUMBER_INT,"%d",m_index+1);
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_MAXIMUM),"%d",m_total);
    BuildRideAndUpdate();
}

void OL_GameRoomCarSelect::HandleMouseObjectPC(FEObject* object)
{
    unsigned int selected=m_optionList.GetSelectedDatumIndex();
    if (selected==1)
    {
        if (object->NameHash==FEHashUpper("MOUSE ARROW LEFT1"))
        {
            EditOption(0);
            const char* package=GetPackageName();
            FEngApplyScript(package,FEHashUpper("LEFT ARROW"),FE_KEY_PRESSED,true);
        }
        else if (object->NameHash==FEHashUpper("MOUSE ARROW RIGHT1"))
        {
            EditOption(1);
            const char* package=GetPackageName();
            FEngSetScript(package,FEHashUpper("RIGHT ARROW"),FE_KEY_PRESSED,true);
        }
        else if (object->NameHash==FE_GAME_ROOM_OPTION_BUTTON2)
        {
            FEngSetScript(GetPackageName(),FE_KEY_WORLD_MAP_PRIMARY,FE_KEY_POS2,true);
            m_optionList.ScrollNext();
            m_optionList.HighlightSelected();
            m_optionList.Update(true);
        }
    }
    else if (selected==2)
    {
        if (object->NameHash==FEHashUpper("MOUSE ARROW LEFT2"))
        {
            EditOption(0);
            const char* package=GetPackageName();
            FEngSetScript(package,FEHashUpper("LEFT ARROW"),FE_KEY_PRESSED,true);
        }
        else if (object->NameHash==FEHashUpper("MOUSE ARROW RIGHT2"))
        {
            EditOption(1);
            const char* package=GetPackageName();
            FEngSetScript(package,FEHashUpper("RIGHT ARROW"),FE_KEY_PRESSED,true);
        }
        else if (object->NameHash==FE_GAME_ROOM_OPTION_BUTTON1)
        {
            FEngSetScript(GetPackageName(),FE_KEY_WORLD_MAP_PRIMARY,FE_KEY_POS1,true);
            m_optionList.ScrollPrev();
            m_optionList.HighlightSelected();
            m_optionList.Update(true);
        }
    }
}

void OL_GameRoomCarSelect::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1 ,unsigned int param2 )
{
    switch (msg)
    {
    case FE_KEY_PAD_UP:
        FEngSetScript(GetPackageName(),FE_KEY_WORLD_MAP_PRIMARY,FE_KEY_POS1,true);
        m_optionList.ScrollPrev();
        m_optionList.HighlightSelected();
        m_optionList.Update(true);
        break;
    case FE_KEY_PAD_DOWN:
        FEngApplyScript(GetPackageName(),FE_KEY_WORLD_MAP_PRIMARY,FE_KEY_POS2,true);
        m_optionList.ScrollNext();
        m_optionList.HighlightSelected();
        m_optionList.Update(true);
        break;
    case FE_KEY_HANDLE_MOUSE_OBJECT: HandleMouseObjectPC(pobj); break;
    case FE_KEY_PAD_BACK:
        m_currentCarHandle=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0);
        BuildRideAndUpdate();

    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
    {
        unsigned int handle=m_currentCarHandle;
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(handle,0);
        cFEng::Get()->SendGameNotification(FE_GAME_ROOM_UPDATE_ROOM,g_GameRoomName,255);
        cFEng::Get()->QueuePackagePop(1);
        FEngApplyScript(g_GameRoomName,FE_GAME_ROOM_INFO_GROUP,FE_KEY_SHOW,true);
        break;
    }
    case FE_MSG_PAD_LEFT: EditOption(0); break;
    case FE_MSG_PAD_RIGHT: EditOption(1); break;
    }
}

extern "C" const char* TagFieldFind(const char* record, const char* name);
extern "C" int TagFieldGetNumber(const char* value, int defaultValue);

MenuScreen* CreateEditGameDetailsScreen(ScreenConstructorData* data)
{

    return CreateGameRoomComponent<EditGameDetails>(data);
}

void EditGameDetails::Setup()
{
    Scrollerina& options=m_optionList;
    char menuText[32] = "";
    for (int i = 0; i < 10; ++i)
    {
        ScrollerSlot* slot = ::new (__FILE__,__LINE__) ScrollerSlot;
        FEngSNPrintf(menuText, sizeof(menuText), "option_%d", i+1);
        slot->AddData(FEngLookupString(GetPackageName(), FEHashUpper(menuText)));
        options.AddSlot(slot);
    }
    for (int i = 0; i < 3; ++i)
    {
        SelectableMode* mode = ::new (__FILE__,__LINE__) SelectableMode(static_cast<GRace::Type>(i));
        switch (static_cast<int>(mode->m_type))
        {
        case 0:
            mode->m_textHash = FE_TEXT_SPRINT;
            mode->m_textureHash = FE_ICON_SPRINT;
            break;
        case 1:
            mode->m_textHash = FE_TEXT_CIRCUIT;
            mode->m_textureHash = FE_ICON_CIRCUIT;
            break;
        case 2:
            mode->m_textHash = FE_TEXT_DRAG;
            mode->m_textureHash = FE_ICON_DRAG;
            break;
        }
        m_modelist.AddTail(mode);
    }
    for (unsigned int i = 0; i < GRaceDatabase::Get().GetRaceCount(); ++i)
    {
        GRaceParameters* rp = GRaceDatabase::Get().GetRaceParameters(i);
        if (!UnlockSystem::IsTrackUnlocked(UNLOCK_ONLINE, rp->GetEventHash(), 0) ||
            !UnlockSystem::IsEventAvailable(rp->GetEventHash()))
            continue;
        if (rp->GetRaceType() == 1)
            m_CircuitTracks.AddTail(::new (__FILE__,__LINE__) SelectableTrack(rp, true, 0));
        else if (rp->GetRaceType() == 0)
            m_SprintTracks.AddTail(::new (__FILE__,__LINE__) SelectableTrack(rp, true, 0));
        else if (rp->GetRaceType() == 2)
            m_DragTracks.AddTail(::new (__FILE__,__LINE__) SelectableTrack(rp, true, 0));
    }

    const char* fields = LobbyGameSessions::Instance().GetMySession()->strParams;
    const unsigned int eventHash = TagFieldGetNumber(TagFieldFind(fields, "E"), 0);
    const unsigned char NumLaps = static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(fields, "L"), 0));
    const unsigned char MinPlayers = static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(fields, "M"), 0));
    GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromHash(eventHash);
    m_currentModePtr = m_modelist.GetHead();
    while (m_currentModePtr->m_type != parms->GetRaceType())
        m_currentModePtr = m_modelist.GetNextCircular(m_currentModePtr);

    const char* package=GetPackageName();
    FEngAssignTextureHash(FEngLookupImage(package, FE_GAME_ROOM_MODE_IMAGE), m_currentModePtr->m_textureHash);
    ScrollerDatum* datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(m_currentModePtr->m_textHash), 0);
    options.AddData(datum);
    options.Enable(datum);

    m_currentCircuitTrack = m_CircuitTracks.GetHead();
    m_currentSprintTrack = m_SprintTracks.GetHead();
    m_currentDragTrack = m_DragTracks.GetHead();
    m_currentSelectableTrack = 0;
    switch (static_cast<int>(parms->GetRaceType()))
    {
    case 0: m_currentSelectableTrack = m_currentSprintTrack; break;
    case 1: m_currentSelectableTrack = m_currentCircuitTrack; break;
    case 2: m_currentSelectableTrack = m_currentDragTrack; break;
    }
    while (m_currentSelectableTrack->pRaceParams->GetEventHash() != eventHash)
    {
        switch (static_cast<int>(parms->GetRaceType()))
        {
        case 0: m_currentSelectableTrack = m_SprintTracks.GetNextCircular(m_currentSelectableTrack); break;
        case 1: m_currentSelectableTrack = m_CircuitTracks.GetNextCircular(m_currentSelectableTrack); break;
        case 2: m_currentSelectableTrack = m_DragTracks.GetNextCircular(m_currentSelectableTrack); break;
        }
    }

    const unsigned int nameHash = CalcLanguageHash("TRACKNAME_", m_currentSelectableTrack->pRaceParams);
    FEngSNPrintf(menuText, sizeof(menuText), DoesStringExist(nameHash) ? GetLocalizedString(nameHash) :
        m_currentSelectableTrack->pRaceParams->GetEventID());
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(menuText, 0);
    options.AddData(datum);
    options.Enable(datum);

    mTempMinPlayers = MinPlayers;
    FEngSNPrintf(menuText, sizeof(menuText), "%d", mTempMinPlayers);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(menuText, 0);
    options.AddData(datum);
    options.Enable(datum);
    FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER3, FE_KEY_NORMAL, true);
    FEngSetScript(package, FE_GAME_ROOM_OPTION3, FE_KEY_NORMAL, true);

    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->RankedGame ?
        FE_KEY_COMMON_YES : FE_KEY_COMMON_NO), 0);
    options.AddData(datum);
    options.Disable(datum);
    FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER4, FE_KEY_GREY, true);
    FEngSetScript(package, FE_GAME_ROOM_OPTION4, FE_KEY_GREY, true);

    const bool metric = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    const char* units = GetLocalizedString(metric ? FE_KEY_HUD_KMS : FE_KEY_HUD_MILES);
    const double distance = static_cast<double>(m_currentSelectableTrack->pRaceParams->GetRaceLengthMeters()) *
                            (metric ? 0.001f : 0.00062137277564f);
    FEngSNPrintf(menuText, sizeof(menuText), "%$0.1f %s", distance, units);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(menuText, 0);
    options.AddData(datum);
    options.Disable(datum);
    FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER5, FE_KEY_GREY, true);
    FEngSetScript(package, FE_GAME_ROOM_OPTION5, FE_KEY_GREY, true);

    mTempNumLaps = NumLaps;
    FEngSNPrintf(menuText, sizeof(menuText), "%d", mTempNumLaps);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(parms->GetRaceType() == 1 ? menuText : GetLocalizedString(FE_TEXT_NA_UPPER), 0);
    options.AddData(datum);
    if (parms->GetRaceType() == 1 && !FEDatabase->GetOnlineSettings()->RankedGame)
    {
        options.Enable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER6, FE_KEY_NORMAL, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION6, FE_KEY_NORMAL, true);
    }
    else
    {
        options.Disable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER6, FE_KEY_GREY, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION6, FE_KEY_GREY, true);
    }

    mTempUseNOS = FEDatabase->GetOnlineSettings()->UseNOS;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->UseNOS ?
        FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF), 0);
    options.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        options.Disable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER7, FE_KEY_GREY, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION7, FE_KEY_GREY, true);
    }
    else
    {
        options.Enable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER7, FE_KEY_NORMAL, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION7, FE_KEY_NORMAL, true);
    }

    mTempPerformanceMatching = FEDatabase->GetOnlineSettings()->PerformanceMatching;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->PerformanceMatching ?
        FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF), 0);
    options.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        options.Disable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER8, FE_KEY_GREY, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION8, FE_KEY_GREY, true);
    }
    else
    {
        options.Enable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER8, FE_KEY_NORMAL, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION8, FE_KEY_NORMAL, true);
    }

    mTempCollisionDetection = FEDatabase->GetOnlineSettings()->CollisionDetection;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->CollisionDetection ?
        FE_KEY_COMMON_ON : FE_KEY_COMMON_OFF), 0);
    options.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        options.Disable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER9, FE_KEY_GREY, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION9, FE_KEY_GREY, true);
    }
    else
    {
        options.Enable(datum);
        FEngSetScript(package, FE_GAME_ROOM_OPTION_HEADER9, FE_KEY_NORMAL, true);
        FEngSetScript(package, FE_GAME_ROOM_OPTION9, FE_KEY_NORMAL, true);
    }
    FEngSetInvisible(FEngLookupObject(package, FE_GAME_ROOM_OPTION_HEADER10));
    FEngSetInvisible(FEngLookupObject(package, FE_KEY_OPTION10));
    options.HighlightSelected();
    options.Update(true);
}

void EditGameDetails::SetGameMode()
{
    FEDatabase->GetOnlineSettings()->RaceMode = m_currentModePtr->m_type;
    FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash = m_currentSelectableTrack->pRaceParams->GetEventHash();
    if (FEDatabase->GetOnlineSettings()->RankedGame && m_currentModePtr->m_type == 1)
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = 3;
    else
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = static_cast<unsigned char>(mTempNumLaps);
    FEDatabase->GetOnlineSettings()->MinOnlinePlayers = static_cast<unsigned char>(mTempMinPlayers);
    FEDatabase->GetOnlineSettings()->UseNOS = mTempUseNOS;
    FEDatabase->GetOnlineSettings()->PerformanceMatching = mTempPerformanceMatching;
    FEDatabase->GetOnlineSettings()->CollisionDetection = mTempCollisionDetection;
}

void EditGameDetails::FixUpOptionsForModeSwitch()
{
    switch (static_cast<int>(m_currentModePtr->m_type))
    {
    case 0: m_currentSelectableTrack = m_currentSprintTrack; break;
    case 1:
        m_currentSelectableTrack = m_currentCircuitTrack;
        if (FEDatabase->GetOnlineSettings()->RankedGame)
            mTempNumLaps = 3;
        break;
    case 2: m_currentSelectableTrack = m_currentDragTrack; break;
    }
    FEngSetTextureHash(GetPackageName(), FE_GAME_ROOM_MODE_IMAGE, m_currentModePtr->m_textureHash);
    char* label = m_optionList.GetSelectedDatum()->GetTopDatumModeString();
    bStrCpy(label, GetLocalizedString(m_currentModePtr->m_textHash));
    UpdateTrackDisplay();
}

void EditGameDetails::UpdateTrackDisplay()
{
    char trackText[64] = {};
    const unsigned int nameHash = CalcLanguageHash("TRACKNAME_", m_currentSelectableTrack->pRaceParams);
    FEngSNPrintf(trackText, sizeof(trackText), DoesStringExist(nameHash) ? GetLocalizedString(nameHash) :
        m_currentSelectableTrack->pRaceParams->GetEventID());
    bStrCpy(m_optionList.FindDatumInSlot(m_optionList.GetSlot(1))->GetTopDatumModeString(), trackText);

    const bool metric = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    const char* units = GetLocalizedString(metric ? FE_KEY_HUD_KMS : FE_KEY_HUD_MILES);
    const double distance = static_cast<double>(m_currentSelectableTrack->pRaceParams->GetRaceLengthMeters()) *
                            (metric ? 0.001f : 0.00062137277564f);
    FEngSNPrintf(trackText, sizeof(trackText), "%$0.1f %s", distance, units);
    bStrCpy(m_optionList.FindDatumInSlot(m_optionList.GetSlot(4))->GetTopDatumModeString(), trackText);
    ScrollerDatum* laps = m_optionList.FindDatumInSlot(m_optionList.GetSlot(5));
    if (m_currentModePtr->m_type == 1 && !FEDatabase->GetOnlineSettings()->RankedGame)
    {
        FEngSNPrintf(trackText, sizeof(trackText), "%d", mTempNumLaps);
        bStrCpy(laps->GetTopDatumModeString(), trackText);
        m_optionList.Enable(laps);
        FEngSetScript(GetPackageName(), FE_GAME_ROOM_OPTION_HEADER6, FE_KEY_NORMAL, true);
        FEngSetScript(GetPackageName(), FE_GAME_ROOM_OPTION6, FE_KEY_NORMAL, true);
    }
    else
    {
        bStrCpy(laps->GetTopDatumModeString(), GetLocalizedString(FE_TEXT_NA_UPPER));
        m_optionList.Disable(laps);
        FEngSetScript(GetPackageName(), FE_GAME_ROOM_OPTION_HEADER6, FE_KEY_GREY, true);
        FEngSetScript(GetPackageName(), FE_GAME_ROOM_OPTION6, FE_KEY_GREY, true);
    }
}

void EditGameDetails::ChangeSelectedItem(int direction)
{
    char itemText[32] = "";
    Scrollerina& options = m_optionList;
    switch (options.GetSelectedNodeIndex())
    {
    case 1:
        m_currentModePtr = direction ? m_modelist.GetNextCircular(m_currentModePtr) :
                                       m_modelist.GetPrevCircular(m_currentModePtr);
        FixUpOptionsForModeSwitch();
        break;
    case 2:
    {
        bTList<SelectableTrack>* tracks = 0;
        switch (static_cast<int>(m_currentModePtr->m_type))
        {
        case 0: tracks = &m_SprintTracks; break;
        case 1: tracks = &m_CircuitTracks; break;
        case 2: tracks = &m_DragTracks; break;
        }
        if (tracks)
            m_currentSelectableTrack = direction ? tracks->GetNextCircular(m_currentSelectableTrack) :
                                                   tracks->GetPrevCircular(m_currentSelectableTrack);
        UpdateTrackDisplay();
        break;
    }
    case 3:
    {
        if (direction)
        {
            if (++mTempMinPlayers > cOnlineSettings::MaxOnlinePlayers)
                mTempMinPlayers = 2;
        }
        else if (--mTempMinPlayers < 2)
            mTempMinPlayers = cOnlineSettings::MaxOnlinePlayers;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(2));
        FEngSNPrintf(itemText, sizeof(itemText), "%d", mTempMinPlayers);
        bStrCpy(datum->GetTopDatumModeString(), itemText);
        break;
    }
    case 6:
    {
        if (direction)
        {
            if (++mTempNumLaps > 8)
                mTempNumLaps = 1;
        }
        else if (--mTempNumLaps < 1)
            mTempNumLaps = 8;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(5));
        FEngSNPrintf(itemText, sizeof(itemText), "%d", mTempNumLaps);
        bStrCpy(datum->GetTopDatumModeString(), itemText);
        break;
    }
    case 7:
    {
        mTempUseNOS = !mTempUseNOS;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(6));
        if (mTempUseNOS)
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_ON));
        else
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_OFF));
        break;
    }
    case 4:
    {
        cOnlineSettings* settings = FEDatabase->GetOnlineSettings();
        const int ranked = !settings->RankedGame;
        settings->RankedGame = ranked != 0;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(3));
        if (ranked)
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_YES));
        else
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_NO));
        break;
    }
    case 8:
    {
        mTempPerformanceMatching = !mTempPerformanceMatching;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(7));
        if (mTempPerformanceMatching)
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_ON));
        else
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_OFF));
        break;
    }
    case 9:
    {
        mTempCollisionDetection = !mTempCollisionDetection;
        ScrollerDatum* datum = options.FindDatumInSlot(options.GetSlot(8));
        if (mTempCollisionDetection)
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_ON));
        else
            bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(FE_KEY_COMMON_OFF));
        break;
    }
    }
    options.Update(true);
}

int EditGameDetails::HandleMouseOptionPC(unsigned int nameHash)
{
    Scrollerina& options = m_optionList;
    const int current = static_cast<int>(options.GetSelectedNodeIndex());
    char name[32] = "";
    FEngSNPrintf(name, sizeof(name), "MOUSE ARROW LEFT%d", current);
    const char* package = GetPackageName();
    FEObject* arrow = FEngResolvePackageObject(package, FEHashUpper(name));
    if (arrow && arrow->NameHash == nameHash)
    {
        package = GetPackageName();
        FEngApplyScript(package, FEHashUpper("LEFT ARROW"), FEHashUpper("PRESSED"), true);
        cFEng::Get()->SendGameNotification(FE_MSG_PAD_LEFT, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
    }
    FEngSNPrintf(name, sizeof(name), "MOUSE ARROW RIGHT%d", current);
    package = GetPackageName();
    arrow = FEngResolvePackageObject(package, FEHashUpper(name));
    if (arrow && arrow->NameHash == nameHash)
    {
        package = GetPackageName();
        FEngApplyScript(package, FEHashUpper("RIGHT ARROW"), FEHashUpper("PRESSED"), true);
        cFEng::Get()->SendGameNotification(FE_MSG_PAD_RIGHT, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
    }
    static const unsigned int optionHashes[] = {
        FE_GAME_ROOM_OPTION_BUTTON1, FE_GAME_ROOM_OPTION_BUTTON2, FE_GAME_ROOM_OPTION_BUTTON3, FE_GAME_ROOM_OPTION_BUTTON6, FE_GAME_ROOM_OPTION_BUTTON7,
        FE_GAME_ROOM_OPTION_BUTTON8, FE_GAME_ROOM_OPTION_BUTTON9, FE_GAME_ROOM_OPTION_BUTTON10, 12u, 15u
    };
    for (int i = 0; i < 10; ++i)
        if (nameHash == optionHashes[i])
            return i > 2 && m_currentModePtr->m_type != 1 ? i - 1 : i;
    return -1;
}

void EditGameDetails::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FE_KEY_INIT_COMPLETE:
        m_optionList.HighlightSelected();
        break;
    case FE_MSG_PAD_ACCEPT:
    case FE_KEY_BUTTON_PRESSED:
        SetGameMode();
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName, FE_GAME_ROOM_INFO_GROUP, FE_KEY_SHOW, true);
        break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName, FE_GAME_ROOM_INFO_GROUP, FE_KEY_SHOW, true);
        break;
    case FE_KEY_PAD_UP:
        m_optionList.ScrollPrev();
        UpdateEditPosition();
        break;
    case FE_KEY_PAD_DOWN:
        m_optionList.ScrollNext();
        UpdateEditPosition();
        break;
    case FE_KEY_HANDLE_MOUSE_OBJECT:
    {
        const int index = HandleMouseOptionPC(object->NameHash);
        if (index >= 0 && index < 10)
        {
            m_optionList.UnHighlightSelected();
            m_optionList.SetSelectedDatum(static_cast<unsigned int>(index));
            UpdateEditPosition();
        }
        break;
    }
    case FE_MSG_PAD_LEFT: ChangeSelectedItem(0); break;
    case FE_MSG_PAD_RIGHT: ChangeSelectedItem(1); break;
    }
}
