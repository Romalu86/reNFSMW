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
bool DoesStringExist(unsigned int);
char* GetLocalizedString(unsigned int);



static_assert(sizeof(OL_GameRoomCarSelect)==464,"Original class native allocation extent");

// PC00561C50. Unwritten scalar fields intentionally retain their initial state.
OL_GameRoomCarSelect::OL_GameRoomCarSelect(ScreenConstructorData* sd)
    : MenuScreen(sd),CarsList(),
      m_optionList(GetPackageName(),0,0,true,true,false,true),
      AccelerationSlider(),TopSpeedSlider(),HandlingSlider()
{
    LobbyGameSessions::Instance().StartSessionChanges();
    m_stable=FEDatabase->GetPlayerCarStable(0);
    Setup();
}

// PC0054B230. Original member destructors then release sliders, scroller and cars.
OL_GameRoomCarSelect::~OL_GameRoomCarSelect()
{
    cFEng::Get()->SendGameNotification(0xD9656BECu,g_GameRoomName,0xFFu);
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
        LobbyGameSessions::Instance().FinishSessionChanges();
}

// Original authored boundary wholly inlined in BuildCarList.
void OL_GameRoomCarSelect::ClearCarList()
{
    CarsList.DeleteAllElements();
}

// PC005231A0. The native loop deliberately has no empty-list precheck.
bool OL_GameRoomCarSelect::LookupCurrentList(int carHandle)
{
    pCurrentNode=CarsList.GetHead();
    m_index=0;
    do
    {
        if (pCurrentNode->mHandle==static_cast<unsigned int>(carHandle)) return true;
        ++m_index;
        pCurrentNode=CarsList.GetNextCircular(pCurrentNode);
    } while (pCurrentNode!=CarsList.GetHead());
    return false;
}

// Original authored boundaries wholly inlined in EditOption.
void OL_GameRoomCarSelect::FilterNext()
{
    unsigned int filter=m_filter&0xFFFFu;
    if (filter==8u) filter=1u;
    else filter<<=1;
    m_filter=filter;
    BuildCarList();
}

void OL_GameRoomCarSelect::FilterPrev()
{
    unsigned int filter=m_filter&0xFFFFu;
    if (filter==1u) filter=8u;
    else filter>>=1;
    m_filter=filter;
    BuildCarList();
}

// PC00523880. Keep the three separate name queries and the destination snapshot.
void OL_GameRoomCarSelect::UpdateCarChoiceDisplay()
{
    ScrollerDatum* datum=m_optionList.FindDatumInSlot(m_optionList.GetSlot(1));
    FECarRecord* fe_car=m_stable->GetCarRecordByHandle(m_currentCarHandle);
    char* string;
    if (fe_car->GetNameHash()!=0x9BB9CCC3u && DoesStringExist(fe_car->GetNameHash()))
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

// PC00523AF0. The two display methods retain their original named boundaries.
void OL_GameRoomCarSelect::BuildRideAndUpdate()
{
    RideInfo ride;
    m_stable->BuildRideForPlayer(m_currentCarHandle,0,&ride);
    CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
    UpdateCarChoiceDisplay();
    UpdateCarListName();
    m_optionList.Update(true);
}

// PC005566E0. Both filters retry until a nonempty list; no extra escape is added.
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
    FEPrintf(GetPackageName(),0x6F25A248u,"%d",m_index+1);
    FEPrintf(GetPackageName(),0xB2037BDCu,"%d",m_total);
}

// PC00563B90. Original debug scalar overload and complete native464-byte type.
MenuScreen* CreateGameRoomCarSelectScreen(ScreenConstructorData* sd)
{
    return ::new ("OL_GameRoomCarSelect", 0) OL_GameRoomCarSelect(sd);
}

// PC0054B330. The constructor writes only the fully proved named prefix.
EditGameDetails::EditGameDetails(ScreenConstructorData* sd)
    : MenuScreen(sd),m_optionList(GetPackageName(),0,0,true,true,false,true),
      m_modelist(),m_CircuitTracks(),m_SprintTracks(),m_DragTracks()
{
    LobbyGameSessions::Instance().StartSessionChanges();
    Setup();
}

