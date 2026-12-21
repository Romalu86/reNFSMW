#include "../../Gameplay/GInfractionManager.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeInfractions.hpp"

// PC 005A1380 | PS2 __11InfractionsPQ33UTL3COM6ObjectPCci
Infractions::Infractions(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x200000000ULL), IInfractions(owner) {
    RegisterGroup(FEHashUpper("INFRACTIONS_HEADER_GROUP"));
    mpDataGenericIcon=RegisterObject("GENERIC_ICONS");
    mpDataTotalInfractions=RegisterString("TOTAL_INFRACTIONS_TEXT");
    char name[32];
    for (int i=0;i<4;++i) {
        bSPrintf(name,"INFRACTION_GROUP_%d",i+1);
        mpDataInfractionStrings[i]=RegisterGroup(FEHashUpper(name));
    }
}

// PC 00569A50 | PS2 Update__11InfractionsP7IPlayer
void Infractions::Update(IPlayer* player )
{
    for (int i=0;i<4;++i) if (!FEngIsScriptSet(mpDataInfractionStrings[i],0x0016A259u)) return;
    if (FEngIsScriptSet(mpDataGenericIcon,0x5079C8F8u) || FEngIsScriptSet(mpDataGenericIcon,0x03826A28u)) FEngSetScript(mpDataGenericIcon,0x033113ACu,true);
}

// PC 00569AC0 | PS2 RequestInfraction__11InfractionsPCc
void Infractions::RequestInfraction(const char* text)
{
    for (int i=0;i<4;++i) {
        if (FEngIsScriptSet(mpDataInfractionStrings[i],0x0016A259u)) {
            FEngSetScript(mpDataInfractionStrings[i],0x5079C8F8u,true);
            FEPrintf(GetPackageName(),mpDataInfractionStrings[i],"%s",text);
            break;
        }
    }
    FEngSetScript(mpDataGenericIcon,0x5079C8F8u,true);
    FEPrintf(mpDataTotalInfractions,"%d",GInfractionManager::Get().GetNumInfractions());
}
