#include "AnimEntity_BasicCharacter.hpp"
#include "AnimEntity_Prop.hpp"
#include "../../bware/inc/bware.hpp"
static_assert(sizeof(CBasicCharacterAnimEntity)==0x30,"Native character allocation");
static_assert(sizeof(CPropAnimEntity)==0x18,"Native prop allocation");
#include "AnimEntity.hpp"

// Whole PC004498B0..00449926. Original global debug new reduces to byte-array
// allocation00652AD0; retain null handling before invoking the typed constructor.
IAnimEntity* CAnimEntityFactory::CreateAnimEntity(int type)
{
    switch (type) {
    case eAnimEntityType_BasicCharacter:
        return ::new (__FILE__, __LINE__) CBasicCharacterAnimEntity;
    case eAnimEntityType_Prop:
        return ::new (__FILE__, __LINE__) CPropAnimEntity;
    }
    return 0;
}