// PC0054B3E0. The repeated singleton query and subsequent member cleanup are native.
EditGameDetails::~EditGameDetails()
{
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
    {
        LobbyGameSessions::Instance().FinishSessionChanges();
        LobbyGameSessions::Instance().SettingsHaveChanged();
    }
}

// PC0053C7D0. Capture the package before computing the new script hash.
void EditGameDetails::UpdateEditPosition()
{
    char buf[32]={0};
    m_optionList.HighlightSelected();
    unsigned int selected=m_optionList.GetSelectedDatumIndex();
    FEngSNPrintf(buf,sizeof(buf),"POS%d",selected);
    const char* currentPackageName=GetPackageName();
    FEngApplyScript(currentPackageName,0xA808E057u,FEHashUpper(buf),true);
    m_optionList.Update(true);
}

#include "../../../careers/UnlockSystem.hpp"
#include "../../../database/RaceDB.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
#include <new>
#include <utility>
extern int gQRSortPlayer;
int SortCarsByUnlock(SelectableCar*,SelectableCar*);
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
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};

void FEngInitCarPerformanceSlidersPC(const char*,TwoStageSlider*,TwoStageSlider*,TwoStageSlider*);
void FEngUpdateCarPerformanceSlidersPC(const char*,TwoStageSlider*,TwoStageSlider*,TwoStageSlider*,Physics::Info::Performance);

OnlineGameRoomPlayerDetailsScreen::OnlineGameRoomPlayerDetailsScreen(ScreenConstructorData* data)
    : MenuScreen(data),options_(GetPackageName(),0,0,true,true,false,true),
      scrollBar_(GetPackageName(),"ScrollBar",true,false,false),closing_(false)
{
    LobbyGameSessions::Instance().StartSessionChanges();
    Setup();
    bStrCpy(playerName_,UIOLGameRoom::mSelectedPlayerDatum->name);
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x444969FDu));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x444969FEu));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x3FBB7A4Eu));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x688A1551u));
}

OnlineGameRoomPlayerDetailsScreen::~OnlineGameRoomPlayerDetailsScreen()
{
    if(TheOnlineManager.GetState()!=OLS_DISCONNECTED)
        LobbyGameSessions::Instance().FinishSessionChanges();
    cFEng::Get()->QueueGameMessage(0xD9656BECu,g_GameRoomName,255);
    options_.DeleteScrollerData();
}

void OnlineGameRoomPlayerDetailsScreen::Setup()
{
    FEngInitCarPerformanceSlidersPC(GetPackageName(),&topSpeed_,&acceleration_,&handling_);
    Physics::Info::Performance performance=UIOLGameRoom::mSelectedPlayerDatum->carPerformance;
    FEngUpdateCarPerformanceSlidersPC(GetPackageName(),&topSpeed_,&acceleration_,&handling_,performance);
    unsigned int nameHash=UIOLGameRoom::mSelectedPlayerDatum->carNameHash;
    FEngSetLanguageHash(GetPackageName(),0xB2756356u,nameHash);
    const char* name=UIOLGameRoom::mSelectedPlayerDatum->name;
    FEPrintf(GetPackageName(),static_cast<int>(0xEB406FECu),name);
    const unsigned int points=UIOLGameRoom::mSelectedPlayerDatum->points;
    FEPrintf(GetPackageName(),0x03B32A3E,"%d",points);
    const bool matching=FEDatabase->GetOnlineSettings()->PerformanceMatching;
    FEngSetScript(GetPackageName(),0x3755E286u,matching?0x001CA7C0u:0x0016A259u,true);
    for(unsigned int i=0;i<3;++i)
    {
        static_assert(sizeof(ScrollerSlot)==44,"Game room option slot");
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
        static_assert(sizeof(GameRoomActionDatum)==28,"Game room action datum");
        GameRoomActionDatum* datum=CreateGameRoomComponent<GameRoomActionDatum>();
        datum->AddData(GetLocalizedString(0x69B36B15u),0);
        datum->message=0xC3DAD747u;
        options_.AddData(datum);
        options_.Enable(datum);
        emptyFrom=2;
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(),0x06745352u));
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

void OnlineGameRoomPlayerDetailsScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(!closing_ && bStrCmp(playerName_,UIOLGameRoom::mSelectedPlayerDatum->name)!=0)
    {
        cFEng::Get()->QueuePackageMessage(0x911AB364u,GetPackageName(),0);
        closing_=true;
    }
    switch(message)
    {
    case 0x72619778u:
        if(!closing_)
        {
            options_.ScrollNext();
            options_.HighlightSelected();
        }
        break;
    case 0x0C407210u:
    case 0x406415E3u:
        if(!closing_)
        {
            GameRoomActionDatum* selected=static_cast<GameRoomActionDatum*>(options_.GetSelectedDatum());
            if(selected) cFEng::Get()->QueueGameMessage(selected->message,g_GameRoomName,255);
            cFEng::Get()->QueuePackagePop(1);
            FEngSetScript(g_GameRoomName,0x5D974277u,0x001CA7C0u,true);
            cFEng::Get()->QueueGameMessage(0x53409360u,g_GameRoomName,255);
        }
        break;
    case 0x911AB364u:
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName,0x5D974277u,0x001CA7C0u,true);
        cFEng::Get()->QueueGameMessage(0x53409360u,g_GameRoomName,255);
        break;
    case 0x9803F6E2u:
        {
            char objectName[32]={};
            options_.UpdateMousePC();
            const unsigned int index=options_.GetSelectedNodeIndex();
            FEngSNPrintf(objectName,32,"Host_High_Light_%d",index);
            const char* package=GetPackageName();
            if(FEngIsPrimaryPressedOverObjectPC(FEngFindObject(package,FEHashUpper(objectName))))
                cFEng::Get()->QueueGameMessage(0x0C407210u,GetPackageName(),255);
        }
        break;
    case 0x911C0A4Bu:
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
    static_assert(sizeof(OnlineGameRoomPlayerDetailsScreen)==540,"Player detail screen fields");
    return CreateGameRoomComponent<OnlineGameRoomPlayerDetailsScreen>(data);
}

// R25 provisional free PC boundaries; package is retained even when unused.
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

