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
    // PC 00604090; original inline source switches 01186A84/01186D24/01187078.
    static LuaAttributes& Get() { return *fObj; }
    void BindAccessors(lua_State* state);
    void PushAttributeValue(const LuaAttribAccessInfo& access, bool forceScalar);
    void SetAttributeValue(const LuaAttribAccessInfo& access);
private:
    static LuaAttributes* fObj;
    const Attrib::Class* fGameplayClass;
    TypeToAccessorsMap fTypeAccessors;
    LuaAttributes();
    ~LuaAttributes();
    void BuildAttributeTypeTable();
};
