#pragma once

namespace AnimationSceneRuntime { struct Bindings; }

class SpaceNode;

class WorldModel;

class eView;

enum eAnimEntityType { eAnimEntityType_None=0,eAnimEntityType_BasicCharacter=1,eAnimEntityType_Prop=2,eAnimEntityType_WorldAnimNode=3,eAnimEntityType_MaxAnimEntityTypes=4 };

class IAnimEntity {

public:

    virtual ~IAnimEntity() {}

    virtual bool Init(void*,SpaceNode*)=0;

    virtual void Purge()=0;

    virtual unsigned int GetInstanceNameHash()=0;

    virtual SpaceNode* GetSpaceNode()=0;

    virtual void SetTime(float)=0;

    virtual void UpdateTimeStep(float)=0;

    virtual void RenderEffects(eView*,int) {}

    virtual WorldModel* GetWorldModel() { return 0; }

};

class CAnimEntityFactory {

public:

    static IAnimEntity* CreateAnimEntity(int);

    static void EndianSwapEntityData(void*,int);

};

// Whole native inline body at 0044AC75..0044AC7E. The PC build reads the
// discriminator and compares the two supported kinds; neither branch changes
// the data. The PS2 endian-conversion implementation is not transplanted.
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

