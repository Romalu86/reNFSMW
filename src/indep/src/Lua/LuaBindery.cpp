#include "LuaBindery.h"
#include "bMath.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "../interfaces/simables/ISimable.h"
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include "source/lstate.h"
}
#include <LuaStack.h>
static_assert(sizeof(lua_Number) == 4, "The PC Lua number ABI is float32");

#pragma bss_seg(push, ".bss$W26")
LuaBindery* LuaBindery::fObj;
#pragma bss_seg(pop)

LuaBindery& LuaBindery::Get()
{
    return *fObj;
}

// PC 006040A0: the original class has no per-instance fields.
LuaBindery::LuaBindery() {}

// PC 006040B0: original non-deleting destructor.
LuaBindery::~LuaBindery() {}

// PC 006040C0.
void LuaBindery::Init()
{
    fObj = new LuaBindery;
}

// PC 0060A1D0.
void LuaBindery::Shutdown()
{
    delete fObj;
    fObj = 0;
}

// PC 00618970.
void LuaBindery::LoadMetatable(lua_State* state, const char* name)
{
    if (luaL_newmetatable(state, name)) {
        lua_pushstring(state, "__index");
        LuaStack::PushValue(state, -2);
        LuaStack::SetTable(state);
    }
}

// PC 006189D0.
void LuaBindery::AttachMetatable(lua_State* luaState, const char* className)
{
    lua_pushstring(luaState, className);
    TObject* top = luaState->top;
    TObject* reg = registry(luaState);
    TObject* key = top - 1;
    setobj2s(top - 1, luaH_get(hvalue(reg), key));
    TObject* object = luaState->top - 2;
    TObject* meta = ttisnil(luaState->top - 1) ? defaultmeta(luaState) : luaState->top - 1;
    switch (ttype(object))
    {
    case LUA_TTABLE:
        hvalue(object)->metatable = hvalue(meta);
        break;
    case LUA_TUSERDATA:
        uvalue(object)->uv.metatable = hvalue(meta);
        break;
    }
    --luaState->top;
}

// PC 00618A40.
void LuaBindery::GetGlobalTable(lua_State* state, const char* name)
{
    if (name) {
        lua_getglobal(state, name);
        if (LuaStack::Type(state, -1) == LUA_TNIL) {
            --state->top;
            lua_newtable(state);
            lua_pushstring(state, name);
            LuaStack::PushValue(state, -2);
            LuaStack::SetGlobal(state);
        }
    }
}

// PC 00618AC0. The PC implementation performs n complete shuffling passes.
#pragma optimize("y", off)
int Table_Randomize(lua_State* state)
{
    if (LuaStack::Type(state, 1) == LUA_TTABLE) {
        const int count = luaL_getn(state, 1);
        for (int pass = count; pass > 0; --pass) {
            for (int index = 1; index < count; ++index) {
                const int other = static_cast<int>(bRandom(count)) + 1;
                if (other != index) {
                    LuaStack::GetArrayValue(state, index);
                    LuaStack::GetArrayValue(state, other);
                    LuaStack::SetArrayValue(state, index);
                    LuaStack::SetArrayValue(state, other);
                }
            }
        }
    }
    return 0;
}
#pragma optimize("", on)

// The original binding class and callback are declared in LuaBindery.cpp.
class VoidBinder
{
public:
    static int Thunk(lua_State* state);
    template<class A> class Arg1 { public: static int Thunk(lua_State* state); };
};

// PC 0060A190.
int VoidBinder::Thunk(lua_State* state)
{
    typedef void (*FuncType)();
    TObject* slot = state->base - 1;
    TObject* upvalue = clvalue(slot)->c.nupvalues >= 1 ? &clvalue(slot)->c.upvalue[0] : 0;
    FuncType function;
    if (!upvalue)
        function = 0;
    else {
        switch (ttype(upvalue)) {
        case LUA_TUSERDATA: function = reinterpret_cast<FuncType>(uvalue(upvalue) + 1); break;
        case LUA_TLIGHTUSERDATA: function = reinterpret_cast<FuncType>(pvalue(upvalue)); break;
        default: function = 0; break;
        }
    }
    function();
    return 0;
}

// PC 0061BA60; PC register allocation uses ESI for state and EDI for table.
static void BindRawFunction(lua_State* state, const char* name, lua_CFunction function, const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushFunction(state, function);
    if (table) {
        LuaStack::SetTable(state);
        --state->top;
    } else {
        LuaStack::SetGlobal(state);
    }
}

// PC 0061BAE0.
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidBinder::Thunk, 1);
    if (table) {
        LuaStack::SetTable(state);
        --state->top;
    } else {
        LuaStack::SetGlobal(state);
    }
}
// Original Parameter/ReturnValue declarations are recorded in FDR 18.
// ISimable userdata holds its keyed handle; other pointer specializations
// preserve their original direct-pointer storage.
class GRuntimeInstance;
class GRaceStatus;
class ISimable;
template<class T> class Parameter { public: static T Translate(lua_State*, unsigned int); };
template<class T> class ReturnValue { public: static int Translate(lua_State*, T); };

// PC 0060A020.
template<> __forceinline int ReturnValue<bool>::Translate(lua_State* state, bool value)
{
    LuaStack::PushBoolean(state, value);
    return 1;
}

// PC 0060A050.
template<> __forceinline int ReturnValue<float>::Translate(lua_State* state, float value)
{
    LuaStack::PushNumber(state, value);
    return 1;
}

