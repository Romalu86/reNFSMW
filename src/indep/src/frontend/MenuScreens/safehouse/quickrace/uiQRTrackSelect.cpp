#include "uiQRTrackSelect.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../feng/FEMultiImage.h"
#include "../../../../../bware/inc/bware.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include <new>
int GetMikeMannBuild();
char* GetLocalizedString(unsigned int);bool DoesStringExist(unsigned int);
unsigned int CalcLanguageHash(const char*,GRaceParameters*);


UIQRTrackSelect::UIQRTrackSelect(ScreenConstructorData* data):MenuScreen(data),TrackMapStreamer(),Tracks(),pCurrentNode(0),pCurrentTrack(0) { Setup(); }

// PC 007BA530; the original bTList member destructor owns the track cleanup.
UIQRTrackSelect::~UIQRTrackSelect() {}

void UIQRTrackSelect::AppendPresetTrack(GRaceParameters* race, int unlockFilter, int bin)
{
    if (!UnlockSystem::IsEventAvailable(race->GetEventHash()) || race->GetNeverInQuickRace() ||
        race->GetRaceType() != FEDatabase->RaceMode || race->GetIsDDayRace()) return;
    if (GetMikeMannBuild())
    {
        if (!IsRaceValidForMike(race)) return;
        void* memory = ::operator new[](sizeof(SelectableTrack));
        SelectableTrack* node = memory ? ::new(memory) SelectableTrack(race, false, bin) : 0;
        Tracks.bList::AddTail(node);
        return;
    }
    unsigned char region = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->RegionFilterBits;
    if (race->GetRegion() != static_cast<GRace::Region>(region) && region != 3) return;
    bool unlocked = UnlockSystem::IsTrackUnlocked(static_cast<eUnlockFilters>(unlockFilter), race->GetEventHash(), 0);
    void* memory = ::operator new[](sizeof(SelectableTrack));
    SelectableTrack* node = memory ? ::new(memory) SelectableTrack(race, !unlocked, bin) : 0;
    Tracks.bList::AddTail(node);
    unsigned int selected;
    if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
        selected = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->EventHash;
    else
        selected = 0;
    if (race->GetEventHash() == selected) pCurrentNode = Tracks.GetTail();
}

void UIQRTrackSelect::BuildPresetTrackList()
{
    Tracks.DeleteAllElements();
    int unlock_filter = 0;
    if (FEDatabase->IsCareerMode()) unlock_filter = 2;
    else if (FEDatabase->IsQuickRaceMode()) unlock_filter = 1;
    else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) unlock_filter = 4;
    pCurrentNode = 0;
    for (int binNumber = 21; binNumber > 0; --binNumber)
    {
        GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(binNumber);
        for (unsigned int i = 0; i < bin->GetWorldRaceCount(); ++i)
        {
            const unsigned int hash = bin->GetWorldRaceHash(i);
            GRaceParameters* race = GRaceDatabase::Get().GetRaceFromHash(hash);
            AppendPresetTrack(race, unlock_filter, binNumber);
        }
        for (unsigned int i = 0; i < bin->GetBossRaceCount(); ++i)
        {
            const unsigned int hash = bin->GetBossRaceHash(i);
            GRaceParameters* race = GRaceDatabase::Get().GetRaceFromHash(hash);
            AppendPresetTrack(race, unlock_filter, binNumber);
        }
        if (binNumber == 21) binNumber = 16;
    }
    if (!pCurrentNode)
    {
        pCurrentTrack = 0;
        if (Tracks.CountElements() > 0) pCurrentNode = Tracks.GetHead();
    }
    if (pCurrentNode) pCurrentTrack = pCurrentNode->pRaceParams;
    TrackMapStreamer.Init(pCurrentTrack, TrackMap, 0, 0);
}


__forceinline void UIQRTrackSelect::ScrollRegions(eScrollDir dir)
{
    unsigned char region=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->RegionFilterBits;
    if(static_cast<int>(dir)==-1) region=region==0?3:static_cast<unsigned char>(region-1);
    else if(static_cast<int>(dir)==1) region=region==3?0:static_cast<unsigned char>(region+1);
    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->RegionFilterBits=region;
    BuildPresetTrackList();RefreshHeader();
}

