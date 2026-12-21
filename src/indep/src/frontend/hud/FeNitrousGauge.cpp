#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeNitrousGauge.hpp"

// PC 0059E260 | PS2 __12NitrousGaugePQ33UTL3COM6ObjectPCci
NitrousGauge::NitrousGauge(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x80000800ULL), INos(owner), mNos(0.0f) {
    RegisterGroup(0x87C38E97u);
    mpDataNosMeterIcon=FEngFindObject(GetPackageName(),0x27DDF583u);
    mpNosMeterBar=RegisterMultiImage(0xEDFB6D37u);
}

// PC 00568330 | PS2 Update__12NitrousGaugeP7IPlayer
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

// PC 005683A0 | PS2 SetNos__12NitrousGaugef
void NitrousGauge::SetNos(float nos)
{
    if (nos<=0.0f) {
        if (!FEngIsScriptSet(mpDataNosMeterIcon,0x001744B3u)) FEngSetScript(mpDataNosMeterIcon,0x001744B3u,true);
    } else if (nos<mNos) {
        if (!FEngIsScriptSet(mpDataNosMeterIcon,0x03826A28u)) FEngSetScript(mpDataNosMeterIcon,0x03826A28u,true);
    } else if (!FEngIsScriptSet(mpDataNosMeterIcon,0x77031C70u)) FEngSetScript(mpDataNosMeterIcon,0x77031C70u,true);
    mNos=nos;
}
