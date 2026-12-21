#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/FEPackageData.hpp"
#include "../../frontend/menuscreens/safehouse/options/uiOptionsMain.hpp"
// Original static method declaration. The complete screen ABI stays external.
class FadeScreen { public: static bool IsFadeScreenOn(); };
int FEngMapJoyportToJoyParam(int joyport);
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};



#pragma optimize("w", on)
EPause::EPause(int pPlayerIndex,int pCalledFromPostRace,int pcPauseMode)
    : Event(32),fPlayerIndex(pPlayerIndex),fCalledFromPostRace(pCalledFromPostRace),fPcPauseMode(pcPauseMode)
{
}
#pragma optimize("", on)


EPause::~EPause()
{
    if (fPlayerIndex == -1) fPlayerIndex = 0;
    if (fCalledFromPostRace != 1 &&
        !FEManager::IsOkayToRequestPauseSimulation(fPlayerIndex,true,false)) return;
    if (cFEng::Get()->IsPackagePushed("Pause_Main.fng")) return;
    if (FadeScreen::IsFadeScreenOn()) new (static_cast<int>(sizeof(EFadeScreenOff))) EFadeScreenOff(0x014035FB);
    SetPlayerToEditForOptions(fPlayerIndex);
    FEDatabase->SetGameMode(eFE_GAME_MODE_OPTIONS);
    FEngSetLastButton("Pause_Main.fng",0);
    FEDatabase->ClearGameMode(eFE_GAME_MODE_OPTIONS);
    FEngSetLastButton("Pause_Main.fng",0);
    int port = FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(fPlayerIndex));
    if (port == 0) port = 255;
    cFEng::Get()->QueuePackagePush("Pause_Main.fng",fCalledFromPostRace,static_cast<unsigned int>(port),false);
}


const char* EPause::GetEventName() const { return "EPause"; }


void EPause_MakeEvent_Callback(const void* staticData)
{
    const EPause::StaticData* data = static_cast<const EPause::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPause) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPause(data->fPlayerIndex,data->fCalledFromPostRace,data->fPcPauseMode);
}