void UIQRTrackSelect::NotificationMessage(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    switch (message)
    {
    case 0x5073EF13u: ScrollRegions(eSD_PREV); break;
    case 0xD9FEEC59u: ScrollRegions(eSD_NEXT); break;
    case 0x9120409Eu: ScrollTracks(eSD_PREV); break;
    case 0xB5971BF1u: ScrollTracks(eSD_NEXT); break;
    case 0x9803F6E2u: UpdateMouseSelectionPC(); break;
    case 0xC98356BAu: TrackMapStreamer.UpdateAnimation(); break;
    case 0x406415E3u:
        if (pCurrentTrack && !pCurrentNode->bLocked)
        {
            SetSelectedTrack(pCurrentTrack);
            if (static_cast<int>(FEDatabase->RaceMode) == -1)
                FEDatabase->RaceMode = pCurrentTrack->GetRaceType();
            cFEng::Get()->QueuePackageMessage(0x2E76EDFBu, GetPackageName(), 0);
        }
        break;
    case 0x911AB364u:
        GRaceDatabase::Get().ClearStartupRace();
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
            FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->EventHash = 0;
        else
            FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash = 0;
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
            cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        else
            cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng", 0, 0, false);
        break;
    case 0xE1FDE1D1u:
        if (pCurrentTrack && (FEDatabase->GetGameMode() & eFE_GAME_MODE_QUICK_RACE)
            && FEDatabase->iNumPlayers == 2 && static_cast<int>(pCurrentTrack->GetRaceType()) == 2)
        {
            GRaceCustom* race = GRaceDatabase::Get().AllocCustomRace(pCurrentTrack);
            race->SetNumOpponents(1);
            race->SetCopsEnabled(false);
            GRaceDatabase::Get().SetStartupRace(race, static_cast<GRace::Context>(0));
            GRaceDatabase::Get().FreeCustomRace(race);
            cFEng::Get()->QueuePackageSwitch("PressStart.fng", 0, 0, false);
        }
        else
        {
            cFEng::Get()->QueuePackageSwitch("Track_Options.fng",
                reinterpret_cast<int>(pCurrentTrack), 0, false);
            RefreshHeader();
        }
        break;
    }
}

bool UIQRTrackSelect::UpdateMouseSelectionPC()
{
    float x, y;
    FEngGetMousePositionPC(x, y);
    if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), 0x82CF6FADu)))
    {
        float delta;
        FEngGetMouseWheelPC(delta);
        if (delta < 0.0f)
        {
            cFEng::Get()->QueuePackageMessage(0x039FEFFDu, GetPackageName(), 0);
            ScrollTracks(eSD_NEXT);
        }
        else if (delta > 0.0f)
        {
            cFEng::Get()->QueuePackageMessage(0x0018C32Au, GetPackageName(), 0);
            ScrollTracks(eSD_PREV);
        }
        return true;
    }
    if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), 0x2C077A9Cu)))
    {
        float delta;
        FEngGetMouseWheelPC(delta);
        if (delta < 0.0f)
        {
            FEngSetScript(GetPackageName(), 0x2D145BE3u, 0xE647B375u, true);
            ScrollRegions(eSD_NEXT);
        }
        else if (delta > 0.0f)
        {
            FEngSetScript(GetPackageName(), 0x091C4A50u, 0xE647B375u, true);
            ScrollRegions(eSD_PREV);
        }
        return true;
    }
    return false;
}


void UIQRTrackSelect::Setup()
{
    if(cFEng::Get()->IsPackagePushed("UI_OLViewTrack.fng")) return;
    unsigned int hash;
    switch(static_cast<int>(FEDatabase->RaceMode)) {
    case 1:hash=0x3DE80A85u;break;
    case 2:hash=0x136C5C90u;break;
    case 3:hash=0xD6D65640u;break;
    case 0:hash=0xC2D85652u;break;
    case 4:hash=0xE3AFADC9u;break;case 5:hash=0x3070453Au;break;
    default:hash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),0xB71B576Du,hash);
    const char* package=GetPackageName();
    unsigned int mapHash=FEngHashString("TRACK_MAP");
    TrackMap=static_cast<FEMultiImage*>(FEngFindObject(package,mapHash));
    BuildPresetTrackList();RefreshHeader();
}


