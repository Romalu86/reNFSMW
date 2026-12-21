#include "uiOnlineViewTrack.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../../feng/FEMultiImage.h"
#include "../../../../../bware/inc/bware.hpp"

extern const char* const g_GameRoomName;

// PC 00561DA0; original scalar debug-new caller, native object size 0x114.
MenuScreen* CreateOnlineViewTrack(ScreenConstructorData* sd)
{
    return ::new ("uiOnlineViewTrack", 0) uiOnlineViewTrack(sd);
}

// PC 0055F060; independently bound through the original UI_OLViewTrack.fng
// factory-table entry and the constructor-installed vtable 0089EFF8.
uiOnlineViewTrack::uiOnlineViewTrack(ScreenConstructorData* sd) : UIQRTrackSelect(sd)
{
    Setup();
}

// PC 00557210.
void uiOnlineViewTrack::Setup()
{
    FEngSetLanguageHash(GetPackageName(), 0x42ADB44Cu, 0x3BC6066Du);
    const char* currentPackageName = GetPackageName();
    unsigned int mapHash = FEngHashString("TRACK_MAP");
    TrackMap = static_cast<FEMultiImage*>(FEngResolvePackageObject(currentPackageName, mapHash));
    SetCurrentTrack();
    UIQRTrackSelect::RefreshHeader();
}

// PC 0053E0E0. The native handler does not forward the remaining messages.
void uiOnlineViewTrack::NotificationMessage(unsigned int msg, FEObject* pobj ,
                                           unsigned int param1 , unsigned int param2 )
{
    switch (msg)
    {
    case 0x0C407210u: return;
    case 0x406415E3u: return;
    case 0x911AB364u:
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->SendGameNotification(0xCAC72E3Du, g_GameRoomName, 0xFFu);
        break;
    case 0xC519BFC3u: return;
    case 0xC519BFC4u: return;
    case 0xE1FDE1D1u:
        UIQRTrackSelect::RefreshHeader();
        break;
    }
}

// PC 0054BB90.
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
