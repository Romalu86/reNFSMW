#include "../../../../Identifiers/Menus.hpp"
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
char* GetLocalizedString(unsigned int string_label);bool DoesStringExist(unsigned int label);
unsigned int CalcLanguageHash(const char* prefix,GRaceParameters* pRaceParams);

UIQRTrackSelect::UIQRTrackSelect(ScreenConstructorData* data):MenuScreen(data),TrackMapStreamer(),Tracks(),pCurrentNode(0),pCurrentTrack(0) { Setup(); }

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

void UIQRTrackSelect::NotificationMessage(unsigned int message, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FE_KEY_PAD_LTRIGGER: ScrollRegions(eSD_PREV); break;
    case FE_KEY_PAD_RTRIGGER: ScrollRegions(eSD_NEXT); break;
    case FE_MSG_PAD_LEFT: ScrollTracks(eSD_PREV); break;
    case FE_MSG_PAD_RIGHT: ScrollTracks(eSD_NEXT); break;
    case FE_KEY_UPDATE_MOUSE_SELECTION: UpdateMouseSelectionPC(); break;
    case FE_KEY_INPUT_NOTIFICATION: TrackMapStreamer.UpdateAnimation(); break;
    case FE_MSG_PAD_ACCEPT:
        if (pCurrentTrack && !pCurrentNode->bLocked)
        {
            SetSelectedTrack(pCurrentTrack);
            if (static_cast<int>(FEDatabase->RaceMode) == -1)
                FEDatabase->RaceMode = pCurrentTrack->GetRaceType();
            cFEng::Get()->QueuePackageMessage(FE_CAR_SELECT_QUEUE_RELEASE, GetPackageName(), 0);
        }
        break;
    case FE_KEY_PAD_BACK:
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
    case FE_KEY_EXIT_COMPLETE:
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
    if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), FE_KEY_TRACK_PREVIOUS)))
    {
        float delta;
        FEngGetMouseWheelPC(delta);
        if (delta < 0.0f)
        {
            cFEng::Get()->QueuePackageMessage(FE_KEY_RIGHT, GetPackageName(), 0);
            ScrollTracks(eSD_NEXT);
        }
        else if (delta > 0.0f)
        {
            cFEng::Get()->QueuePackageMessage(FE_KEY_LEFT, GetPackageName(), 0);
            ScrollTracks(eSD_PREV);
        }
        return true;
    }
    if (FEngTestForIntersection(x, y, FEngFindObject(GetPackageName(), FE_KEY_TRACK_NEXT)))
    {
        float delta;
        FEngGetMouseWheelPC(delta);
        if (delta < 0.0f)
        {
            FEngSetScript(GetPackageName(), FE_CUSTOM_HELP_BUTTON_RIGHT, FE_KEY_PRESSED, true);
            ScrollRegions(eSD_NEXT);
        }
        else if (delta > 0.0f)
        {
            FEngSetScript(GetPackageName(), FE_CUSTOM_HELP_BUTTON_LEFT, FE_KEY_PRESSED, true);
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
    case 1:hash=FE_TEXT_CIRCUIT_TRACK_SELECT;break;
    case 2:hash=FE_TEXT_DRAG_TRACK_SELECT;break;
    case 3:hash=FE_TEXT_KNOCKOUT_TRACK_SELECT;break;
    case 0:hash=FE_TEXT_SPRINT_TRACK_SELECT;break;
    case 4:hash=FE_TEXT_TOLLBOOTH_TRACK_SELECT;break;case 5:hash=FE_TEXT_SPEEDTRAP_TRACK_SELECT;break;
    default:hash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,hash);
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
    char headerText[128];
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_LEFT),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_RIGHT),FE_KEY_RIGHT_SHOULDER_BUTTON);
    unsigned int regionHash;
    switch(FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->RegionFilterBits) {
    case 0:regionHash=FE_TEXT_COLLEGE;break;case 1:regionHash=FE_TEXT_COASTAL;break;
    case 2:regionHash=FE_TEXT_CITY;break;case 3:regionHash=FE_TEXT_ALL_REGIONS;break;
    default:regionHash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RACE_EVENT_TITLE,regionHash);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TRACK_REGION,regionHash);
    bTList<SelectableTrack>& tracks=Tracks;
    SelectableTrack* current=pCurrentNode;
    const char* package=GetPackageName();
    FEPrintf(package,FE_KEY_NUMBER,"%d",tracks.TraversebList(current));
    FEPrintf(GetPackageName(),FE_CUSTOM_MAXIMUM,"%d",tracks.CountElements());
    cFrontendDatabase* database=FEDatabase;
    package=GetPackageName();
    FEngSetLanguageHash(package,FE_KEY_OPTION01,database->GetRaceNameHash(database->RaceMode));
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_TRACK_DETAILS));
    if(!pCurrentTrack) {
        FEPrintf(GetPackageName(),FE_KEY_NUMBER,"0");FEPrintf(GetPackageName(),FE_CUSTOM_MAXIMUM,"0");
        FEPrintf(GetPackageName(),FE_KEY_ICON_TITLE,"");FEPrintf(GetPackageName(),FE_KEY_OPTION_NAME_SHADOW,"");
        FEPrintf(GetPackageName(),FE_KEY_OPTION02,"--");
        package=GetPackageName();const char* text=GetLocalizedString(FE_TEXT_CAPTION);
        FEPrintf(package,FE_KEY_OPTION05,"%s",text);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_CHALLENGE_UNLOCK,FE_TEXT_NO_TRACKS_IN_LIST);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_RAP_SHEET_PURSUIT_PANEL_RIGHT));return;
    }
    if(!pCurrentNode->bLocked) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_TRACK_DETAILS));
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_RAP_SHEET_PURSUIT_PANEL_RIGHT));
    } else {
        FEngSNPrintf(headerText,128,"blacklist_rival_%02d_aka",pCurrentNode->unlockBin_);
        package = GetPackageName();
        FEPrintf(package, FE_KEY_CHALLENGE_UNLOCK, GetLocalizedString(FE_TEXT_UNLOCK_TRACK_BY_DEFEATING_RIVAL),
                 GetLocalizedString(FEHashUpper(headerText)), pCurrentNode->unlockBin_);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_RAP_SHEET_PURSUIT_PANEL_RIGHT));
    }
    unsigned int nameHash=CalcLanguageHash("TRACKNAME_",pCurrentTrack);
    if(DoesStringExist(nameHash)) {
        FEngSetLanguageHash(GetPackageName(),FE_KEY_ICON_TITLE,nameHash);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_OPTION_NAME_SHADOW,nameHash);
    } else {
        GRaceParameters* track=pCurrentTrack;package=GetPackageName();const char* id=track->GetEventID();
        FEPrintf(package,FE_KEY_ICON_TITLE,id);
        track=pCurrentTrack;package=GetPackageName();id=track->GetEventID();
        FEPrintf(package,FE_KEY_OPTION_NAME_SHADOW,id);
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_EVENT_ID));
    const char* distUnits;
    const char* speedUnits;
    bool kph;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        distUnits=GetLocalizedString(FE_KEY_HUD_KMS);
        speedUnits=GetLocalizedString(FE_KEY_HUD_KMH);
        kph=true;
    } else {
        distUnits=GetLocalizedString(FE_KEY_HUD_MILES);
        speedUnits=GetLocalizedString(FE_KEY_HUD_MPH);
        kph=false;
    }
    const float divisor=kph ? 1000.0f : 1609.3399658203125f;
    GRaceParameters* track=pCurrentTrack;package=GetPackageName();
    FEPrintf(package,FE_KEY_OPTION02,"%$0.1f %s",track->GetRaceLengthMeters()/divisor,distUnits);
    track=pCurrentTrack;GRaceDatabase& races=GRaceDatabase::Get();
    unsigned int eventHash=track->GetEventHash();GRaceSaveInfo* info=races.GetScoreInfo(eventHash);
    if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(0) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(1) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(2) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(3) ||
       pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(4)) {
        Timer t(info->mHighScores.mBestTime);t.PrintToString(headerText,0);
        FEPrintf(GetPackageName(),FE_KEY_OPTION05,"%s",headerText);
    } else if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(5)) {
        float max_speed;
        if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
            max_speed=info->mHighScores.mBestSpeed;
        else {
            const float _mps_ = info->mHighScores.mBestSpeed * 0.27778f;
            max_speed = _mps_ * 2.23699f;
        }
        FEngSetLanguageHash(GetPackageName(),FE_KEY_BEST_SPEED_LABEL,FE_TEXT_BEST_SPEED);
        FEPrintf(GetPackageName(),FE_KEY_OPTION05,"%$0.0f %s",static_cast<double>(max_speed),speedUnits);
    } else {
        package=GetPackageName();const char* text=GetLocalizedString(FE_TEXT_CAPTION);
        FEPrintf(package,FE_KEY_OPTION05,"%s",text);
    }
    if(pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(1) || pCurrentTrack->GetRaceType()==static_cast<GRace::Type>(3))
        FEngSetLanguageHash(GetPackageName(),FE_KEY_BEST_SPEED_LABEL,FE_TEXT_QR_TRACK_SELECT_BEST_LAP);
    FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_OPTIONS_TEXTURE),
                       FEDatabase->GetRaceIconHash(pCurrentTrack->GetRaceType()));
}
