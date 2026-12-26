#include "../../../../Identifiers/Menus.hpp"
#include "uiOnlineViewTrack.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../../feng/FEMultiImage.h"
#include "../../../../../bware/inc/bware.hpp"
extern const char* const g_GameRoomName;


MenuScreen* CreateOnlineViewTrack(ScreenConstructorData* sd)
{
    return ::new ("uiOnlineViewTrack", 0) uiOnlineViewTrack(sd);
}



uiOnlineViewTrack::uiOnlineViewTrack(ScreenConstructorData* sd) : UIQRTrackSelect(sd)
{
    Setup();
}


void uiOnlineViewTrack::Setup()
{
    FEngSetLanguageHash(GetPackageName(), FE_KEY_HEADER_TEXT, FE_TEXT_ONLINE_RACE_TRACK_SELECT);
    const char* currentPackageName = GetPackageName();
    unsigned int mapHash = FEngHashString("TRACK_MAP");
    TrackMap = static_cast<FEMultiImage*>(FEngResolvePackageObject(currentPackageName, mapHash));
    SetCurrentTrack();
    UIQRTrackSelect::RefreshHeader();
}


void uiOnlineViewTrack::NotificationMessage(unsigned int msg, FEObject* pobj ,
                                           unsigned int param1 , unsigned int param2 )
{
    switch (msg)
    {
    case FE_KEY_BUTTON_PRESSED: return;
    case FE_MSG_PAD_ACCEPT: return;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->SendGameNotification(FE_ONLINE_SHOW_GAME_DETAILS, g_GameRoomName, FE_MSG_ALL_PLAYERS_UINT);
        break;
    case FE_MSG_PAD_BUTTON4: return;
    case FE_MSG_PAD_BUTTON5: return;
    case FE_KEY_EXIT_COMPLETE:
        UIQRTrackSelect::RefreshHeader();
        break;
    }
}


void uiOnlineViewTrack::SetCurrentTrack()
{
    Tracks.DeleteAllElements();
    GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromHash(
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash);
    Tracks.AddTail(::new (__FILE__, __LINE__) SelectableTrack(parms, true, 0));
    pCurrentNode = Tracks.GetHead();
    pCurrentTrack = pCurrentNode->pRaceParams;
    SetSelectedTrack(pCurrentTrack);
}