// PC 0060A070.
template<> __forceinline int ReturnValue<int>::Translate(lua_State* state, int value)
{
    LuaStack::PushNumber(state, static_cast<lua_Number>(value));
    return 1;
}

// PC 00618780.
template<> int ReturnValue<GRuntimeInstance*>::Translate(lua_State* state, GRuntimeInstance* value)
{
    if (!value) {
        LuaStack::PushNil(state);
    } else {
        GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(LuaStack::NewUserdata(state, sizeof(value)));
        *storage = value;
        LuaStack::PushLiteral(state, "GRuntimeInstance");
        TObject* top = state->top;
        TObject* reg = registry(state);
        TObject* key = top - 1;
        setobj2s(key, luaH_get(hvalue(reg), key));
        TObject* object = state->top - 2;
        TObject* meta = ttisnil(state->top - 1) ? defaultmeta(state) : state->top - 1;
        switch (ttype(object))
        {
        case LUA_TTABLE:
            hvalue(object)->metatable = hvalue(meta);
            break;
        case LUA_TUSERDATA:
            uvalue(object)->uv.metatable = hvalue(meta);
            break;
        }
        --state->top;
    }
    return 1;
}

// PC 00618850..0061891E. Native userdata contains the instance handle,
// not the address of the ISimable interface.
template<> int ReturnValue<ISimable*>::Translate(lua_State* state, ISimable* value)
{
    if (!value) {
        LuaStack::PushNil(state);
    } else {
        HSIMABLE* storage = static_cast<HSIMABLE*>(LuaStack::NewUserdata(state, sizeof(HSIMABLE)));
        *storage = value->GetInstanceHandle();
        LuaStack::PushLiteral(state, "ISimable");
        TObject* top = state->top;
        TObject* reg = registry(state);
        TObject* key = top - 1;
        setobj2s(key, luaH_get(hvalue(reg), key));
        TObject* object = state->top - 2;
        TObject* meta = ttisnil(state->top - 1) ? defaultmeta(state) : state->top - 1;
        switch (ttype(object))
        {
        case LUA_TTABLE:
            hvalue(object)->metatable = hvalue(meta);
            break;
        case LUA_TUSERDATA:
            uvalue(object)->uv.metatable = hvalue(meta);
            break;
        }
        --state->top;
    }
    return 1;
}

// PC 0060A0A0.
TObject* ResolveLuaBindingNonpositiveIndex(lua_State* state, int index);

template<> __forceinline bool Parameter<bool>::Translate(lua_State* state, unsigned int index)
{
    const int stackIndex = static_cast<int>(index);
    const TObject* value;
    if (stackIndex > 0) {
        value = state->base + stackIndex - 1;
        if (value >= state->top)
            return false;
    } else {
        value = ResolveLuaBindingNonpositiveIndex(state, stackIndex);
    }
    return value != 0 && !l_isfalse(value);
}

// PC inline in FunctionArg1Thunk<int,int>, 00610535-00610542.
template<> __forceinline int Parameter<int>::Translate(lua_State* state, unsigned int index)
{
    return static_cast<int>(lua_tonumber(state, index));
}

// PC inline in VoidBinder::Arg1<float>::Thunk.
template<> __forceinline float Parameter<float>::Translate(lua_State* state, unsigned int index)
{
    return lua_tonumber(state, index);
}

// PC 00618920.
template<> __forceinline const char* Parameter<const char*>::Translate(lua_State* state, unsigned int index)
{
    const int stackIndex = static_cast<int>(index);
    TObject* value;
    if (stackIndex > 0) {
        value = state->base + stackIndex - 1;
        if (value >= state->top)
            return 0;
    } else {
        value = ResolveLuaBindingNonpositiveIndex(state, stackIndex);
    }
    if (!value || (!ttisstring(value) && !luaV_tostring(state,value)))
        return 0;
    return svalue(value);
}

__forceinline void* GetLuaBindingUserdataValue(const TObject* value)
{
    if (!value)
        return 0;
    switch (ttype(value)) {
    case LUA_TUSERDATA:
        return uvalue(value) + 1;
    case LUA_TLIGHTUSERDATA:
        return pvalue(value);
    default:
        return 0;
    }
}

__forceinline void* GetLuaBindingFunctionStorage(lua_State* state)
{
    const TObject* value = LuaStack::NegativeIndex(state, lua_upvalueindex(1));
    return GetLuaBindingUserdataValue(value);
}

__forceinline void* GetLuaBindingArgumentStorage(lua_State* state, unsigned int index)
{
    const int stackIndex = static_cast<int>(index);
    const TObject* value;
    if (stackIndex > 0) {
        value = state->base + stackIndex - 1;
        if (value >= state->top)
            return 0;
    } else {
        value = ResolveLuaBindingNonpositiveIndex(state, stackIndex);
    }
    return GetLuaBindingUserdataValue(value);
}

// PC inline in VoidBinder::Arg1<GRuntimeInstance*>::Thunk, 0060D005-0060D02C.
template<> __forceinline GRuntimeInstance* Parameter<GRuntimeInstance*>::Translate(lua_State* state, unsigned int index)
{
    GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(GetLuaBindingArgumentStorage(state, index));
    return storage ? *storage : 0;
}

// PC inline in VoidMethodBinder<GRaceStatus>::ThunkMethod, 0060D215-0060D23A.
template<> __forceinline GRaceStatus* Parameter<GRaceStatus*>::Translate(lua_State* state, unsigned int index)
{
    GRaceStatus** storage = static_cast<GRaceStatus**>(GetLuaBindingArgumentStorage(state, index));
    return storage ? *storage : 0;
}

