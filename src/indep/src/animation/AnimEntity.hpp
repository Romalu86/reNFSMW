#pragma once

namespace AnimationSceneRuntime { struct Bindings; }

class SpaceNode;

class WorldModel;

class eView;

enum eAnimEntityType { eAnimEntityType_None=0,eAnimEntityType_BasicCharacter=1,eAnimEntityType_Prop=2,eAnimEntityType_WorldAnimNode=3,eAnimEntityType_MaxAnimEntityTypes=4 };

class IAnimEntity {

public:

    virtual ~IAnimEntity() {}

    virtual bool Init(void* init_data,SpaceNode* parent_space_node)=0;

    virtual void Purge()=0;

    virtual unsigned int GetInstanceNameHash()=0;

    virtual SpaceNode* GetSpaceNode()=0;

    virtual void SetTime(float timeValue)=0;

    virtual void UpdateTimeStep(float time_step)=0;

    virtual void RenderEffects(eView* view,int is_reflection) {}

    virtual WorldModel* GetWorldModel() { return 0; }

};

class CAnimEntityFactory {

public:

    static IAnimEntity* CreateAnimEntity(int anim_entity_type);

    static void EndianSwapEntityData(void* data,int size);

};

inline void CAnimEntityFactory::EndianSwapEntityData(void* data,int size )
{
    unsigned int anim_entity_type=*static_cast<unsigned int*>(data);
    switch (anim_entity_type)
    {
    case eAnimEntityType_BasicCharacter:
    case eAnimEntityType_Prop:
    default:
        break;
    }
}

class CAnimEntityCreationContext {

    friend struct AnimationSceneRuntime::Bindings;

public:

    static void SetRaceStartContext(bool raceStart) { mIsRaceStart=raceStart; }

    static bool IsRaceStartContext();

private:

    static bool mIsRaceStart;

};
