#pragma once
class ISndAttachable;
#include "../STATE_Base.hpp"
#include "../../../Interfaces/ISndAttachable.hpp"
#include <cstddef>

// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

class CSTATE_WorldObject : public CSTATE_Base
{
public:
    CSTATE_WorldObject();
    virtual ~CSTATE_WorldObject();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original field/method declaration; native state storage audited in R23.
    ISndAttachable* mSndAttachment;
public:
    // Original field/method declaration; native state storage audited in R23.
    void Attach(void* pAttachment);
public:
    // Original field/method declaration; native state storage audited in R23.
    bool Detach();
};


inline CSTATE_Base::StateInfo* CSTATE_WorldObject::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(CSTATE_WorldObject) == 0x48, "PC CSTATE_WorldObject size");
static_assert(__alignof(CSTATE_WorldObject) == 4, "PC CSTATE_WorldObject alignment");

// R26 original WorldObject declarations, FDR9/00A9F3C4, and native
// 48-byte allocation/position16/type32. Alignment follows the actual vector
// placement and allocation extent; no unnamed padding fields are introduced.
enum WORLDOBJECT_TYPES { WORLDOBJECT_FOUNTAIN = 4 };
struct WorldObject  : public ISndAttachable {
    WorldObject(const bVector3& position, WORLDOBJECT_TYPES type)
    {
        m_3DPosition.x = position.x;
        m_3DPosition.y = position.y;
        m_3DPosition.z = position.z;
        Types = type;
    }
    const bVector3* GetPosition()  { return &m_3DPosition; }
    int GetType()  { return static_cast<int>(Types); }
    __declspec(align(16)) bVector3 m_3DPosition;
    WORLDOBJECT_TYPES Types;
};
static_assert(sizeof(WorldObject) == 48, "PC environmental sound object allocation");
static_assert(offsetof(WorldObject, m_3DPosition) == 16, "PC environmental sound position");
static_assert(offsetof(WorldObject, Types) == 32, "PC environmental sound type");


inline CSTATE_WorldObject::CSTATE_WorldObject()
{
    mSndAttachment = 0;
}