// PC inline in the ISimable binding thunks. The original Instanceable
// lookup keeps a null/missing handle distinct from a stale interface address.
template<> __forceinline ISimable* Parameter<ISimable*>::Translate(lua_State* state, unsigned int index)
{
    HSIMABLE* storage = static_cast<HSIMABLE*>(GetLuaBindingArgumentStorage(state, index));
    return storage ? ISimable::FindInstance(*storage) : 0;
}

// PC inline common tail in BindRawFunction, 0061BA98-0061BAD9.
__forceinline void LuaBindery::SetInGlobalTable(lua_State* state, const char* table)
{
    if (table) {
        LuaStack::SetTable(state);
        --state->top;
    } else {
        LuaStack::SetGlobal(state);
    }
}

// One source definition; all PC argument-type instantiations are catalogued separately.
template<class A> int VoidBinder::Arg1<A>::Thunk(lua_State* state)
{
    typedef void (*FuncType)(A);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument = Parameter<A>::Translate(state, 1);
    function(argument);
    return 0;
}

template<class R> class Binder
{
public:
    static int Thunk(lua_State* state)
    {
        typedef R (*FuncType)();
        FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
        return ReturnValue<R>::Translate(state, function());
    }
};

template<class A, class B> int VoidFunctionArg2Thunk(lua_State* state)
{
    typedef void (*FuncType)(A, B);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    B argument2 = Parameter<B>::Translate(state, 2);
    function(argument1, argument2);
    return 0;
}

template<class A, class B, class C> int VoidFunctionArg3Thunk(lua_State* state)
{
    typedef void (*FuncType)(A, B, C);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    B argument2 = Parameter<B>::Translate(state, 2);
    C argument3 = Parameter<C>::Translate(state, 3);
    function(argument1, argument2, argument3);
    return 0;
}

template<class A, class B, class C, class D> int VoidFunctionArg4Thunk(lua_State* state)
{
    typedef void (*FuncType)(A, B, C, D);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    B argument2 = Parameter<B>::Translate(state, 2);
    C argument3 = Parameter<C>::Translate(state, 3);
    D argument4 = Parameter<D>::Translate(state, 4);
    function(argument1, argument2, argument3, argument4);
    return 0;
}

template<class A, class B, class C, class D, class E, class F> int VoidFunctionArg6Thunk(lua_State* state)
{
    typedef void (*FuncType)(A, B, C, D, E, F);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    B argument2 = Parameter<B>::Translate(state, 2);
    C argument3 = Parameter<C>::Translate(state, 3);
    D argument4 = Parameter<D>::Translate(state, 4);
    E argument5 = Parameter<E>::Translate(state, 5);
    F argument6 = Parameter<F>::Translate(state, 6);
    function(argument1, argument2, argument3, argument4, argument5, argument6);
    return 0;
}

template<class R, class A> int FunctionArg1Thunk(lua_State* state)
{
    typedef R (*FuncType)(A);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    return ReturnValue<R>::Translate(state, function(argument1));
}

template<class R, class A, class B> int FunctionArg2Thunk(lua_State* state)
{
    typedef R (*FuncType)(A, B);
    FuncType function = reinterpret_cast<FuncType>(GetLuaBindingFunctionStorage(state));
    A argument1 = Parameter<A>::Translate(state, 1);
    B argument2 = Parameter<B>::Translate(state, 2);
    return ReturnValue<R>::Translate(state, function(argument1, argument2));
}

