#pragma once
#include "../../libs/support/utility/UStandard.h"

struct lua_State;
struct LuaAttribAccessInfo;
namespace Attrib { class Class; }
struct LuaAttribAccessors
{
    void (*mPushAttrib)(const LuaAttribAccessInfo&);
    void (*mSetAttrib)(const LuaAttribAccessInfo&);
};
typedef UTL::Std::map<unsigned int, LuaAttribAccessors, _type_map> TypeToAccessorsMap;

class LuaAttributes
{
public:
    static void Init();
    static void Shutdown();

    static LuaAttributes& Get() { return *fObj; }
    void BindAccessors(lua_State* luaState);
    void PushAttributeValue(const LuaAttribAccessInfo& access, bool arrayAccess);
    void SetAttributeValue(const LuaAttribAccessInfo& access);
private:
    static LuaAttributes* fObj;
    const Attrib::Class* fGameplayClass;
    TypeToAccessorsMap fTypeAccessors;
    LuaAttributes();
    ~LuaAttributes();
    void BuildAttributeTypeTable();
};