// Native005231F0. PC-only allocation sites retain the actual plain array
// allocation call and the complete named constructor inline boundary. No
// original debug allocation arguments or missing scalar overload are inferred.
void OL_GameRoomCarSelect::BuildBonusCarListPC()
{
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00136253u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00136253u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00136252u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00136252u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00136251u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00136251u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00136250u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00136250u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x0013624Fu,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x0013624Fu,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x0013624Eu,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x0013624Eu,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009666u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009666u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009665u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009665u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009664u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009664u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009663u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009663u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009662u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009662u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009661u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009661u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x00009660u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x00009660u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x0000965Fu,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x0000965Fu,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x03A94520u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x03A94520u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0xCB6AAF2Fu,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0xCB6AAF2Fu,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x2CF370F0u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x2CF370F0u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x2CF385B2u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x2CF385B2u,false):0;
            CarsList.AddTail(node);
        }
    if (UnlockSystem::IsCarUnlocked(UNLOCK_QUICK_RACE,0x34498EB2u,0)) {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x34498EB2u,false):0;
            CarsList.AddTail(node);
        }
    if (GetIsCollectorsEdition())
    {
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x634D1BD2u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0xE1075862u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x02D642B8u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x03D3401Au,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x03D8A6D1u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x54653C71u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0xE115EAD0u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x54655133u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x582F21D9u,false):0;
            CarsList.AddTail(node);
        }
        {
            void* memory=::operator new[](sizeof(SelectableCar));
            SelectableCar* node=memory?::new (memory) SelectableCar(0x363A1FEAu,false):0;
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
        m_filter|=0xF0000u;
        for (int index=0;index<200;++index)
        {
            FECarRecord* car=m_stable->GetCarByIndex(index);
            if (!car->IsValid() || !car->MatchesFilter(static_cast<int>(m_filter))) continue;
            unsigned int handle=car->Handle;
            bool bCarUnLocked=UnlockSystem::IsCarUnlocked(static_cast<eUnlockFilters>(7),handle,0);
            if (bCarUnLocked)
                CarsList.AddTail(::new (__FILE__,__LINE__) SelectableCar(car->Handle,false));
        }
    }
    m_total=CarsList.TraversebList(0);
    if (!CarsList.IsEmpty())
    {
        switch (m_filter&0xFFFFu)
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
    switch (m_filter&0xFFFFu)
    {
    case 1: language_hash=0xD9D6B954u; break;
    case 2: language_hash=0xEE053562u; break;
    case 4: language_hash=0x2414DE28u; break;
    case 8: language_hash=0xD8A058F7u; break;
    case 16: language_hash=0x0D8500C3u; break;
    case 32: language_hash=0x3EC63978u; break;
    default: language_hash=0; break;
    }
    ScrollerDatum* datum=m_optionList.FindDatumInSlot(m_optionList.GetSlot(0));
    bStrCpy(datum->Strings.GetHead()->String,GetLocalizedString(language_hash));
    Physics::Info::Performance performance;
    FECarRecord* car=m_stable->GetCarRecordByHandle(m_currentCarHandle);
    Attrib::Gen::pvehicle vehicle(car->VehicleKey,0,0);
    if (car->Customization!=0xFF)
        m_stable->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(vehicle);
    Physics::Info::EstimatePerformance(vehicle,performance);
    FEngUpdateCarPerformanceSlidersPC(GetPackageName(),&TopSpeedSlider,&AccelerationSlider,&HandlingSlider,performance);
}

void OL_GameRoomCarSelect::Setup()
{
    FEngInitCarPerformanceSlidersPC(GetPackageName(),&TopSpeedSlider,&AccelerationSlider,&HandlingSlider);
    ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
    slot->AddData(FEngResolvePackageString(GetPackageName(),0x4B4E3888));
    m_optionList.AddSlot(slot);
    slot=::new (__FILE__,__LINE__) ScrollerSlot;
    slot->AddData(FEngResolvePackageString(GetPackageName(),0x4B4E3889));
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
    FEPrintf(GetPackageName(),0x6F25A248,"%d",m_index+1);
    FEPrintf(GetPackageName(),static_cast<int>(0xB2037BDCu),"%d",m_total);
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
            FEngApplyScript(package,FEHashUpper("LEFT ARROW"),0xE647B375u,true);
        }
        else if (object->NameHash==FEHashUpper("MOUSE ARROW RIGHT1"))
        {
            EditOption(1);
            const char* package=GetPackageName();
            FEngSetScript(package,FEHashUpper("RIGHT ARROW"),0xE647B375u,true);
        }
        else if (object->NameHash==0xD9DF8591u)
        {
            FEngSetScript(GetPackageName(),0xA808E057u,0x1B20C3u,true);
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
            FEngSetScript(package,FEHashUpper("LEFT ARROW"),0xE647B375u,true);
        }
        else if (object->NameHash==FEHashUpper("MOUSE ARROW RIGHT2"))
        {
            EditOption(1);
            const char* package=GetPackageName();
            FEngSetScript(package,FEHashUpper("RIGHT ARROW"),0xE647B375u,true);
        }
        else if (object->NameHash==0xD9DF8590u)
        {
            FEngSetScript(GetPackageName(),0xA808E057u,0x1B20C2u,true);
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
    case 0x72619778u:
        FEngSetScript(GetPackageName(),0xA808E057u,0x1B20C2u,true);
        m_optionList.ScrollPrev();
        m_optionList.HighlightSelected();
        m_optionList.Update(true);
        break;
    case 0x911C0A4Bu:
        FEngApplyScript(GetPackageName(),0xA808E057u,0x1B20C3u,true);
        m_optionList.ScrollNext();
        m_optionList.HighlightSelected();
        m_optionList.Update(true);
        break;
    case 0x7EABCA56u: HandleMouseObjectPC(pobj); break;
    case 0x911AB364u:
        m_currentCarHandle=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0);
        BuildRideAndUpdate();
        
    case 0x0C407210u:
    case 0x406415E3u:
    {
        unsigned int handle=m_currentCarHandle;
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(handle,0);
        cFEng::Get()->SendGameNotification(0xD9656BECu,g_GameRoomName,255);
        cFEng::Get()->QueuePackagePop(1);
        FEngApplyScript(g_GameRoomName,0x5D974277u,0x1CA7C0u,true);
        break;
    }
    case 0x9120409Eu: EditOption(0); break;
    case 0xB5971BF1u: EditOption(1); break;
    }
}

