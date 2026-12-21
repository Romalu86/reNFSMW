#include <new>
#include "../../Main/Event.h"
#include "EPlayRaceNIS.h"

// PC class name comes from its own GetEventName literal. No PS2 owner scope is asserted.
class EPlayEndNIS : public Event
{
public:
    explicit EPlayEndNIS(const char* sceneName);
    virtual ~EPlayEndNIS();
    virtual const char* GetEventName() const;
private:
    const char* pcSceneName;
};


#pragma optimize("w", on)
EPlayEndNIS::EPlayEndNIS(const char* sceneName)
: Event(16),pcSceneName(EventManager::EmbedField(this,sceneName))
{}
#pragma optimize("", on)


const char* EPlayEndNIS::GetEventName() const
{ return "EPlayEndNIS"; }


EPlayEndNIS::~EPlayEndNIS()
{
    new (static_cast<int>(sizeof(EPlayRaceNIS))) EPlayRaceNIS(0,pcSceneName,"Intro",0,0,"","");
}

#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}

// Whole native callbacks62F480/62F4D0/623B40; PC class identity, original PS2 owner unproved.
void EPlayEndNIS_MakeEvent_Callback(const void* staticData)
{
    const char* sceneName=*reinterpret_cast<const char* const*>(static_cast<const char*>(staticData)+4);
    new EPlayEndNIS(sceneName);
}
int EPlayEndNIS_MakeEvent_LuaBinding(lua_State* L)
{
    if(lua_gettop(L)==1)new EPlayEndNIS(lua_tostring(L,1));
    return 0;
}
void EPlayEndNIS_ResolveEvent_Callback(void* staticData,const UGroup* context)
{
    ::new(static_cast<char*>(staticData)+4)CARP::TagReference(context);
}
