#pragma once
#include <cstddef>

class CListDNode {
public:
    void SetNext(CListDNode* node) { pnext = node; }
    void SetPrev(CListDNode* node) { pprev = node; }
    CListDNode* GetNext() { return pnext; }
    CListDNode* GetPrev() { return pprev; }
private:
    CListDNode *pnext, *pprev;
};
class CListDStack {
public:
    void Reset() { phead = 0; }
    CListDNode* GetHead() { return phead; }
    void Push(CListDNode*);
    void Remove(CListDNode*);
private:
    CListDNode* phead;
};

// Original Csis SDK interfaces. This shared header placement is provisional.
// The PC runtime is implemented separately; SDK code has no game-source credit.
namespace EA { namespace Allocator { class IAllocator; class ICoreAllocator; } }

namespace SndRuntime { struct ModuleClassHandleBindings; }

namespace Csis {
enum Result {
    RESULT_OK = 0, RESULT_ERR_MEM = -1, RESULT_ERR_ALLOCATE = -2,
    RESULT_ERR_HANDLEEXPIRED = -3, RESULT_ERR_UNUSED = -4,
    RESULT_ERR_NOTFOUND = -5, RESULT_ERR_UNINITIALIZED = -6,
    RESULT_ERR_ILLEGALOP = -7
};
struct InterfaceId {
    const char* pString;
    unsigned short systemCrc, interfaceCrc;
};
union Parameter { int iVal; float fVal; };
class FunctionHandle;
class ClassHandle;
class GlobalVariableHandle;
class Class;
struct FunctionClient {
    void* reserved[2];
    void (*pClientFunc)(Parameter*, void*);
    void* pClientData;
};
typedef FunctionClient MemberDataClient;
typedef FunctionClient GlobalVariableClient;
struct ClassConstructorClient {
    void* reserved[2];
    void (*pClientFunc)(Class*, Parameter*, void*);
    void* pClientData;
};
struct ClassDestructorClient {
    void* reserved[2];
    void (*pClientFunc)(Class*, void*);
    void* pClientData;
};

class Function {
public:
    static Result Call(FunctionHandle*, void*);
    static Result CallFast(FunctionHandle*, void*);
    static Result Subscribe(FunctionHandle*, FunctionClient*);
    static Result SubscribeFast(FunctionHandle*, FunctionClient*);
    static Result Unsubscribe(FunctionHandle*, FunctionClient*);
    static Result UnsubscribeFast(FunctionHandle*, FunctionClient*);
private:
    Function();
    ~Function();
    Function(const Function&);
    Function& operator=(const Function&);
};

// The original Class is an empty opaque API. Its PC instances are ClassData,
// a separate16-byte implementation type, not a pointer field invented here.
class Class {
public:
    static Result CreateInstance(ClassHandle*, void*, Class**);
    static Result CreateInstanceFast(ClassHandle*, void*, Class**);
    Result Release();
    Result ReleaseFast();
    Result SetMemberData(void*);
    Result SetMemberDataFast(void*);
    Result GetRefCount(int*);
    Result AddRef();
    Result DecRef();
    static Result SubscribeConstructor(ClassHandle*, ClassConstructorClient*);
    static Result SubscribeConstructorFast(ClassHandle*, ClassConstructorClient*);
    static Result UnsubscribeConstructor(ClassHandle*, ClassConstructorClient*);
    static Result UnsubscribeConstructorFast(ClassHandle*, ClassConstructorClient*);
    Result SubscribeDestructor(ClassDestructorClient*);
    Result SubscribeDestructorFast(ClassDestructorClient*);
    Result UnsubscribeDestructor(ClassDestructorClient*);
    Result UnsubscribeDestructorFast(ClassDestructorClient*);
    Result SubscribeMemberData(FunctionClient*);
    Result SubscribeMemberDataFast(FunctionClient*);
    Result UnsubscribeMemberData(FunctionClient*);
    Result UnsubscribeMemberDataFast(FunctionClient*);
private:
    Class();
    ~Class();
    Class(const Class&);
    Class& operator=(const Class&);
};

class GlobalVariable {
public:
    static Result Set(GlobalVariableHandle*, void*);
    static Result SetFast(GlobalVariableHandle*, void*);
    static Result Subscribe(GlobalVariableHandle*, GlobalVariableClient*);
    static Result SubscribeFast(GlobalVariableHandle*, GlobalVariableClient*);
    static Result Unsubscribe(GlobalVariableHandle*, GlobalVariableClient*);
    static Result UnsubscribeFast(GlobalVariableHandle*, GlobalVariableClient*);
private:
    GlobalVariable();
    ~GlobalVariable();
    GlobalVariable(const GlobalVariable&);
    GlobalVariable& operator=(const GlobalVariable&);
};

// These two actual native generic helpers have descriptive names. The narrow
// friend declarations restore access needed by their proved private-field
// operations; exact original template/friend syntax is not established.
template<class Handle, class Descriptor>
Result ResolveCsisHandle(Handle*, const InterfaceId*, Descriptor*, int, int);
template<class Handle, class Descriptor>
Result ValidateCsisHandle(Handle*, Descriptor*);

class FunctionHandle {
public:
    FunctionHandle();
    FunctionHandle(const InterfaceId*);
    Result Set(const InterfaceId*);
    Result SetFast(const InterfaceId*);
    Result Valid();
    static void* operator new(std::size_t);
    static void operator delete(void*);
private:
    void* mpPrivate;
    int mKey;
    FunctionHandle(const FunctionHandle&);
    FunctionHandle& operator=(const FunctionHandle&);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle*, const InterfaceId*, Descriptor*, int, int);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle*, Descriptor*);
    friend Result Function::CallFast(FunctionHandle*, void*);
    friend Result Function::SubscribeFast(FunctionHandle*, FunctionClient*);
    friend Result Function::UnsubscribeFast(FunctionHandle*, FunctionClient*);
};
class ClassHandle {
public:
    ClassHandle();
    ClassHandle(const InterfaceId*);
    Result Set(const InterfaceId*);
    Result SetFast(const InterfaceId*);
    Result Valid();
    static void* operator new(std::size_t);
    static void operator delete(void*);
private:
    friend struct SndRuntime::ModuleClassHandleBindings;
    void* mpPrivate;
    int mKey;
    ClassHandle(const ClassHandle&);
    ClassHandle& operator=(const ClassHandle&);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle*, const InterfaceId*, Descriptor*, int, int);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle*, Descriptor*);
    friend Result Class::CreateInstanceFast(ClassHandle*, void*, Class**);
    friend Result Class::SubscribeConstructorFast(ClassHandle*, ClassConstructorClient*);
    friend Result Class::UnsubscribeConstructorFast(ClassHandle*, ClassConstructorClient*);
};
class GlobalVariableHandle {
public:
    GlobalVariableHandle();
    GlobalVariableHandle(const InterfaceId*);
    Result Set(const InterfaceId*);
    Result SetFast(const InterfaceId*);
    Result Valid();
    static void* operator new(std::size_t);
    static void operator delete(void*);
private:
    void* mpPrivate;
    int mKey;
    GlobalVariableHandle(const GlobalVariableHandle&);
    GlobalVariableHandle& operator=(const GlobalVariableHandle&);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle*, const InterfaceId*, Descriptor*, int, int);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle*, Descriptor*);
    friend Result GlobalVariable::SetFast(GlobalVariableHandle*, void*);
    friend Result GlobalVariable::SubscribeFast(GlobalVariableHandle*, GlobalVariableClient*);
    friend Result GlobalVariable::UnsubscribeFast(GlobalVariableHandle*, GlobalVariableClient*);
};

