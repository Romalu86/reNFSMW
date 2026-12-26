#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeNitrousGauge.hpp"

NitrousGauge::NitrousGauge(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_NITROUS_GROUP), INos(owner), mNos(0.0f) {
    RegisterGroup(FE_KEY_NOS_METER_GROUP);
    mpDataNosMeterIcon=FEngFindObject(GetPackageName(),FE_KEY_NOS_ICON_GROUP);
    mpNosMeterBar=RegisterMultiImage(FE_KEY_NOS_METER_MULTI_IMAGE);
}

void NitrousGauge::Update(IPlayer* player )
{
    if (mpNosMeterBar) {
        float angle=175.0f;
        if (bStrICmp(GetPackageName(),"HUD_Drag.fng")==0) angle=-48.0f;
        else if (Sim::GetUserMode()==1) angle=180.0f;
        const double normalized = mNos;
        const float level = static_cast<float>(normalized);
        const float delta = -angle;
        FEngSetMultiImageRot(mpNosMeterBar,level*delta+angle);
    }
}

void NitrousGauge::SetNos(float nos)
{
    if (nos<=0.0f) {
        if (!FEngIsScriptSet(mpDataNosMeterIcon,FE_KEY_INIT)) FEngSetScript(mpDataNosMeterIcon,FE_KEY_INIT,true);
    } else if (nos<mNos) {
        if (!FEngIsScriptSet(mpDataNosMeterIcon,FE_KEY_PULSE)) FEngSetScript(mpDataNosMeterIcon,FE_KEY_PULSE,true);
    } else if (!FEngIsScriptSet(mpDataNosMeterIcon,FE_KEY_ACTIVATE)) FEngSetScript(mpDataNosMeterIcon,FE_KEY_ACTIVATE,true);
    mNos=nos;
}