void UIQRTrackSelect::SetSelectedTrack(GRaceParameters* track)
{
    if (!track)
        return;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) {
        OnlineRaceParameters* settings = FEDatabase->GetOnlineSettings()->GetRaceSettings();
        settings->EventHash = track->GetEventHash();
    } else {
        RaceSettings* settings = FEDatabase->GetQuickRaceSettings(track->GetRaceType());
        settings->EventHash = track->GetEventHash();
    }
}


bool UIQRTrackSelect::IsRaceValidForMike(GRaceParameters* parms)
{
    if(GetMikeMannBuild()==1) {
        static char* ValidForMikeMann[11]={const_cast<char*>("15.2.1"),const_cast<char*>("14.2.1"),const_cast<char*>("16.2.3"),const_cast<char*>("15.1.1"),const_cast<char*>("16.1.1"),const_cast<char*>("14.1.2"),const_cast<char*>("5.1.1"),const_cast<char*>("11.4.2"),const_cast<char*>("7.4.2"),const_cast<char*>("5.4.14.4.1"),const_cast<char*>("10.7.1")};
        for(int i=0;i<11;++i) {
            if (bStrICmp(parms->GetEventID(), ValidForMikeMann[i]) == 0) return true;
        }
    } else if(GetMikeMannBuild()==2) {
        static char* goddamcrap[2]={const_cast<char*>("16.1.1.r"),const_cast<char*>("15.1.1")};
        for(int i=0;i<2;++i) {
            if (bStrICmp(parms->GetEventID(), goddamcrap[i]) == 0) return true;
        }
    }
    return false;
}


void UIQRTrackSelect::ScrollTracks(eScrollDir dir)
{
    if(Tracks.CountElements()<=0) return;
    GRaceParameters* previous=pCurrentTrack;
    bNode* sentinel=Tracks.bList::EndOfList();
    if(dir==eSD_PREV) {
        bNode* node=pCurrentNode->bNode::GetPrev();
        if(node==sentinel) node=sentinel->GetPrev();
        pCurrentNode=static_cast<SelectableTrack*>(node);
        pCurrentTrack=pCurrentNode->pRaceParams;
    } else if(dir==eSD_NEXT) {
        bNode* node=pCurrentNode->bNode::GetNext();
        if(node==sentinel) node=sentinel->GetNext();
        pCurrentNode=static_cast<SelectableTrack*>(node);
        pCurrentTrack=pCurrentNode->pRaceParams;
    }
    if(previous==pCurrentTrack) return;
    if(FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) {
        OnlineRaceParameters* settings=FEDatabase->GetOnlineSettings()->GetRaceSettings();
        settings->EventHash=pCurrentTrack->GetEventHash();
    }
    TrackMapStreamer.Init(pCurrentTrack,TrackMap,0,0);RefreshHeader();
}


