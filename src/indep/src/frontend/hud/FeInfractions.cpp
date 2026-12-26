#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../Gameplay/GInfractionManager.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeInfractions.hpp"

Infractions::Infractions(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_INFRACTIONS), IInfractions(owner) {
    RegisterGroup(FEHashUpper("INFRACTIONS_HEADER_GROUP"));
    mpDataGenericIcon=RegisterObject("GENERIC_ICONS");
    mpDataTotalInfractions=RegisterString("TOTAL_INFRACTIONS_TEXT");
    char name[32];
    for (int i=0;i<4;++i) {
        bSPrintf(name,"INFRACTION_GROUP_%d",i+1);
        mpDataInfractionStrings[i]=RegisterGroup(FEHashUpper(name));
    }
}

void Infractions::Update(IPlayer* player )
{
    for (int i=0;i<4;++i) if (!FEngIsScriptSet(mpDataInfractionStrings[i],FE_KEY_HIDE)) return;
    if (FEngIsScriptSet(mpDataGenericIcon,FE_KEY_APPEAR) || FEngIsScriptSet(mpDataGenericIcon,FE_KEY_PULSE)) FEngSetScript(mpDataGenericIcon,FE_KEY_LEAVE,true);
}

void Infractions::RequestInfraction(const char* infractionString)
{
    for (int i=0;i<4;++i) {
        if (FEngIsScriptSet(mpDataInfractionStrings[i],FE_KEY_HIDE)) {
            FEngSetScript(mpDataInfractionStrings[i],FE_KEY_APPEAR,true);
            FEPrintf(GetPackageName(),mpDataInfractionStrings[i],"%s",infractionString);
            break;
        }
    }
    FEngSetScript(mpDataGenericIcon,FE_KEY_APPEAR,true);
    FEPrintf(mpDataTotalInfractions,"%d",GInfractionManager::Get().GetNumInfractions());
}
