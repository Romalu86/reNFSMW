#include "AnimEntity_BasicCharacter.hpp"
#include "AnimEntity_Prop.hpp"
#include "../../bware/inc/bware.hpp"


#include "AnimEntity.hpp"



IAnimEntity* CAnimEntityFactory::CreateAnimEntity(int anim_entity_type)
{
    switch (anim_entity_type) {
    case eAnimEntityType_BasicCharacter:
        return ::new (__FILE__, __LINE__) CBasicCharacterAnimEntity;
    case eAnimEntityType_Prop:
        return ::new (__FILE__, __LINE__) CPropAnimEntity;
    }
    return 0;
}