extern "C" const char* TagFieldFind(const char*, const char*);
extern "C" int TagFieldGetNumber(const char*, int);

MenuScreen* CreateEditGameDetailsScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(EditGameDetails) == 0x120, "Game details screen");
    return CreateGameRoomComponent<EditGameDetails>(data);
}

void EditGameDetails::Setup()
{
    char buf[32] = {};
    for (int i = 1; i <= 10; ++i)
    {
        ScrollerSlot* slot = CreateGameRoomComponent<ScrollerSlot>();
        FEngSNPrintf(buf, sizeof(buf), "option_%d", i);
        slot->AddData(FEngFindString(GetPackageName(), FEHashUpper(buf)));
        m_optionList.AddSlot(slot);
    }
    for (int i = 0; i < 3; ++i)
    {
        SelectableMode* mode = CreateGameRoomComponent<SelectableMode>(static_cast<GRace::Type>(i));
        switch (static_cast<int>(mode->m_type))
        {
        case 0:
            mode->m_textHash = 0xB94FD70Eu;
            mode->m_textureHash = 0x2521E5EBu;
            break;
        case 1:
            mode->m_textHash = 0x034FA2C1u;
            mode->m_textureHash = 0xE9638D3Eu;
            break;
        case 2:
            mode->m_textHash = 0x6F547E4Cu;
            mode->m_textureHash = 0xAAAB31E9u;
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
            m_CircuitTracks.AddTail(CreateGameRoomComponent<SelectableTrack>(rp, true, 0));
        else if (rp->GetRaceType() == 0)
            m_SprintTracks.AddTail(CreateGameRoomComponent<SelectableTrack>(rp, true, 0));
        else if (rp->GetRaceType() == 2)
            m_DragTracks.AddTail(CreateGameRoomComponent<SelectableTrack>(rp, true, 0));
    }

    const char* fields = LobbyGameSessions::Instance().GetMySession()->strParams;
    const unsigned int eventHash = TagFieldGetNumber(TagFieldFind(fields, "E"), 0);
    const unsigned char NumLaps = static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(fields, "L"), 0));
    const unsigned char MinPlayers = static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(fields, "M"), 0));
    GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromHash(eventHash);
    m_currentModePtr = m_modelist.GetHead();
    while (m_currentModePtr->m_type != parms->GetRaceType())
        m_currentModePtr = m_modelist.GetNextCircular(m_currentModePtr);

    FEngSetTextureHash(GetPackageName(), 0xCEB82625u, m_currentModePtr->m_textureHash);
    ScrollerDatum* datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(m_currentModePtr->m_textHash), 0);
    m_optionList.AddData(datum);
    m_optionList.Enable(datum);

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
    FEngSNPrintf(buf, sizeof(buf), DoesStringExist(nameHash) ? GetLocalizedString(nameHash) :
        m_currentSelectableTrack->pRaceParams->GetEventID());
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(buf, 0);
    m_optionList.AddData(datum);
    m_optionList.Enable(datum);

    mTempMinPlayers = MinPlayers;
    FEngSNPrintf(buf, sizeof(buf), "%d", mTempMinPlayers);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(buf, 0);
    m_optionList.AddData(datum);
    m_optionList.Enable(datum);
    FEngSetScript(GetPackageName(), 0x4709E252u, 0x6EBBFB68u, true);
    FEngSetScript(GetPackageName(), 0x4B4E388Au, 0x6EBBFB68u, true);

    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->RankedGame ?
        0x70E01038u : 0x417B25E4u), 0);
    m_optionList.AddData(datum);
    m_optionList.Disable(datum);
    FEngSetScript(GetPackageName(), 0x4709E253u, 0x00163C76u, true);
    FEngSetScript(GetPackageName(), 0x4B4E388Bu, 0x00163C76u, true);

    const bool metric = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    const char* units = GetLocalizedString(metric ? 0x8569A26Au : 0x867DCFD9u);
    const double distance = static_cast<double>(m_currentSelectableTrack->pRaceParams->GetRaceLengthMeters()) *
                            (metric ? 0.001f : 0.00062137f);
    FEngSNPrintf(buf, sizeof(buf), "%$0.1f %s", distance, units);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(buf, 0);
    m_optionList.AddData(datum);
    m_optionList.Disable(datum);
    FEngSetScript(GetPackageName(), 0x4709E254u, 0x00163C76u, true);
    FEngSetScript(GetPackageName(), 0x4B4E388Cu, 0x00163C76u, true);

    mTempNumLaps = NumLaps;
    FEngSNPrintf(buf, sizeof(buf), "%d", mTempNumLaps);
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(parms->GetRaceType() == 1 ? buf : GetLocalizedString(0x7F2F7AD6u), 0);
    m_optionList.AddData(datum);
    if (parms->GetRaceType() == 1 && !FEDatabase->GetOnlineSettings()->RankedGame)
    {
        m_optionList.Enable(datum);
        FEngSetScript(GetPackageName(), 0x4709E255u, 0x6EBBFB68u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Du, 0x6EBBFB68u, true);
    }
    else
    {
        m_optionList.Disable(datum);
        FEngSetScript(GetPackageName(), 0x4709E255u, 0x00163C76u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Du, 0x00163C76u, true);
    }

    mTempUseNOS = FEDatabase->GetOnlineSettings()->UseNOS;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->UseNOS ?
        0x417B2604u : 0x70DFE5C2u), 0);
    m_optionList.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        m_optionList.Disable(datum);
        FEngSetScript(GetPackageName(), 0x4709E256u, 0x00163C76u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Eu, 0x00163C76u, true);
    }
    else
    {
        m_optionList.Enable(datum);
        FEngSetScript(GetPackageName(), 0x4709E256u, 0x6EBBFB68u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Eu, 0x6EBBFB68u, true);
    }

    mTempPerformanceMatching = FEDatabase->GetOnlineSettings()->PerformanceMatching;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->PerformanceMatching ?
        0x417B2604u : 0x70DFE5C2u), 0);
    m_optionList.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        m_optionList.Disable(datum);
        FEngSetScript(GetPackageName(), 0x4709E257u, 0x00163C76u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Fu, 0x00163C76u, true);
    }
    else
    {
        m_optionList.Enable(datum);
        FEngSetScript(GetPackageName(), 0x4709E257u, 0x6EBBFB68u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Fu, 0x6EBBFB68u, true);
    }

    mTempCollisionDetection = FEDatabase->GetOnlineSettings()->CollisionDetection;
    datum = CreateGameRoomComponent<ScrollerDatum>();
    datum->AddData(GetLocalizedString(FEDatabase->GetOnlineSettings()->CollisionDetection ?
        0x417B2604u : 0x70DFE5C2u), 0);
    m_optionList.AddData(datum);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        m_optionList.Disable(datum);
        FEngSetScript(GetPackageName(), 0x4709E258u, 0x00163C76u, true);
        FEngSetScript(GetPackageName(), 0x4B4E3890u, 0x00163C76u, true);
    }
    else
    {
        m_optionList.Enable(datum);
        FEngSetScript(GetPackageName(), 0x4709E258u, 0x6EBBFB68u, true);
        FEngSetScript(GetPackageName(), 0x4B4E3890u, 0x6EBBFB68u, true);
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(), 0x28462C80u));
    FEngSetInvisible(FEngFindObject(GetPackageName(), 0xB51549B8u));
    m_optionList.HighlightSelected();
    m_optionList.Update(true);
}