class System {
public:
    static Result SetAllocator(EA::Allocator::IAllocator*);
    static Result GetAllocator(EA::Allocator::IAllocator**);
    static Result SetAllocator(EA::Allocator::ICoreAllocator*);
    static Result Init();
    static Result Restore();
    static Result Lock();
    static Result Unlock();
    static bool IsLocked();
    static Result Subscribe(void*);
    static Result Unsubscribe(void*);
    static void* Alloc(int);
    static void Free(void*);
private:
    System();
    ~System();
    System(const System&);
    System& operator=(const System&);
    static void* AllocFast(int);
    static void FreeFast(void*);
    friend void* FunctionHandle::operator new(std::size_t);
    friend void FunctionHandle::operator delete(void*);
    friend void* ClassHandle::operator new(std::size_t);
    friend void ClassHandle::operator delete(void*);
    friend void* GlobalVariableHandle::operator new(std::size_t);
    friend void GlobalVariableHandle::operator delete(void*);
    friend Result Class::CreateInstanceFast(ClassHandle*, void*, Class**);
};
static_assert(sizeof(InterfaceId) == 8 && sizeof(FunctionHandle) == 8 &&
              sizeof(ClassHandle) == 8 && sizeof(GlobalVariableHandle) == 8,
              "PC Csis identity and handles");
static_assert(sizeof(FunctionClient) == 16 && sizeof(ClassConstructorClient) == 16 &&
              sizeof(ClassDestructorClient) == 16 && sizeof(Parameter) == 4,
              "PC Csis callback contracts");
} // namespace Csis
