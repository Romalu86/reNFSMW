#pragma once
class ISndAttachable;
#include "../STATE_Base.hpp"
#include "../../../Interfaces/ISndAttachable.hpp"
#include <cstddef>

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

    ISndAttachable* mSndAttachment;
public:

    void Attach(void* pAttachment);
public:

    bool Detach();
};

inline CSTATE_Base::StateInfo* CSTATE_WorldObject::GetStaticStateInfo()
{
    return &s_StateInfo;
}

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

inline CSTATE_WorldObject::CSTATE_WorldObject()
{
    mSndAttachment = 0;
}