void EditGameDetails::SetGameMode()
{
    FEDatabase->GetOnlineSettings()->RaceMode = m_currentModePtr->m_type;
    FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash = m_currentSelectableTrack->pRaceParams->GetEventHash();
    cOnlineSettings* settings = FEDatabase->GetOnlineSettings();
    settings->GetRaceSettings()->NumLaps = static_cast<unsigned char>(
        settings->RankedGame && m_currentModePtr->m_type == 1 ? 3 : mTempNumLaps);
    settings->MinOnlinePlayers = static_cast<unsigned char>(mTempMinPlayers);
    settings->UseNOS = mTempUseNOS;
    settings->PerformanceMatching = mTempPerformanceMatching;
    settings->CollisionDetection = mTempCollisionDetection;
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
    FEngSetTextureHash(GetPackageName(), 0xCEB82625u, m_currentModePtr->m_textureHash);
    char* label = m_optionList.GetSelectedDatum()->GetTopDatumModeString();
    bStrCpy(label, GetLocalizedString(m_currentModePtr->m_textHash));
    UpdateTrackDisplay();
}

void EditGameDetails::UpdateTrackDisplay()
{
    char buf[64] = {};
    const unsigned int nameHash = CalcLanguageHash("TRACKNAME_", m_currentSelectableTrack->pRaceParams);
    FEngSNPrintf(buf, sizeof(buf), DoesStringExist(nameHash) ? GetLocalizedString(nameHash) :
        m_currentSelectableTrack->pRaceParams->GetEventID());
    bStrCpy(m_optionList.FindDatumInSlot(m_optionList.GetSlot(1))->GetTopDatumModeString(), buf);

    const bool metric = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    const char* units = GetLocalizedString(metric ? 0x8569A26Au : 0x867DCFD9u);
    const double distance = static_cast<double>(m_currentSelectableTrack->pRaceParams->GetRaceLengthMeters()) *
                            (metric ? 0.001f : 0.00062137f);
    FEngSNPrintf(buf, sizeof(buf), "%$0.1f %s", distance, units);
    bStrCpy(m_optionList.FindDatumInSlot(m_optionList.GetSlot(4))->GetTopDatumModeString(), buf);
    ScrollerDatum* laps = m_optionList.FindDatumInSlot(m_optionList.GetSlot(5));
    if (m_currentModePtr->m_type == 1 && !FEDatabase->GetOnlineSettings()->RankedGame)
    {
        FEngSNPrintf(buf, sizeof(buf), "%d", mTempNumLaps);
        bStrCpy(laps->GetTopDatumModeString(), buf);
        m_optionList.Enable(laps);
        FEngSetScript(GetPackageName(), 0x4709E255u, 0x6EBBFB68u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Du, 0x6EBBFB68u, true);
    }
    else
    {
        bStrCpy(laps->GetTopDatumModeString(), GetLocalizedString(0x7F2F7AD6u));
        m_optionList.Disable(laps);
        FEngSetScript(GetPackageName(), 0x4709E255u, 0x00163C76u, true);
        FEngSetScript(GetPackageName(), 0x4B4E388Du, 0x00163C76u, true);
    }
}

