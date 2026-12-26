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
    void Push(CListDNode* node);
    void Remove(CListDNode* node);
private:
    CListDNode* phead;
};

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
    static Result Call(FunctionHandle* handle, void* data);
    static Result CallFast(FunctionHandle* handle, void* data);
    static Result Subscribe(FunctionHandle* handle, FunctionClient* client);
    static Result SubscribeFast(FunctionHandle* handle, FunctionClient* client);
    static Result Unsubscribe(FunctionHandle* handle, FunctionClient* client);
    static Result UnsubscribeFast(FunctionHandle* handle, FunctionClient* client);
private:
    Function();
    ~Function();
    Function(const Function& domain);
    Function& operator=(const Function& other);
};

class Class {
public:
    static Result CreateInstance(ClassHandle* handle, void* data, Class** instance);
    static Result CreateInstanceFast(ClassHandle* handle, void* memberData, Class** instance);
    Result Release();
    Result ReleaseFast();
    Result SetMemberData(void* data);
    Result SetMemberDataFast(void* parameters);
    Result GetRefCount(int* count);
    Result AddRef();
    Result DecRef();
    static Result SubscribeConstructor(ClassHandle* handle, ClassConstructorClient* client);
    static Result SubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client);
    static Result UnsubscribeConstructor(ClassHandle* handle, ClassConstructorClient* client);
    static Result UnsubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client);
    Result SubscribeDestructor(ClassDestructorClient* client);
    Result SubscribeDestructorFast(ClassDestructorClient* client);
    Result UnsubscribeDestructor(ClassDestructorClient* client);
    Result UnsubscribeDestructorFast(ClassDestructorClient* client);
    Result SubscribeMemberData(FunctionClient* client);
    Result SubscribeMemberDataFast(FunctionClient* client);
    Result UnsubscribeMemberData(FunctionClient* client);
    Result UnsubscribeMemberDataFast(FunctionClient* client);
private:
    Class();
    ~Class();
    Class(const Class& other);
    Class& operator=(const Class& other);
};

class GlobalVariable {
public:
    static Result Set(GlobalVariableHandle* handle, void* value);
    static Result SetFast(GlobalVariableHandle* handle, void* value);
    static Result Subscribe(GlobalVariableHandle* handle, GlobalVariableClient* client);
    static Result SubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client);
    static Result Unsubscribe(GlobalVariableHandle* handle, GlobalVariableClient* client);
    static Result UnsubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client);
private:
    GlobalVariable();
    ~GlobalVariable();
    GlobalVariable(const GlobalVariable& globalVariable);
    GlobalVariable& operator=(const GlobalVariable& other);
};

template<class Handle, class Descriptor>
Result ResolveCsisHandle(Handle* handle, const InterfaceId* id, Descriptor* descriptors, int tableOffset, int countOffset);
template<class Handle, class Descriptor>
Result ValidateCsisHandle(Handle* handle, Descriptor* expectedDescriptor);

class FunctionHandle {
public:
    FunctionHandle();
    FunctionHandle(const InterfaceId* interfaceId);
    Result Set(const InterfaceId* id);
    Result SetFast(const InterfaceId* id);
    Result Valid();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
private:
    void* mpPrivate;
    int mKey;
    FunctionHandle(const FunctionHandle& functionHandle);
    FunctionHandle& operator=(const FunctionHandle& other);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle* handle, const InterfaceId* interfaceId, Descriptor* descriptor, int tableOffset, int countOffset);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle* handle, Descriptor* descriptor);
    friend Result Function::CallFast(FunctionHandle* handle, void* data);
    friend Result Function::SubscribeFast(FunctionHandle* handle, FunctionClient* client);
    friend Result Function::UnsubscribeFast(FunctionHandle* handle, FunctionClient* client);
};
class ClassHandle {
public:
    ClassHandle();
    ClassHandle(const InterfaceId* interfaceId);
    Result Set(const InterfaceId* id);
    Result SetFast(const InterfaceId* id);
    Result Valid();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
private:
    friend struct SndRuntime::ModuleClassHandleBindings;
    void* mpPrivate;
    int mKey;
    ClassHandle(const ClassHandle& classHandle);
    ClassHandle& operator=(const ClassHandle& other);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle* handle, const InterfaceId* interfaceId, Descriptor* descriptor, int tableOffset, int countOffset);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle* handle, Descriptor* descriptor);
    friend Result Class::CreateInstanceFast(ClassHandle* handle, void* memberData, Class** instance);
    friend Result Class::SubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client);
    friend Result Class::UnsubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client);
};
class GlobalVariableHandle {
public:
    GlobalVariableHandle();
    GlobalVariableHandle(const InterfaceId* interfaceId);
    Result Set(const InterfaceId* id);
    Result SetFast(const InterfaceId* id);
    Result Valid();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
private:
    void* mpPrivate;
    int mKey;
    GlobalVariableHandle(const GlobalVariableHandle& globalVariableHandle);
    GlobalVariableHandle& operator=(const GlobalVariableHandle& other);
    template<class Handle, class Descriptor>
    friend Result ResolveCsisHandle(Handle* handle, const InterfaceId* interfaceId, Descriptor* descriptor, int tableOffset, int countOffset);
    template<class Handle, class Descriptor>
    friend Result ValidateCsisHandle(Handle* handle, Descriptor* descriptor);
    friend Result GlobalVariable::SetFast(GlobalVariableHandle* handle, void* value);
    friend Result GlobalVariable::SubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client);
    friend Result GlobalVariable::UnsubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client);
};

class System {
public:
    static Result SetAllocator(EA::Allocator::IAllocator* allocator);
    static Result GetAllocator(EA::Allocator::IAllocator** allocator);
    static Result SetAllocator(EA::Allocator::ICoreAllocator* allocator);
    static Result Init();
    static Result Restore();
    static Result Lock();
    static Result Unlock();
    static bool IsLocked();
    static Result Subscribe(void* memory);
    static Result Unsubscribe(void* memory);
    static void* Alloc(int size);
    static void Free(void* memory);
private:
    System();
    ~System();
    System(const System& system);
    System& operator=(const System& other);
    static void* AllocFast(int size);
    static void FreeFast(void* memory);
    friend void* FunctionHandle::operator new(std::size_t size);
    friend void FunctionHandle::operator delete(void* memory);
    friend void* ClassHandle::operator new(std::size_t size);
    friend void ClassHandle::operator delete(void* memory);
    friend void* GlobalVariableHandle::operator new(std::size_t size);
    friend void GlobalVariableHandle::operator delete(void* memory);
    friend Result Class::CreateInstanceFast(ClassHandle* handle, void* memberData, Class** instance);
};

}
