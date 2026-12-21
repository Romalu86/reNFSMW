#include "../../world/visualtreatment.h"
#include "../../ecstasy/eLight.hpp"
eLightMaterial* elGetLightMaterial(unsigned int);
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

class ENISVisualLook : public Event
{
public:
    // Original nested type record 0x01214FC0.
    struct StaticData : public Event::StaticData
    {
        float fDesaturation;
        float fColourBloom;
        float fBleachFactor;
        int fUseHDR;
        float fFacingScale;
        float fGrazingScale;
    };
    ENISVisualLook(float pDesaturation, float pColourBloom, float pBleachFactor, int pUseHDR, float pFacingScale, float pGrazingScale);
    virtual ~ENISVisualLook();
    virtual const char* GetEventName() const;
private:
    float fDesaturation;
    float fColourBloom;
    float fBleachFactor;
    int fUseHDR;
    float fFacingScale;
    float fGrazingScale;
};

#pragma optimize("w", on)
ENISVisualLook::~ENISVisualLook()
{
}
#pragma optimize("", on)

const char* ENISVisualLook::GetEventName() const
{
    return "ENISVisualLook";
}

void ENISVisualLook_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

void ENISVisualLook_MakeEvent_Callback(const void* staticData)
{
    const ENISVisualLook::StaticData* data = static_cast<const ENISVisualLook::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISVisualLook))) ENISVisualLook(data->fDesaturation, data->fColourBloom, data->fBleachFactor, data->fUseHDR, data->fFacingScale, data->fGrazingScale);
}

int ENISVisualLook_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 6)
    {
        new (static_cast<int>(sizeof(ENISVisualLook))) ENISVisualLook(static_cast<float>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)), static_cast<int>(lua_tonumber(L, 4)), static_cast<float>(lua_tonumber(L, 5)), static_cast<float>(lua_tonumber(L, 6)));
    }
    return 0;
}

struct eLightMaterial;
eLightMaterial* VisualLookCarPaintMaterial;
float VisualLookSavedFacingScale,VisualLookSavedGrazingScale;
unsigned char VisualLookHasFacingScale,VisualLookHasGrazingScale;



ENISVisualLook::ENISVisualLook(float pDesaturation, float pColourBloom, float pBleachFactor, int pUseHDR, float pFacingScale, float pGrazingScale)
    : Event(32), fDesaturation(pDesaturation), fColourBloom(pColourBloom), fBleachFactor(pBleachFactor), fUseHDR(pUseHDR), fFacingScale(pFacingScale), fGrazingScale(pGrazingScale)
{
    if (IVisualTreatment::Get())
    {
        IVisualTreatment::Get()->SetDesaturationTarget(fDesaturation);
        IVisualTreatment::Get()->SetColourBloomIntensityTarget(fColourBloom);
    }
    SetMiddleGrayValue(fBleachFactor);
    VisualLookCarPaintMaterial=elGetLightMaterial(0x93C0EAF6u);
    if (VisualLookCarPaintMaterial)
    {
        if (!VisualLookHasFacingScale)
            VisualLookSavedFacingScale=VisualLookCarPaintMaterial->feData.EnvmapMaxScale;
        if (fFacingScale>=0.0f && fFacingScale<=2.0f)
        {
            VisualLookCarPaintMaterial->feData.EnvmapMaxScale=fFacingScale;
            VisualLookHasFacingScale=1;
        }
        else if (VisualLookHasFacingScale)
        {
            VisualLookCarPaintMaterial->feData.EnvmapMaxScale=VisualLookSavedFacingScale;
            VisualLookHasFacingScale=0;
        }
        if (!VisualLookHasGrazingScale)
            VisualLookSavedGrazingScale=VisualLookCarPaintMaterial->feData.EnvmapMinScale;
        if (fGrazingScale>=0.0f && fGrazingScale<=2.0f)
        {
            VisualLookCarPaintMaterial->feData.EnvmapMinScale=fGrazingScale;
            VisualLookHasGrazingScale=1;
        }
        else if (VisualLookHasGrazingScale)
        {
            VisualLookCarPaintMaterial->feData.EnvmapMinScale=VisualLookSavedGrazingScale;
            VisualLookHasGrazingScale=0;
        }
    }
}