void EditGameDetails::ChangeSelectedItem(int direction)
{
    char buf[32] = {};
    const unsigned int selected = m_optionList.GetSelectedNodeIndex();
    switch (selected)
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
        ScrollerDatum* datum = m_optionList.FindDatumInSlot(m_optionList.GetSlot(2));
        FEngSNPrintf(buf, sizeof(buf), "%d", mTempMinPlayers);
        bStrCpy(datum->GetTopDatumModeString(), buf);
        break;
    }
    case 4:
    {
        cOnlineSettings* settings = FEDatabase->GetOnlineSettings();
        const bool ranked = !settings->RankedGame;
        settings->RankedGame = ranked;
        ScrollerDatum* datum = m_optionList.FindDatumInSlot(m_optionList.GetSlot(3));
        bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(ranked ? 0x70E01038u : 0x417B25E4u));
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
        ScrollerDatum* datum = m_optionList.FindDatumInSlot(m_optionList.GetSlot(5));
        FEngSNPrintf(buf, sizeof(buf), "%d", mTempNumLaps);
        bStrCpy(datum->GetTopDatumModeString(), buf);
        break;
    }
    case 7:
    case 8:
    case 9:
    {
        const unsigned int index = selected - 1;
        bool& option = index == 6 ? mTempUseNOS : index == 7 ? mTempPerformanceMatching : mTempCollisionDetection;
        option = !option;
        ScrollerDatum* datum = m_optionList.FindDatumInSlot(m_optionList.GetSlot(index));
        bStrCpy(datum->GetTopDatumModeString(), GetLocalizedString(option ? 0x417B2604u : 0x70DFE5C2u));
        break;
    }
    }
    m_optionList.Update(true);
}

