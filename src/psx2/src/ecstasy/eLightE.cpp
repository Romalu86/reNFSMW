#include "../../../indep/src/Identifiers/Graphics.hpp"
#include "../../../indep/src/Identifiers/Vehicles.hpp"
#include "../../../indep/src/ecstasy/eLight.hpp"
#include "bSlotPool.hpp"
#include <cstring>
SlotPool* eLightMaterialPlatInfoSlotPool;

void eLightMaterialPlatInterface::CreatePlatInfo()
{
    eLightMaterialPlatInfo* info=static_cast<eLightMaterialPlatInfo*>(bOMalloc(eLightMaterialPlatInfoSlotPool));
    eLightMaterialPlatInfo* result=0;
    if (info)
    {
        std::memset(info,0,128);
        result=info;
    }
    PlatInfo=result;
}

void elInitPlat()
{
    eLightMaterialPlatInfoSlotPool=bNewSlotPool(128,220,"eLightMaterialPlatInfoSlotPool",0);
}

void elClosePlat()
{
    bDeleteSlotPool(eLightMaterialPlatInfoSlotPool);
}

float MaterialAlphaMin1=0.30000001192092896f;
float MaterialAlphaMin2=0.30000001192092896f;
float MaterialAlphaMin3=0.40000000596046448f;
float MaterialAlphaMin4=0.5f;
float MaterialAlphaMax1=1.0f;
float MaterialAlphaMax2=1.0f;
float MaterialAlphaMax3=1.0f;
float MaterialAlphaMax4=1.0f;
float MaterialAlphaMin5=0.40000000596046448f;
float MaterialAlphaMax5=0.80000001192092896f;

void eLightMaterialPlatInterface::UpdatePlatInfo()
{
    eLightMaterial* material=static_cast<eLightMaterial*>(this);
    switch (material->NameHash) {
    case MATERIAL_KEY_MOLDINGS:case MATERIAL_KEY_WINDOWMASK:case CAR_PART_KEY_WINDSHIELD_INT:
        material->feData.DiffuseMinA=MaterialAlphaMin1;
        material->feData.DiffuseMaxA=MaterialAlphaMax1;return;
    case MATERIAL_KEY_WINDSHIELD_TINT_L1_BLACK:case MATERIAL_KEY_WINDSHIELD_TINT_L1_GREEN:
        material->feData.DiffuseMinA=MaterialAlphaMin2;
        material->feData.DiffuseMaxA=MaterialAlphaMax2;return;
    case MATERIAL_KEY_WINDSHIELD_TINT_L2_RED:case MATERIAL_KEY_WINDSHIELD_TINT_L2_BLUE:case MATERIAL_KEY_WINDSHIELD_TINT_L2_BLACK:case MATERIAL_KEY_WINDSHIELD_TINT_L2_GREEN:
        material->feData.DiffuseMinA=MaterialAlphaMin3;
        material->feData.DiffuseMaxA=MaterialAlphaMax3;return;
    case MATERIAL_KEY_WINDSHIELD_TINT_L3_BLACK:case MATERIAL_KEY_WINDSHIELD_TINT_L3_GRAPE:case MATERIAL_KEY_WINDSHIELD_TINT_L3_GREEN:case MATERIAL_KEY_WINDSHIELD_TINT_L3_LAVENDER:
    case MATERIAL_KEY_WINDSHIELD_TINT_L3_RED:case MATERIAL_KEY_WINDSHIELD_TINT_L3_AQUA:case MATERIAL_KEY_WINDSHIELD_TINT_L3_BLUE:case MATERIAL_KEY_WINDSHIELD_TINT_L3_GOLD:
    case MATERIAL_KEY_WINDSHIELD_TINT_L3_LIME:case MATERIAL_KEY_WINDSHIELD_TINT_L3_PINK:case MATERIAL_KEY_WINDSHIELD_TINT_L3_ORANGE:case MATERIAL_KEY_WINDSHIELD_TINT_L3_YELLOW:
        material->feData.DiffuseMinA=MaterialAlphaMin4;
        material->feData.DiffuseMaxA=MaterialAlphaMax4;return;
    case MATERIAL_KEY_CLEARPLASTIC:case MATERIAL_KEY_HEADLIGHTGLASS:
        material->feData.DiffuseMinA=MaterialAlphaMin5;
        material->feData.DiffuseMaxA=MaterialAlphaMax5;return;
    default:return;
    }
}