void UIQRTrackSelect::RefreshHeader()
{
    char buf[128];
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x091C4A50u),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x2D145BE3u),0x682u);
    unsigned int regionHash;
    switch(FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->RegionFilterBits) {
    case 0:regionHash=0xA6850651u;break;case 1:regionHash=0xA5C20E7Du;break;
    case 2:regionHash=0x8663FAEFu;break;case 3:regionHash=0x632DD19Bu;break;
    default:regionHash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),0x78008599u,regionHash);
    FEngSetLanguageHash(GetPackageName(),0x4510987Fu,regionHash);
    const char* package=GetPackageName();
    int number=Tracks.TraversebList(pCurrentNode);FEPrintf(package,0x6F25A248u,"%d",number);
    package=GetPackageName();number=Tracks.CountElements();FEPrintf(package,0xB2037BDCu,"%d",number);
    cFrontendDatabase* database=FEDatabase;GRace::Type type=database->RaceMode;
    package=GetPackageName();unsigned int raceName=database->GetRaceNameHash(type);
    FEngSetLanguageHash(package,0xB5154998u,raceName);
    FEngSetVisible(FEngFindObject(GetPackageName(),0x6B67D70Bu));
    if(!pCurrentTrack) {
        FEPrintf(GetPackageName(),0x6F25A248u,"0");FEPrintf(GetPackageName(),0xB2037BDCu,"0");
        FEPrintf(GetPackageName(),0x5E7B09C9u,"");FEPrintf(GetPackageName(),0x0DFB7A2Eu,"");
        FEPrintf(GetPackageName(),0xB5154999u,"--");
        package=GetPackageName();const char* text=GetLocalizedString(0x472AA00Au);
        FEPrintf(package,0xB515499Cu,"%s",text);
        FEngSetLanguageHash(GetPackageName(),0x68215623u,0xF9C0519Au);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x73DCB662u));return;
    }
    if(!pCurrentNode->bLocked) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x6B67D70Bu));
        FEngSetVisible(FEngFindObject(GetPackageName(),0x73DCB662u));
    } else {
        FEngSNPrintf(buf,128,"blacklist_rival_%02d_aka",pCurrentNode->unlockBin_);
        package = GetPackageName();
        FEPrintf(package, 0x68215623u, GetLocalizedString(0xBD563BE5u),
                 GetLocalizedString(FEHashUpper(buf)), pCurrentNode->unlockBin_);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x73DCB662u));
    }
    unsigned int nameHash=CalcLanguageHash("TRACKNAME_",pCurrentTrack);
    if(DoesStringExist(nameHash)) {
        FEngSetLanguageHash(GetPackageName(),0x5E7B09C9u,nameHash);
        FEngSetLanguageHash(GetPackageName(),0x0DFB7A2Eu,nameHash);
    } else {
        GRaceParameters* track=pCurrentTrack;package=GetPackageName();const char* id=track->GetEventID();
        FEPrintf(package,0x5E7B09C9u,id);
        track=pCurrentTrack;package=GetPackageName();id=track->GetEventID();
        FEPrintf(package,0x0DFB7A2Eu,id);
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),0xBBF970CDu));
    const char* distanceSuffix;const char* speedSuffix;float divisor;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distanceSuffix=GetLocalizedString(0x8569A26Au);speedSuffix=GetLocalizedString(0x8569A25Fu);divisor=1000.0f;
    } else {
        distanceSuffix=GetLocalizedString(0x867DCFD9u);speedSuffix=GetLocalizedString(0x8569AB44u);divisor=1609.3399658203125f;
    }
    GRaceParameters* track=pCurrentTrack;package=GetPackageName();
    double length=track->GetRaceLengthMeters()/static_cast<double>(divisor);
    FEPrintf(package,0xB5154999u,"%$0.1f %s",length,distanceSuffix);
    track=pCurrentTrack;GRaceDatabase& races=GRaceDatabase::Get();
    unsigned int eventHash=track->GetEventHash();GRaceSaveInfo* info=races.GetScoreInfo(eventHash);
    if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(0) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(1) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(2) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(3) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(4)) {
        Timer t(info->mHighScores.mBestTime);t.PrintToString(buf,0);
        FEPrintf(GetPackageName(),0xB515499Cu,"%s",buf);
    } else if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(5)) {
        float speed;
        if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1) speed=info->mHighScores.mBestSpeed;
        else {
            const double metresPerSecond = static_cast<double>(info->mHighScores.mBestSpeed) * 0.27778f;
            speed = static_cast<float>(metresPerSecond * 2.23699f);
        }
        FEngSetLanguageHash(GetPackageName(),0x28462C64u,0x0512E823u);
        FEPrintf(GetPackageName(),0xB515499Cu,"%$0.0f %s",static_cast<double>(speed),speedSuffix);
    } else {
        package=GetPackageName();const char* text=GetLocalizedString(0x472AA00Au);
        FEPrintf(package,0xB515499Cu,"%s",text);
    }
    if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(1) || pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(3))
        FEngSetLanguageHash(GetPackageName(),0x28462C64u,0xC5B5A177u);
    track=pCurrentTrack;package=GetPackageName();type=track->GetRaceType();
    unsigned int icon=FEDatabase->GetRaceIconHash(type);
    FEngSetTextureHash(FEngFindImage(package,0x08007B4Cu),icon);
}