int EditGameDetails::HandleMouseOptionPC(unsigned int nameHash)
{
    const unsigned int current = m_optionList.GetSelectedNodeIndex();
    char name[32] = {};
    FEngSNPrintf(name, sizeof(name), "MOUSE ARROW LEFT%d", current);
    FEObject* arrow = FEngFindObject(GetPackageName(), FEHashUpper(name));
    if (arrow && arrow->NameHash == nameHash)
    {
        FEngSetScript(GetPackageName(), FEHashUpper("LEFT ARROW"), FEHashUpper("PRESSED"), true);
        cFEng::Get()->QueueGameMessage(0x9120409Eu, GetPackageName(), 0xFFu);
    }
    FEngSNPrintf(name, sizeof(name), "MOUSE ARROW RIGHT%d", current);
    arrow = FEngFindObject(GetPackageName(), FEHashUpper(name));
    if (arrow && arrow->NameHash == nameHash)
    {
        FEngSetScript(GetPackageName(), FEHashUpper("RIGHT ARROW"), FEHashUpper("PRESSED"), true);
        cFEng::Get()->QueueGameMessage(0xB5971BF1u, GetPackageName(), 0xFFu);
    }
    static const unsigned int optionHashes[] = {
        0xD9DF8590u, 0xD9DF8591u, 0xD9DF8592u, 0xD9DF8595u, 0xD9DF8596u,
        0xD9DF8597u, 0xD9DF8598u, 0x15D037C0u, 12u, 15u
    };
    for (int i = 0; i < 10; ++i)
        if (optionHashes[i] == nameHash)
            return i > 2 && m_currentModePtr->m_type != 1 ? i - 1 : i;
    return -1;
}

void EditGameDetails::NotificationMessage(unsigned int message, FEObject* object, unsigned int, unsigned int)
{
    switch (message)
    {
    case 0x35F8620Bu:
        m_optionList.HighlightSelected();
        break;
    case 0x406415E3u:
    case 0x0C407210u:
        SetGameMode();
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName, 0x5D974277u, 0x001CA7C0u, true);
        break;
    case 0x911AB364u:
        cFEng::Get()->QueuePackagePop(1);
        FEngSetScript(g_GameRoomName, 0x5D974277u, 0x001CA7C0u, true);
        break;
    case 0x72619778u:
        m_optionList.ScrollPrev();
        UpdateEditPosition();
        break;
    case 0x911C0A4Bu:
        m_optionList.ScrollNext();
        UpdateEditPosition();
        break;
    case 0x7EABCA56u:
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
    case 0x9120409Eu: ChangeSelectedItem(0); break;
    case 0xB5971BF1u: ChangeSelectedItem(1); break;
    }
}
