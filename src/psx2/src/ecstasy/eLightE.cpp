#include "../../../indep/src/ecstasy/eLight.hpp"
#include "bSlotPool.hpp"
#include <cstring>
SlotPool* eLightMaterialPlatInfoSlotPool; // Original PS2 global; PC zero-initialized pointer at 00982A8C.

// PC 006BE180..006BE1AC; PS2 CreatePlatInfo__27eLightMaterialPlatInterface.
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

// PC 006BE300..006BE31F; PS2 elInitPlat__Fv.
void elInitPlat()
{
    eLightMaterialPlatInfoSlotPool=bNewSlotPool(128,220,"eLightMaterialPlatInfoSlotPool",0);
}

// PC 006BE320..006BE32D; PS2 elClosePlat__Fv.
void elClosePlat()
{
    bDeleteSlotPool(eLightMaterialPlatInfoSlotPool);
}

// Provisional coefficient globals, original native addresses and initial values in R20 naming database.
float MaterialAlphaMin1=0.30000001192092896f; // PC008F91E4
float MaterialAlphaMin2=0.30000001192092896f; // PC008F91E8
float MaterialAlphaMin3=0.40000000596046448f; // PC008F91EC
float MaterialAlphaMin4=0.5f; // PC008F91F0
float MaterialAlphaMax1=1.0f; // PC008F91F4
float MaterialAlphaMax2=1.0f; // PC008F91F8
float MaterialAlphaMax3=1.0f; // PC008F91FC
float MaterialAlphaMax4=1.0f; // PC008F9200
float MaterialAlphaMin5=0.40000000596046448f; // PC008F9204
float MaterialAlphaMax5=0.80000001192092896f; // PC008F9208

// PC006BE1B0. Writes the original material DiffuseMinA/DiffuseMaxA fields.
void eLightMaterialPlatInterface::UpdatePlatInfo()
{
    eLightMaterial* material=static_cast<eLightMaterial*>(this);
    switch (material->NameHash) {
    case 0x12c9453c:case 0x3ed70c43:case 0x471a1dca:
        material->feData.DiffuseMinA=MaterialAlphaMin1;
        material->feData.DiffuseMaxA=MaterialAlphaMax1;return;
    case 0x89946400:case 0x89f23a14:
        material->feData.DiffuseMinA=MaterialAlphaMin2;
        material->feData.DiffuseMaxA=MaterialAlphaMax2;return;
    case 0x8050ca3f:case 0x8a616c4c:case 0xd68ea0c1:case 0xd6ec76d5:
        material->feData.DiffuseMinA=MaterialAlphaMin3;
        material->feData.DiffuseMaxA=MaterialAlphaMax3;return;
    case 0x2388dd82:case 0x23e6a3f4:case 0x23e6b396:case 0x6cf41096:
    case 0x8062e2c0:case 0x8cb61dcd:case 0x8cb694ed:case 0x8cb95e6b:
    case 0x8cbc02ec:case 0x8cbe3497:case 0xb3645f81:case 0xc9d2b801:
        material->feData.DiffuseMinA=MaterialAlphaMin4;
        material->feData.DiffuseMaxA=MaterialAlphaMax4;return;
    case 0x33a26cb6:case 0xa6348ee3:
        material->feData.DiffuseMinA=MaterialAlphaMin5;
        material->feData.DiffuseMaxA=MaterialAlphaMax5;return;
    default:return;
    }
}