template<class A>
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(A), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidBinder::Arg1<A>::Thunk, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class A, class B>
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(A, B), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidFunctionArg2Thunk<A, B>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class A, class B, class C>
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(A, B, C), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidFunctionArg3Thunk<A, B, C>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class A, class B, class C, class D>
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(A, B, C, D), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidFunctionArg4Thunk<A, B, C, D>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class A, class B, class C, class D, class E, class F>
static void BindVoidFunction(lua_State* state, const char* name, void (*function)(A, B, C, D, E, F), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &VoidFunctionArg6Thunk<A, B, C, D, E, F>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class R>
static void BindFunction(lua_State* state, const char* name, R (*function)(), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &Binder<R>::Thunk, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class R, class A>
static void BindFunction(lua_State* state, const char* name, R (*function)(A), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &FunctionArg1Thunk<R, A>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

template<class R, class A, class B>
static void BindFunction(lua_State* state, const char* name, R (*function)(A, B), const char* table)
{
    LuaBindery::GetGlobalTable(state, table);
    lua_pushstring(state, name);
    LuaStack::PushPointer(state, reinterpret_cast<void*>(function));
    lua_pushcclosure(state, &FunctionArg2Thunk<R, A, B>, 1);
    LuaBindery::SetInGlobalTable(state, table);
}

// PC 0061ADF0: the singleton pointer is stored in full userdata.
template<class C>
static void BindSingleton(lua_State* state, const char* name, C* instance, const char* type)
{
    lua_pushstring(state, name);
    C** storage = static_cast<C**>(LuaStack::NewUserdata(state, sizeof(instance)));
    *storage = instance;
    LuaBindery::LoadMetatable(state, type);
    LuaStack::SetMetatable(state, state->top - 2);
    LuaStack::SetGlobal(state);
}

// Member pointers are compiler-owned values stored using their original sizeof expression.
template<class C> class VoidMethodBinder
{
public:
    static int ThunkMethod(lua_State* state)
    {
        typedef void (C::*FuncType)();
        FuncType* method = static_cast<FuncType*>(GetLuaBindingFunctionStorage(state));
        C* instance = Parameter<C*>::Translate(state, 1);
        (instance->*(*method))();
        return 0;
    }
    template<class A> class Arg1
    {
    public:
        static int ThunkMethod(lua_State* state)
        {
            typedef void (C::*FuncType)(A);
            FuncType* method = static_cast<FuncType*>(GetLuaBindingFunctionStorage(state));
            C* instance = Parameter<C*>::Translate(state, 1);
            A argument = Parameter<A>::Translate(state, 2);
            (instance->*(*method))(argument);
            return 0;
        }
    };
};

template<class R, class C> class MethodBinder
{
public:
    static int ThunkMethod(lua_State* state)
    {
        typedef R (C::*FuncType)() const;
        FuncType* method = static_cast<FuncType*>(GetLuaBindingFunctionStorage(state));
        C* instance = Parameter<C*>::Translate(state, 1);
        return ReturnValue<R>::Translate(state, (instance->*(*method))());
    }
};

template<class C, class A, class B> int VoidMethodArg2Thunk(lua_State* state)
{
    typedef void (C::*FuncType)(A, B);
    FuncType* method = static_cast<FuncType*>(GetLuaBindingFunctionStorage(state));
    C* instance = Parameter<C*>::Translate(state, 1);
    A argument1 = Parameter<A>::Translate(state, 2);
    B argument2 = Parameter<B>::Translate(state, 3);
    (instance->*(*method))(argument1, argument2);
    return 0;
}

template<class C>
static void BindVoidMethod(lua_State* state, const char* name, const char* type, void (C::*method)())
{
    typedef void (C::*FuncType)();
    LuaBindery::LoadMetatable(state, type);
    lua_pushstring(state, name);
    FuncType* storage = static_cast<FuncType*>(LuaStack::NewUserdata(state, sizeof(method)));
    *storage = method;
    lua_pushcclosure(state, &VoidMethodBinder<C>::ThunkMethod, 1);
    LuaStack::SetTable(state);
    --state->top;
}

template<class C, class A>
static void BindVoidMethod(lua_State* state, const char* name, const char* type, void (C::*method)(A))
{
    typedef void (C::*FuncType)(A);
    LuaBindery::LoadMetatable(state, type);
    lua_pushstring(state, name);
    FuncType* storage = static_cast<FuncType*>(LuaStack::NewUserdata(state, sizeof(method)));
    *storage = method;
    lua_pushcclosure(state, &VoidMethodBinder<C>::template Arg1<A>::ThunkMethod, 1);
    LuaStack::SetTable(state);
    --state->top;
}

template<class C, class A, class B>
static void BindVoidMethod(lua_State* state, const char* name, const char* type, void (C::*method)(A, B))
{
    typedef void (C::*FuncType)(A, B);
    LuaBindery::LoadMetatable(state, type);
    lua_pushstring(state, name);
    FuncType* storage = static_cast<FuncType*>(LuaStack::NewUserdata(state, sizeof(method)));
    *storage = method;
    lua_pushcclosure(state, &VoidMethodArg2Thunk<C, A, B>, 1);
    LuaStack::SetTable(state);
    --state->top;
}

template<class R, class C>
static void BindMethod(lua_State* state, const char* name, const char* type, R (C::*method)() const)
{
    typedef R (C::*FuncType)() const;
    LuaBindery::LoadMetatable(state, type);
    lua_pushstring(state, name);
    FuncType* storage = static_cast<FuncType*>(LuaStack::NewUserdata(state, sizeof(method)));
    *storage = method;
    lua_pushcclosure(state, &MethodBinder<R, C>::ThunkMethod, 1);
    LuaStack::SetTable(state);
    --state->top;
}

// Declarations of the actual callbacks registered by the PC binding table.
void Activity_Run(GRuntimeInstance* instance);
void Activity_Suspend(GRuntimeInstance* instance);
void Audio_SetFlag(const char* flagName,bool value);
bool Audio_IsCopSpeechPlaying();
void MiniMap_AddEngagedRace(GRuntimeInstance* instance);
int Bin_GetNumChallengesPassed(int number);
int Bin_GetNumRacesWon(int number);
int Math_RandomInt(int range);
void Camera_SetGenericCamera(const char* groupName,const char* trackName);
void NIS_Play(GRuntimeInstance* startMarker,const char* animName,const char* animType,int cameraTrack,const char* preMovie,const char* postMovie);
void Movie_PlayHackE3FMV();
void Debug_Print(const char* message);
void Debug_PrintInstance(GRuntimeInstance* inst);
void Debug_ShowScreenMessage(const char* message, float seconds);
void Demo_SetRaceCompleteForFE(GRuntimeInstance*);
void Demo_StorePursuitRepForFE(GRuntimeInstance*);
void HUD_ShowMessage(const char* languageString);
void HUD_ShowTimeExtension(float seconds);
void Game_SabotageEngine(ISimable* who, float time);
void Game_BlowEngine(ISimable* who);
void Game_DetachCameraFromRacer(ISimable* simable);
void Game_ChallengeComplete(ISimable* simable);
void Game_ClearAIControl(int index);
void Game_ForceAIControl(int index);
void Game_InitRacers(GRuntimeInstance* marker);
void Game_WarpPlayerToTrigger(GRuntimeInstance* marker);
void Game_ResetTrigger(GRuntimeInstance* instance);
void Game_SetPlayerStartPosition(GRuntimeInstance* startMarker);
void Game_SetRacerGoal(int racerLuaIndex, GRuntimeInstance* goalTrigger);
void Game_SetRacerLapsLeft(int racer, int);
void Game_KnockoutRacer(ISimable* simable);
void Game_NotifyRacePlacement(GRuntimeInstance* instance, ISimable* simable, int placement);
void Game_NotifySpeedTrapTriggered(GRuntimeInstance* activity, GRuntimeInstance* trigger, ISimable* simable, float speed);
void Game_NotifyCheckpointReached(ISimable* simable, int checkpoint);
void Game_NotifyLapFinished(ISimable* simable, int lap);
void Game_NotifyRaceFinished(ISimable* simable);
void Game_SetRaceActivity(GRuntimeInstance* activity);
void Game_StartRace(GRuntimeInstance* instance);
void Game_StartRaceTimers();
void Game_SaveStartPositions();
void Game_RestoreStartPositions();
void Game_EnterPostRaceFlow();
bool FE_ShowOnlinePostRaceScreen();
void Game_SetCopsEnabled(bool);
void Game_NoNewPursuitsOrCops();
void Game_ForcePursuitStart(int minimumHeat);
void Game_EnterEngagableTrigger(GRuntimeInstance* instance);
void Game_ExitEngagableTrigger(GRuntimeInstance* instance);
void Game_EnterGateZone(GRuntimeInstance* zoneTrigger, const char* zoneType);
void Game_ExitGateZone(GRuntimeInstance* zoneTrigger, const char* zoneType);
void Game_ShowRaceOverSummary();
void Game_HideRaceOverSummary();
void Game_SetTrafficSpeed(GRuntimeInstance* instance, float speed, float highwaySpeed);
void Game_SpawnCop(GRuntimeInstance* marker, const char* vehicleName, bool inPursuit, bool roadBlock);
void Game_SpawnCharacter(GRuntimeInstance* character, GRuntimeInstance* marker, GRuntimeInstance* target, float speed);
void Game_UnspawnCharacter(GRuntimeInstance* instance);
void Game_SendCharacterStimulus(GRuntimeInstance* characterInst, const char* stimulus);
void Game_JackKnife(GRuntimeInstance* instance);
void Game_SetAllStaging(bool staging);
void Game_ShowPauseMenu();
void Game_AwardCash(ISimable* simable, float cash);
void Game_AwardPoints(ISimable* simable, float points);
void Game_ChallengeCompleted();
void Game_UnlockRace(GRuntimeInstance* activityInstance);
void Game_NotifyCountdownDone();
void Game_ResetCopsForRestart();
void PcLuaShowTriggerIcon(GRuntimeInstance* instance);
void PcLuaHideTriggerIcon(GRuntimeInstance* instance);
void Game_WarpToMarkerWhenRoaming(GRuntimeInstance* marker);
void PcLuaDoSpecialFinalization(GRuntimeInstance* instance);
bool Game_IsActiveSpeedTrap(GRuntimeInstance* trapTrigger);
bool Game_IsActiveMenuGate(GRuntimeInstance* instance);
float Game_GetSimTime();
int Game_GetRacerIndex(ISimable* simable);
ISimable* Game_GetRacerElement(int racer);
ISimable* Game_GetPlayerElement(int index);
GRuntimeInstance* Game_GetRacerCharacter(int racer);
int Game_GetNumRacers();
float Game_GetSimableSpeedKmh(ISimable* simable);
bool Game_RacerIsHuman(int racerLuaIndex);
bool PcLuaPlayerIsLocal(ISimable* simable);
bool Game_IsRaceCompleted(GRuntimeInstance* instance);
bool Game_IsRaceUnlocked(GRuntimeInstance* instance);
bool Game_IsOnlineGame();
bool Game_IsLANGame();
bool Game_AllRacersDone();
bool PcLuaAllHumanPlayersDone();
float Game_SimableDistance(ISimable* simable, GRuntimeInstance* instance);
float Game_SimableAngle(ISimable* simable, GRuntimeInstance* instance);
bool Game_AllowEngageEvents();
bool Game_AllowMenuGates();
bool Game_AllowEngageSafehouse();
bool PcLuaDoSpecialSetup(GRuntimeInstance* instance);
bool Platform_IsNextGen();
int Game_GetPlayerBounty();
void Game_AwardPlayerBounty(int amount);
void Game_JumpToCarLot();
void Game_AbandonRace();
void Game_JumpToSafeHouse();
void Game_SetTimer(const char* name, float duration);
void Game_KillTimer(const char* name);
void Game_ShowGPS(bool show);
void Game_NavigatePlayerTo(GRuntimeInstance* goalTrigger, GRuntimeInstance* realTarget, float maxDeviation, bool engage);
void Debug_Assert(bool, const char*);
void Game_NotifyFinished(GRuntimeInstance* instance);
bool Game_SkipCareerIntro();
void Game_SetChanceOfRain(float chance);
void Game_DoFade();
void Game_IntroduceRival();
void Game_PlayTutorial();
void Game_DoSafeHouseIntro(GRuntimeInstance* marker);
void Game_DoZoneMenuAction(GRuntimeInstance* instance);
bool PcLuaSetCurrentTimeOfDay(GRuntimeInstance* activity);
void PcLuaReloadWorld(GRuntimeInstance* instance);
bool Game_IsCareerMode();
bool PcLuaIsSplitScreen();
void Game_SetHasRapSheet();
void Game_SetWorldHeat(float heat);
void FE_ShowWinningPostRaceScreen();
void FE_ShowLosingPostRaceScreen();
void PcLuaPreventPlayerBeingBusted();
int PcLuaCalculateRanking(ISimable* currentSimable, int fallback);

// Native 0061E750..0061F0F2. Keep all 143 registrations in their PC order.
void LuaBindery::BindToGameCode(lua_State* luaState)
{
    BindRawFunction(luaState, "Randomize", &Table_Randomize, "Table");
    BindVoidFunction(luaState, "Run", &Activity_Run, "Activity");
    BindVoidFunction(luaState, "Suspend", &Activity_Suspend, "Activity");
    BindVoidFunction(luaState, "SetFlag", &Audio_SetFlag, "Audio");
    BindFunction(luaState, "IsCopSpeechPlaying", &Audio_IsCopSpeechPlaying, "Audio");
    BindVoidFunction(luaState, "AddEngagedRace", &MiniMap_AddEngagedRace, "MiniMap");
    BindFunction(luaState, "GetNumChallengesPassed", &Bin_GetNumChallengesPassed, "Bin");
    BindFunction(luaState, "GetNumRacesWon", &Bin_GetNumRacesWon, "Bin");
    BindFunction(luaState, "RandomInt", &Math_RandomInt, "Math");
    BindVoidFunction(luaState, "SetGenericCamera", &Camera_SetGenericCamera, "Camera");
    BindVoidFunction(luaState, "Play", &NIS_Play, "NIS");
    BindVoidFunction(luaState, "PlayHackE3FMV", &Movie_PlayHackE3FMV, "Movie");
    BindVoidFunction(luaState, "Print", &Debug_Print, "Debug");
    BindVoidFunction(luaState, "PrintInstance", &Debug_PrintInstance, "Debug");
    BindVoidFunction(luaState, "ShowScreenMessage", &Debug_ShowScreenMessage, "Debug");
    BindVoidFunction(luaState, "SetRaceCompleteForFE", &Demo_SetRaceCompleteForFE, "Demo");
    BindVoidFunction(luaState, "StorePursuitRepForFE", &Demo_StorePursuitRepForFE, "Demo");
    BindVoidFunction(luaState, "ShowMessage", &HUD_ShowMessage, "HUD");
    BindVoidFunction(luaState, "ShowTimeExtension", &HUD_ShowTimeExtension, "HUD");
    BindVoidFunction(luaState, "SabotageEngine", &Game_SabotageEngine, "Game");
    BindVoidFunction(luaState, "BlowEngine", &Game_BlowEngine, "Game");
    BindVoidFunction(luaState, "DetachCameraFromRacer", &Game_DetachCameraFromRacer, "Game");
    BindVoidFunction(luaState, "ChallengeComplete", &Game_ChallengeComplete, "Game");
    BindVoidFunction(luaState, "ClearAIControl", &Game_ClearAIControl, "Game");
    BindVoidFunction(luaState, "ForceAIControl", &Game_ForceAIControl, "Game");
    BindVoidFunction(luaState, "InitRacers", &Game_InitRacers, "Game");
    BindVoidFunction(luaState, "WarpPlayerToTrigger", &Game_WarpPlayerToTrigger, "Game");
    BindVoidFunction(luaState, "ResetTrigger", &Game_ResetTrigger, "Game");
    BindVoidFunction(luaState, "SetPlayerStartPosition", &Game_SetPlayerStartPosition, "Game");
    BindVoidFunction(luaState, "SetRacerGoal", &Game_SetRacerGoal, "Game");
    BindVoidFunction(luaState, "SetRacerLapsLeft", &Game_SetRacerLapsLeft, "Game");
    BindVoidFunction(luaState, "KnockoutRacer", &Game_KnockoutRacer, "Game");
    BindVoidFunction(luaState, "TotalRacer", &Game_KnockoutRacer, "Game");
    BindVoidFunction(luaState, "NotifyRacePlacement", &Game_NotifyRacePlacement, "Game");
    BindVoidFunction(luaState, "NotifySpeedTrapTriggered", &Game_NotifySpeedTrapTriggered, "Game");
    BindVoidFunction(luaState, "NotifyCheckpointReached", &Game_NotifyCheckpointReached, "Game");
    BindVoidFunction(luaState, "NotifyLapFinished", &Game_NotifyLapFinished, "Game");
    BindVoidFunction(luaState, "NotifyRaceFinished", &Game_NotifyRaceFinished, "Game");
    BindVoidFunction(luaState, "SetRaceActivity", &Game_SetRaceActivity, "Game");
    BindVoidFunction(luaState, "StartRace", &Game_StartRace, "Game");
    BindVoidFunction(luaState, "StartRaceTimers", &Game_StartRaceTimers, "Game");
    BindVoidFunction(luaState, "SaveStartPositions", &Game_SaveStartPositions, "Game");
    BindVoidFunction(luaState, "RestoreStartPositions", &Game_RestoreStartPositions, "Game");
    BindVoidFunction(luaState, "EnterPostRaceFlow", &Game_EnterPostRaceFlow, "Game");
    BindFunction(luaState, "ShowOnlinePostRaceScreen", &FE_ShowOnlinePostRaceScreen, "Game");
    BindVoidFunction(luaState, "SetCopsEnabled", &Game_SetCopsEnabled, "Game");
    BindVoidFunction(luaState, "NoNewPursuitsOrCops", &Game_NoNewPursuitsOrCops, "Game");
    BindVoidFunction(luaState, "ForcePursuitStart", &Game_ForcePursuitStart, "Game");
    BindVoidFunction(luaState, "EnterEngagableTrigger", &Game_EnterEngagableTrigger, "Game");
    BindVoidFunction(luaState, "ExitEngagableTrigger", &Game_ExitEngagableTrigger, "Game");
    BindVoidFunction(luaState, "EnterGateZone", &Game_EnterGateZone, "Game");
    BindVoidFunction(luaState, "ExitGateZone", &Game_ExitGateZone, "Game");
    BindVoidFunction(luaState, "ShowRaceOverSummary", &Game_ShowRaceOverSummary, "Game");
    BindVoidFunction(luaState, "HideRaceOverSummary", &Game_HideRaceOverSummary, "Game");
    BindVoidFunction(luaState, "SetTrafficSpeed", &Game_SetTrafficSpeed, "Game");
    BindVoidFunction(luaState, "SpawnCop", &Game_SpawnCop, "Game");
    BindVoidFunction(luaState, "SpawnCharacter", &Game_SpawnCharacter, "Game");
    BindVoidFunction(luaState, "UnspawnCharacter", &Game_UnspawnCharacter, "Game");
    BindVoidFunction(luaState, "SendCharacterStimulus", &Game_SendCharacterStimulus, "Game");
    BindVoidFunction(luaState, "JackKnife", &Game_JackKnife, "Game");
    BindVoidFunction(luaState, "SetAllStaging", &Game_SetAllStaging, "Game");
    BindVoidFunction(luaState, "ShowPauseMenu", &Game_ShowPauseMenu, "Game");
    BindVoidFunction(luaState, "AwardCash", &Game_AwardCash, "Game");
    BindVoidFunction(luaState, "AwardPoints", &Game_AwardPoints, "Game");
    BindVoidFunction(luaState, "ChallengeCompleted", &Game_ChallengeCompleted, "Game");
    BindVoidFunction(luaState, "UnlockRace", &Game_UnlockRace, "Game");
    BindVoidFunction(luaState, "NotifyCountdownDone", &Game_NotifyCountdownDone, "Game");
    BindVoidFunction(luaState, "ResetCopsForRestart", &Game_ResetCopsForRestart, "Game");
    BindVoidFunction(luaState, "ShowTriggerIcon", &PcLuaShowTriggerIcon, "Game");
    BindVoidFunction(luaState, "HideTriggerIcon", &PcLuaHideTriggerIcon, "Game");
    BindVoidFunction(luaState, "WarpToMarkerWhenRoaming", &Game_WarpToMarkerWhenRoaming, "Game");
    BindVoidFunction(luaState, "DoSpecialFinalization", &PcLuaDoSpecialFinalization, "Game");
    BindFunction(luaState, "IsActiveSpeedTrap", &Game_IsActiveSpeedTrap, "Game");
    BindFunction(luaState, "IsActiveMenuGate", &Game_IsActiveMenuGate, "Game");
    BindFunction(luaState, "GetSimTime", &Game_GetSimTime, "Game");
    BindFunction(luaState, "GetRacerIndex", &Game_GetRacerIndex, "Game");
    BindFunction(luaState, "GetRacerElement", &Game_GetRacerElement, "Game");
    BindFunction(luaState, "GetPlayerElement", &Game_GetPlayerElement, "Game");
    BindFunction(luaState, "GetRacerCharacter", &Game_GetRacerCharacter, "Game");
    BindFunction(luaState, "GetNumRacers", &Game_GetNumRacers, "Game");
    BindFunction(luaState, "GetSimableSpeedKmh", &Game_GetSimableSpeedKmh, "Game");
    BindFunction(luaState, "RacerIsHuman", &Game_RacerIsHuman, "Game");
    BindFunction(luaState, "PlayerIsLocal", &PcLuaPlayerIsLocal, "Game");
    BindFunction(luaState, "IsRaceCompleted", &Game_IsRaceCompleted, "Game");
    BindFunction(luaState, "IsRaceUnlocked", &Game_IsRaceUnlocked, "Game");
    BindFunction(luaState, "IsOnlineGame", &Game_IsOnlineGame, "Game");
    BindFunction(luaState, "IsLANGame", &Game_IsLANGame, "Game");
    BindFunction(luaState, "AllRacersDone", &Game_AllRacersDone, "Game");
    BindFunction(luaState, "AllHumanPlayersDone", &PcLuaAllHumanPlayersDone, "Game");
    BindFunction(luaState, "SimableDistance", &Game_SimableDistance, "Game");
    BindFunction(luaState, "SimableAngle", &Game_SimableAngle, "Game");
    BindFunction(luaState, "AllowEngageEvents", &Game_AllowEngageEvents, "Game");
    BindFunction(luaState, "AllowMenuGates", &Game_AllowMenuGates, "Game");
    BindFunction(luaState, "AllowEngageSafehouse", &Game_AllowEngageSafehouse, "Game");
    BindFunction(luaState, "DoSpecialSetup", &PcLuaDoSpecialSetup, "Game");
    BindFunction(luaState, "IsNextGen", &Platform_IsNextGen, "Platform");
    BindSingleton(luaState, "RaceStatus", &GRaceStatus::Get(), "GRaceStatus");
    BindVoidMethod(luaState, "ClearRacers", "GRaceStatus", &GRaceStatus::ClearRacers);
    BindVoidMethod(luaState, "AddRacer", "GRaceStatus", &GRaceStatus::AddRacer);
    BindVoidMethod(luaState, "AddAvailableEventToMap", "GRaceStatus", &GRaceStatus::AddAvailableEventToMap);
    BindVoidMethod(luaState, "AddSpeedTrapToMap", "GRaceStatus", &GRaceStatus::AddSpeedTrapToMap);
    BindVoidMethod(luaState, "ClearCheckpoints", "GRaceStatus", &GRaceStatus::ClearCheckpoints);
    BindVoidMethod(luaState, "AddCheckpoint", "GRaceStatus", &GRaceStatus::AddCheckpoint);
    BindVoidMethod(luaState, "SetNextCheckpointPos", "GRaceStatus", &GRaceStatus::SetNextCheckpointPos);
    BindVoidMethod(luaState, "SetRoaming", "GRaceStatus", &GRaceStatus::SetRoaming);
    BindVoidMethod(luaState, "SetIsLoading", "GRaceStatus", &GRaceStatus::SetIsLoading);
    BindVoidMethod(luaState, "EnterSuddenDeath", "GRaceStatus", &GRaceStatus::EnterSuddenDeath);
    BindVoidMethod(luaState, "AwardBonusTime", "GRaceStatus", &GRaceStatus::AwardBonusTime);
    BindVoidMethod(luaState, "SetActivelyRacing", "GRaceStatus", &GRaceStatus::SetActivelyRacing);
    BindVoidMethod(luaState, "SetTaskTime", "GRaceStatus", &GRaceStatus::SetTaskTime);
    BindVoidMethod(luaState, "DisableBarriers", "GRaceStatus", &GRaceStatus::DisableBarriers);
    BindVoidMethod(luaState, "EnableBinBarriers", "GRaceStatus", &GRaceStatus::EnableBinBarriers);
    BindVoidMethod(luaState, "NotifyScriptWhenLoaded", "GRaceStatus", &GRaceStatus::NotifyScriptWhenLoaded);
    BindVoidMethod(luaState, "SetHasBeenWon", "GRaceStatus", &GRaceStatus::SetHasBeenWon);
    BindFunction(luaState, "GetPlayerBounty", &Game_GetPlayerBounty, "Game");
    BindVoidFunction(luaState, "AwardPlayerBounty", &Game_AwardPlayerBounty, "Game");
    BindVoidFunction(luaState, "JumpToCarLot", &Game_JumpToCarLot, "Game");
    BindVoidFunction(luaState, "AbandonRace", &Game_AbandonRace, "Game");
    BindVoidFunction(luaState, "JumpToSafeHouse", &Game_JumpToSafeHouse, "Game");
    BindMethod(luaState, "IsPlayer", "ISimable", &ISimable::IsPlayer);
    BindVoidFunction(luaState, "SetTimer", &Game_SetTimer, "Game");
    BindVoidFunction(luaState, "KillTimer", &Game_KillTimer, "Game");
    BindVoidFunction(luaState, "ShowGPS", &Game_ShowGPS, "Game");
    BindVoidFunction(luaState, "NavigatePlayerTo", &Game_NavigatePlayerTo, "Game");
    BindVoidFunction(luaState, "Assert", &Debug_Assert, "Debug");
    BindVoidFunction(luaState, "NotifyActivityFinsihed", &Game_NotifyFinished, "Game");
    BindFunction(luaState, "SkipCareerIntro", &Game_SkipCareerIntro, "Game");
    BindVoidFunction(luaState, "SetChanceOfRain", &Game_SetChanceOfRain, "Game");
    BindVoidFunction(luaState, "Fade", &Game_DoFade, "Game");
    BindVoidFunction(luaState, "IntroduceRival", &Game_IntroduceRival, "Game");
    BindVoidFunction(luaState, "PlayTutorial", &Game_PlayTutorial, "Game");
    BindVoidFunction(luaState, "DoSafeHouseIntro", &Game_DoSafeHouseIntro, "Game");
    BindVoidFunction(luaState, "DoZoneMenuAction", &Game_DoZoneMenuAction, "Game");
    BindFunction(luaState, "SetCurrentTimeOfDay", &PcLuaSetCurrentTimeOfDay, "Game");
    BindVoidFunction(luaState, "ReloadWorld", &PcLuaReloadWorld, "Game");
    BindFunction(luaState, "IsCareerMode", &Game_IsCareerMode, "Game");
    BindFunction(luaState, "IsSplitScreen", &PcLuaIsSplitScreen, "Game");
    BindVoidFunction(luaState, "SetHasRapSheet", &Game_SetHasRapSheet, "Game");
    BindVoidFunction(luaState, "SetWorldHeat", &Game_SetWorldHeat, "Game");
    BindVoidFunction(luaState, "ShowWinningPostRaceScreen", &FE_ShowWinningPostRaceScreen, "Game");
    BindVoidFunction(luaState, "ShowLosingPostRaceScreen", &FE_ShowLosingPostRaceScreen, "Game");
    BindVoidFunction(luaState, "PreventPlayerBeingBusted", &PcLuaPreventPlayerBeingBusted, "Game");
    BindFunction(luaState, "CalculateRanking", &PcLuaCalculateRanking, "Game");
}

TObject* ResolveLuaBindingNonpositiveIndex(lua_State* state, int index)
{
    if (index > LUA_REGISTRYINDEX)
        return state->top + index;
    if (index == LUA_GLOBALSINDEX)
        return gt(state);
    if (index == LUA_REGISTRYINDEX)
        return registry(state);
    Closure* closure = clvalue(state->base - 1);
    const int upvalue = LUA_GLOBALSINDEX - index;
    return upvalue <= closure->c.nupvalues ? &closure->c.upvalue[upvalue - 1] : 0;
}
