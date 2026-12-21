#include "CsisRuntime.hpp"
#include "CSISAllocator.h"
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <new>

// Native Csis SDK runtime. Original source/type names come from the supplied
// debug; operations come only from the PC. Combined placement is provisional.

// PC 0081962E..00819648 and00819648..00819670.
void CListDStack::Push(CListDNode* node)
{
    node->SetPrev(0);
    node->SetNext(phead);
    if (phead) phead->SetPrev(node);
    phead = node;
}
void CListDStack::Remove(CListDNode* node)
{
    if (node == phead) phead = phead->GetNext();
    CListDNode* previous = node->GetPrev();
    if (previous) previous->SetNext(node->GetNext());
    CListDNode* next = node->GetNext();
    if (next) next->SetPrev(node->GetPrev());
}

namespace CsisDef {
union Parameter { int intVal; float floatVal; };
struct CrcAndKey { short crc, key; };
struct FunctionDesc {
    CListDStack clients;
    const char* pStringId;
    union { CrcAndKey crcAndKey; int key; } u;
};
typedef FunctionDesc ClassDesc;
struct GlobalVariableDesc {
    CListDStack clients;
    Parameter curVal;
    const char* pStringId;
    union { CrcAndKey crcAndKey; int key; } u;
};
struct SystemDesc {
    char id[4];
    unsigned char ver, verCsisxMajor, verCsisxMinor, verCsisxPatch;
    unsigned char platform, resolved;
    unsigned short numFunctions, numClasses, numGlobalVariables;
    short crc;
    char pad[2]; // Original serialized member, present in the raw declaration.
    FunctionDesc* pFunctionDesc;
    ClassDesc* pClassDesc;
    GlobalVariableDesc* pGlobalVariableDesc;
    CListDNode linkNode;
};
static_assert(sizeof(FunctionDesc) == 12 && sizeof(GlobalVariableDesc) == 16 &&
              sizeof(SystemDesc) == 40 && offsetof(SystemDesc, linkNode) == 32,
              "PC Csis serialized descriptors");
}

namespace Csis {
bool gIsAllocSet;
EA::Allocator::IAllocator* gpAllocator;
EA::Allocator::ICoreAllocator* gpCoreAllocator;
bool gIsAllocatorCreated, gIsCoreAllocatorCreated, gIsInited;
static short gUniqueKeyId;
CListDStack gSystems;
HANDLE gMutexHandle;

class ClassData {
public:
    
private:
    CsisDef::ClassDesc* mpClassDesc;
    int mRefCount;
    CListDStack mUpdateClients, mDestroyClients;
    void SendParameters(Parameter*);
    void DecRefInline();
    friend Result Class::CreateInstanceFast(ClassHandle*, void*, Class**);
    friend Result Class::ReleaseFast();
    friend Result Class::SetMemberDataFast(void*);
    friend Result Class::GetRefCount(int*);
    friend Result Class::AddRef();
    friend Result Class::DecRef();
    friend Result Class::SubscribeDestructorFast(ClassDestructorClient*);
    friend Result Class::UnsubscribeDestructorFast(ClassDestructorClient*);
    friend Result Class::SubscribeMemberDataFast(FunctionClient*);
    friend Result Class::UnsubscribeMemberDataFast(FunctionClient*);
};
static_assert(sizeof(ClassData) == 16, "PC Csis ClassData allocation");

class IAllocatorToICoreAdaptor : public EA::Allocator::IAllocator {
public:
    static IAllocatorToICoreAdaptor* CreateInstance(EA::Allocator::ICoreAllocator*);
    
    void* Alloc(unsigned int, const EA::TagValuePair&) ;
    void Free(void*, unsigned int) ;
    int AddRef() ;
    int Release() ;
};
class ICoreToIAllocatorAdaptor : public EA::Allocator::ICoreAllocator {
public:
    static ICoreToIAllocatorAdaptor* CreateInstance(EA::Allocator::IAllocator*);
    void* Alloc(unsigned int, const char*, unsigned int) ;
    void* Alloc(unsigned int, const char*, unsigned int, unsigned int, unsigned int) ;
    void Free(void*, unsigned int) ;
    void Release();
};
static_assert(sizeof(IAllocatorToICoreAdaptor) == 4 && sizeof(ICoreToIAllocatorAdaptor) == 4,
              "PC Csis allocator adapters have no payload fields");

// PC 00831530..0083155D: flags and free size are intentionally ignored.
void* IAllocatorToICoreAdaptor::Alloc(unsigned int size, const EA::TagValuePair&)
{
    return gpCoreAllocator->Alloc(size, "CsisAlloc", 1);
}
void IAllocatorToICoreAdaptor::Free(void* block, unsigned int)
{
    gpCoreAllocator->Free(block, 0);
}
// PC 0083155D..00831560; actual vtable target, not an unbound return stub.
int IAllocatorToICoreAdaptor::AddRef() { return 0; }
// PC 00831514..00831530. Destructor dispatch precedes allocator free.
int IAllocatorToICoreAdaptor::Release()
{
    this->~IAllocatorToICoreAdaptor();
    gpCoreAllocator->Free(this, 0);
    return 0;
}
// PC 00831586..008315AC and008315AC..008315D2.
void* ICoreToIAllocatorAdaptor::Alloc(unsigned int size, const char*, unsigned int)
{
    EA::TagValuePair tags = {};
    return gpAllocator->Alloc(size, tags);
}
void* ICoreToIAllocatorAdaptor::Alloc(unsigned int size, const char*, unsigned int,
                                    unsigned int, unsigned int)
{
    EA::TagValuePair tags = {};
    return gpAllocator->Alloc(size, tags);
}
// PC 008315D2..008315E6 and00830EDB..00830EEB.
void ICoreToIAllocatorAdaptor::Free(void* block, unsigned int)
{
    gpAllocator->Free(block, 0);
}
void ICoreToIAllocatorAdaptor::Release()
{
    gpAllocator->Free(this, 0);
}
// PC 0083191C..0083193C and0083193C..0083196B.
IAllocatorToICoreAdaptor* IAllocatorToICoreAdaptor::CreateInstance(
    EA::Allocator::ICoreAllocator* allocator)
{
    void* memory = allocator->Alloc(sizeof(IAllocatorToICoreAdaptor), "CsisAlloc", 1);
    return memory ? ::new (memory) IAllocatorToICoreAdaptor : 0;
}
ICoreToIAllocatorAdaptor* ICoreToIAllocatorAdaptor::CreateInstance(
    EA::Allocator::IAllocator* allocator)
{
    EA::TagValuePair tags = {};
    void* memory = allocator->Alloc(sizeof(ICoreToIAllocatorAdaptor), tags);
    return memory ? ::new (memory) ICoreToIAllocatorAdaptor : 0;
}

// PC 00830F43..00830F71,00830F71..00830F8C,00830F8C..00830FBA.
Result System::SetAllocator(EA::Allocator::IAllocator* allocator)
{
    if (gIsInited) return RESULT_ERR_ILLEGALOP;
    if (gpCoreAllocator) gpCoreAllocator = 0;
    gpAllocator = allocator;
    gIsAllocSet = true;
    return RESULT_OK;
}
Result System::GetAllocator(EA::Allocator::IAllocator** allocator)
{
    *allocator = gpAllocator;
    return gpAllocator ? RESULT_OK : RESULT_ERR_UNINITIALIZED;
}
Result System::SetAllocator(EA::Allocator::ICoreAllocator* allocator)
{
    if (gIsInited) return RESULT_ERR_ILLEGALOP;
    if (gpAllocator) gpAllocator = 0;
    gpCoreAllocator = allocator;
    gIsAllocSet = true;
    return RESULT_OK;
}
// PC 00830FBA..00830FD1 and00830FD1..00830FE3.
void* System::AllocFast(int size)
{
    return gpCoreAllocator->Alloc(static_cast<unsigned int>(size), "CsisAlloc", 1);
}
void System::FreeFast(void* memory)
{
    gpCoreAllocator->Free(memory, 0);
}
// PC 00831029..00831049. Native ignores Win32 return values.
Result System::Lock()
{
    WaitForSingleObject(gMutexHandle, INFINITE);
    return RESULT_OK;
}
Result System::Unlock()
{
    ReleaseMutex(gMutexHandle);
    return RESULT_OK;
}
// PC 00831667..00831696.
void* System::Alloc(int size)
{
    Lock();
    void* memory = AllocFast(size);
    Unlock();
    return memory;
}
void System::Free(void* memory)
{
    Lock();
    FreeFast(memory);
    Unlock();
}
// PC 008319CB..00831A2A and00830FE3..00831029.
Result System::Init()
{
    if (!gpCoreAllocator) {
        gpCoreAllocator = ICoreToIAllocatorAdaptor::CreateInstance(gpAllocator);
        gIsCoreAllocatorCreated = true;
    } else if (!gpAllocator) {
        gpAllocator = IAllocatorToICoreAdaptor::CreateInstance(gpCoreAllocator);
        gIsAllocatorCreated = true;
    }
    gMutexHandle = CreateMutexA(0, FALSE, 0);
    gSystems.Reset();
    gIsInited = true;
    return RESULT_OK;
}
Result System::Restore()
{
    CloseHandle(gMutexHandle);
    if (gIsAllocatorCreated) gpAllocator->Release();
    if (gIsCoreAllocatorCreated)
        static_cast<ICoreToIAllocatorAdaptor*>(gpCoreAllocator)->Release();
    gIsInited = false;
    return RESULT_OK;
}

// PC 00830F27..00830F40. Original helper spelling is unconfirmed.
static short NextCsisInterfaceKey()
{
    gUniqueKeyId = static_cast<short>(static_cast<unsigned short>(gUniqueKeyId) + 1u);
    if (gUniqueKeyId < 0) gUniqueKeyId = 1;
    return gUniqueKeyId;
}
// PC 0083104C..00831109. Serialized string offsets are relocated in place.
Result System::Subscribe(void* memory)
{
    CsisDef::SystemDesc* system = static_cast<CsisDef::SystemDesc*>(memory);
    system->pFunctionDesc = reinterpret_cast<CsisDef::FunctionDesc*>(system + 1);
    system->pClassDesc = system->pFunctionDesc + system->numFunctions;
    system->pGlobalVariableDesc = reinterpret_cast<CsisDef::GlobalVariableDesc*>(
        system->pClassDesc + system->numClasses);
    for (int i = 0; i < system->numFunctions; ++i) {
        system->pFunctionDesc[i].pStringId = reinterpret_cast<const char*>(
            reinterpret_cast<std::uintptr_t>(system->pFunctionDesc[i].pStringId) +
            reinterpret_cast<std::uintptr_t>(system));
        short key = NextCsisInterfaceKey();
        system->pFunctionDesc[i].u.crcAndKey.key = key;
    }
    for (int i = 0; i < system->numClasses; ++i) {
        system->pClassDesc[i].pStringId = reinterpret_cast<const char*>(
            reinterpret_cast<std::uintptr_t>(system->pClassDesc[i].pStringId) +
            reinterpret_cast<std::uintptr_t>(system));
        short key = NextCsisInterfaceKey();
        system->pClassDesc[i].u.crcAndKey.key = key;
    }
    for (int i = 0; i < system->numGlobalVariables; ++i) {
        system->pGlobalVariableDesc[i].pStringId = reinterpret_cast<const char*>(
            reinterpret_cast<std::uintptr_t>(system->pGlobalVariableDesc[i].pStringId) +
            reinterpret_cast<std::uintptr_t>(system));
        short key = NextCsisInterfaceKey();
        system->pGlobalVariableDesc[i].u.crcAndKey.key = key;
    }
    gSystems.Push(&system->linkNode);
    return RESULT_OK;
}
// PC 00831109..0083117E. Client links and relocated strings are not reset.
Result System::Unsubscribe(void* memory)
{
    CsisDef::SystemDesc* system = static_cast<CsisDef::SystemDesc*>(memory);
    for (int i = 0; i < system->numFunctions; ++i) system->pFunctionDesc[i].u.key = -1;
    for (int i = 0; i < system->numClasses; ++i) system->pClassDesc[i].u.key = -1;
    for (int i = 0; i < system->numGlobalVariables; ++i) system->pGlobalVariableDesc[i].u.key = -1;
    gSystems.Remove(&system->linkNode);
    return RESULT_OK;
}

// The three PC emissions are0083123C,0083132B,0083141A. Each is one
// instantiation of the same native typed operation, not three new functions.
template<class Handle, class Descriptor>
Result ResolveCsisHandle(Handle* handle, const InterfaceId* id,
                         Descriptor* descriptors, int tableOffset, int countOffset)
{
    bool tryUnmatched = false;
    for (;;) {
        for (CListDNode* node = gSystems.GetHead(); node; node = node->GetNext()) {
            unsigned char* bytes = reinterpret_cast<unsigned char*>(node) -
                          offsetof(CsisDef::SystemDesc, linkNode);
            CsisDef::SystemDesc* system = reinterpret_cast<CsisDef::SystemDesc*>(bytes);
            int numInterfaces = *reinterpret_cast<unsigned short*>(bytes + countOffset);
            descriptors = *reinterpret_cast<Descriptor**>(bytes + tableOffset);
            if (static_cast<unsigned short>(system->crc) != id->systemCrc && !tryUnmatched)
                continue;
            for (int i = 0; i < numInterfaces; ++i) {
                if (static_cast<unsigned short>(descriptors[i].u.crcAndKey.crc) == id->interfaceCrc &&
                    std::strcmp(id->pString, descriptors[i].pStringId) == 0) {
                    handle->mpPrivate = descriptors + i;
                    handle->mKey = descriptors[i].u.key;
                    return RESULT_OK;
                }
            }
        }
        if (tryUnmatched) return RESULT_ERR_NOTFOUND;
        tryUnmatched = true;
    }
}
// PC00831304,008313F3,008314E4. Descriptor parameter carries the original
// generic type; its runtime value is unused in each native emission.
template<class Handle, class Descriptor>
Result ValidateCsisHandle(Handle* handle, Descriptor*)
{
    if (handle->mKey < 0) return static_cast<Result>(handle->mKey);
    if (!handle->mpPrivate) return RESULT_ERR_UNINITIALIZED;
    Descriptor* descriptor = static_cast<Descriptor*>(handle->mpPrivate);
    if (handle->mKey == descriptor->u.key) return RESULT_OK;
    handle->mpPrivate = 0;
    handle->mKey = RESULT_ERR_HANDLEEXPIRED;
    return RESULT_ERR_HANDLEEXPIRED;
}

// The equivalent original default-handle constructor carriers store only key;
// the pointer is deliberately not initialized. Their individual entry pairing
// is retained as an unresolved identity equivalence in the SDK receipt.
FunctionHandle::FunctionHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}
ClassHandle::ClassHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}
GlobalVariableHandle::GlobalVariableHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}

// PC008315E6,00831611,0083163C.
Result FunctionHandle::SetFast(const InterfaceId* id)
{
    return ResolveCsisHandle(this, id, static_cast<CsisDef::FunctionDesc*>(0),
                            offsetof(CsisDef::SystemDesc, pFunctionDesc),
                            offsetof(CsisDef::SystemDesc, numFunctions));
}
Result ClassHandle::SetFast(const InterfaceId* id)
{
    return ResolveCsisHandle(this, id, static_cast<CsisDef::ClassDesc*>(0),
                            offsetof(CsisDef::SystemDesc, pClassDesc),
                            offsetof(CsisDef::SystemDesc, numClasses));
}
Result GlobalVariableHandle::SetFast(const InterfaceId* id)
{
    return ResolveCsisHandle(this, id, static_cast<CsisDef::GlobalVariableDesc*>(0),
                            offsetof(CsisDef::SystemDesc, pGlobalVariableDesc),
                            offsetof(CsisDef::SystemDesc, numGlobalVariables));
}
// PC008315FC,00831627,00831652.
Result FunctionHandle::Valid()
{
    return ValidateCsisHandle(this, static_cast<CsisDef::FunctionDesc*>(0));
}
Result ClassHandle::Valid()
{
    return ValidateCsisHandle(this, static_cast<CsisDef::ClassDesc*>(0));
}
Result GlobalVariableHandle::Valid()
{
    return ValidateCsisHandle(this, static_cast<CsisDef::GlobalVariableDesc*>(0));
}
// PC0083196B,0083198B,008319AB.
Result FunctionHandle::Set(const InterfaceId* id)
{
    System::Lock();
    Result result = SetFast(id);
    System::Unlock();
    return result;
}
Result ClassHandle::Set(const InterfaceId* id)
{
    System::Lock();
    Result result = SetFast(id);
    System::Unlock();
    return result;
}
Result GlobalVariableHandle::Set(const InterfaceId* id)
{
    System::Lock();
    Result result = SetFast(id);
    System::Unlock();
    return result;
}
// PC00831607/0C,00831632/37,0083165D/62.
void* FunctionHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void FunctionHandle::operator delete(void* memory) { System::FreeFast(memory); }
void* ClassHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void ClassHandle::operator delete(void* memory) { System::FreeFast(memory); }
void* GlobalVariableHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void GlobalVariableHandle::operator delete(void* memory) { System::FreeFast(memory); }

// PC00831696..008316D0. Fetch each next link after the callback.
Result Function::CallFast(FunctionHandle* handle, void* data)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::FunctionDesc*>(0));
    if (result < RESULT_OK) return result;
    CsisDef::FunctionDesc* descriptor = static_cast<CsisDef::FunctionDesc*>(handle->mpPrivate);
    CListDNode* node = descriptor->clients.GetHead();
    if (!node) return RESULT_ERR_UNUSED;
    do {
        FunctionClient* client = reinterpret_cast<FunctionClient*>(node);
        client->pClientFunc(static_cast<Parameter*>(data), client->pClientData);
        node = node->GetNext();
    } while (node);
    return result;
}
Result Function::SubscribeFast(FunctionHandle* handle, FunctionClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::FunctionDesc*>(0));
    if (result < RESULT_OK) return result;
    static_cast<CsisDef::FunctionDesc*>(handle->mpPrivate)->clients.Push(
        reinterpret_cast<CListDNode*>(client));
    return RESULT_OK;
}
Result Function::UnsubscribeFast(FunctionHandle* handle, FunctionClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::FunctionDesc*>(0));
    if (result < RESULT_OK) return result;
    static_cast<CsisDef::FunctionDesc*>(handle->mpPrivate)->clients.Remove(
        reinterpret_cast<CListDNode*>(client));
    return RESULT_OK;
}
Result Function::Call(FunctionHandle* handle, void* data)
{
    System::Lock();
    Result result = CallFast(handle, data);
    System::Unlock();
    return result;
}
Result Function::Subscribe(FunctionHandle* handle, FunctionClient* client)
{
    System::Lock();
    Result result = SubscribeFast(handle, client);
    System::Unlock();
    return result;
}
Result Function::Unsubscribe(FunctionHandle* handle, FunctionClient* client)
{
    System::Lock();
    Result result = UnsubscribeFast(handle, client);
    System::Unlock();
    return result;
}

// PC00830F0B..00830F27 and00830EAB..00830ED1.
void ClassData::SendParameters(Parameter* parameters)
{
    for (CListDNode* node = mUpdateClients.GetHead(); node; node = node->GetNext()) {
        MemberDataClient* client = reinterpret_cast<MemberDataClient*>(node);
        client->pClientFunc(parameters, client->pClientData);
    }
}
void ClassData::DecRefInline()
{
    mRefCount = static_cast<int>(static_cast<unsigned int>(mRefCount) - 1u);
    if (mRefCount == 0) {
        if (gpCoreAllocator) gpCoreAllocator->Free(this, 0);
        else gpAllocator->Free(this, 0);
    }
}
// PC00831714..00831782.
Result Class::CreateInstanceFast(ClassHandle* handle, void* memberData, Class** instance)
{
    *instance = 0;
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::ClassDesc*>(0));
    if (result < RESULT_OK) return result;
    void* memory = System::AllocFast(sizeof(ClassData));
    if (!memory) return RESULT_ERR_MEM;
    ClassData* data = ::new (memory) ClassData;
    data->mUpdateClients.Reset();
    data->mDestroyClients.Reset();
    data->mRefCount = 1;
    data->mpClassDesc = static_cast<CsisDef::ClassDesc*>(handle->mpPrivate);
    for (CListDNode* node = data->mpClassDesc->clients.GetHead(); node; node = node->GetNext()) {
        ClassConstructorClient* client = reinterpret_cast<ClassConstructorClient*>(node);
        client->pClientFunc(reinterpret_cast<Class*>(data), static_cast<Parameter*>(memberData),
                            client->pClientData);
    }
    data->SendParameters(static_cast<Parameter*>(memberData));
    *instance = reinterpret_cast<Class*>(data);
    return RESULT_OK;
}
Result Class::CreateInstance(ClassHandle* handle, void* data, Class** instance)
{
    System::Lock();
    Result result = CreateInstanceFast(handle, data, instance);
    System::Unlock();
    return result;
}
// PC00831182..008311AA. Save next before destructor callbacks, unlike CallFast.
Result Class::ReleaseFast()
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    CListDNode* node = data->mDestroyClients.GetHead();
    while (node) {
        ClassDestructorClient* client = reinterpret_cast<ClassDestructorClient*>(node);
        CListDNode* next = node->GetNext();
        client->pClientFunc(this, client->pClientData);
        node = next;
    }
    data->DecRefInline();
    return RESULT_OK;
}
Result Class::Release()
{
    System::Lock();
    Result result = ReleaseFast();
    System::Unlock();
    return result;
}
Result Class::GetRefCount(int* count)
{
    *count = reinterpret_cast<ClassData*>(this)->mRefCount;
    return RESULT_OK;
}
Result Class::AddRef()
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    data->mRefCount = static_cast<int>(static_cast<unsigned int>(data->mRefCount) + 1u);
    return RESULT_OK;
}
Result Class::DecRef()
{
    reinterpret_cast<ClassData*>(this)->DecRefInline();
    return RESULT_OK;
}
Result Class::SetMemberDataFast(void* parameters)
{
    reinterpret_cast<ClassData*>(this)->SendParameters(static_cast<Parameter*>(parameters));
    return RESULT_OK;
}
Result Class::SetMemberData(void* data)
{
    System::Lock();
    Result result = SetMemberDataFast(data);
    System::Unlock();
    return result;
}
Result Class::SubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::ClassDesc*>(0));
    if (result < RESULT_OK) return result;
    static_cast<CsisDef::ClassDesc*>(handle->mpPrivate)->clients.Push(
        reinterpret_cast<CListDNode*>(client));
    return RESULT_OK;
}
Result Class::UnsubscribeConstructorFast(ClassHandle* handle, ClassConstructorClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::ClassDesc*>(0));
    if (result < RESULT_OK) return result;
    static_cast<CsisDef::ClassDesc*>(handle->mpPrivate)->clients.Remove(
        reinterpret_cast<CListDNode*>(client));
    return RESULT_OK;
}
Result Class::SubscribeConstructor(ClassHandle* handle, ClassConstructorClient* client)
{
    System::Lock();
    Result result = SubscribeConstructorFast(handle, client);
    System::Unlock();
    return result;
}
Result Class::UnsubscribeConstructor(ClassHandle* handle, ClassConstructorClient* client)
{
    System::Lock();
    Result result = UnsubscribeConstructorFast(handle, client);
    System::Unlock();
    return result;
}
Result Class::SubscribeDestructorFast(ClassDestructorClient* client)
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    data->mDestroyClients.Push(reinterpret_cast<CListDNode*>(client));
    data->mRefCount = static_cast<int>(static_cast<unsigned int>(data->mRefCount) + 1u);
    return RESULT_OK;
}
Result Class::UnsubscribeDestructorFast(ClassDestructorClient* client)
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    data->mDestroyClients.Remove(reinterpret_cast<CListDNode*>(client));
    data->DecRefInline();
    return RESULT_OK;
}
Result Class::SubscribeDestructor(ClassDestructorClient* client)
{
    System::Lock();
    Result result = SubscribeDestructorFast(client);
    System::Unlock();
    return result;
}
Result Class::UnsubscribeDestructor(ClassDestructorClient* client)
{
    System::Lock();
    Result result = UnsubscribeDestructorFast(client);
    System::Unlock();
    return result;
}
Result Class::SubscribeMemberDataFast(FunctionClient* client)
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    data->mUpdateClients.Push(reinterpret_cast<CListDNode*>(client));
    data->mRefCount = static_cast<int>(static_cast<unsigned int>(data->mRefCount) + 1u);
    return RESULT_OK;
}
Result Class::UnsubscribeMemberDataFast(FunctionClient* client)
{
    ClassData* data = reinterpret_cast<ClassData*>(this);
    data->mUpdateClients.Remove(reinterpret_cast<CListDNode*>(client));
    data->DecRefInline();
    return RESULT_OK;
}
Result Class::SubscribeMemberData(FunctionClient* client)
{
    System::Lock();
    Result result = SubscribeMemberDataFast(client);
    System::Unlock();
    return result;
}
Result Class::UnsubscribeMemberData(FunctionClient* client)
{
    System::Lock();
    Result result = UnsubscribeMemberDataFast(client);
    System::Unlock();
    return result;
}

// PC00831880..008318C7. Parameter bits, including float NaNs, compare as DWORDs.
Result GlobalVariable::SetFast(GlobalVariableHandle* handle, void* value)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::GlobalVariableDesc*>(0));
    if (result < RESULT_OK) return result;
    CsisDef::GlobalVariableDesc* descriptor = static_cast<CsisDef::GlobalVariableDesc*>(handle->mpPrivate);
    int bits;
    std::memcpy(&bits, value, sizeof(bits));
    if (descriptor->curVal.intVal == bits) return RESULT_OK;
    CListDNode* node = descriptor->clients.GetHead();
    descriptor->curVal.intVal = bits;
    while (node) {
        GlobalVariableClient* client = reinterpret_cast<GlobalVariableClient*>(node);
        client->pClientFunc(reinterpret_cast<Parameter*>(&descriptor->curVal), client->pClientData);
        node = node->GetNext();
    }
    return result;
}
Result GlobalVariable::SubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::GlobalVariableDesc*>(0));
    if (result < RESULT_OK) return result;
    CsisDef::GlobalVariableDesc* descriptor = static_cast<CsisDef::GlobalVariableDesc*>(handle->mpPrivate);
    descriptor->clients.Push(reinterpret_cast<CListDNode*>(client));
    client->pClientFunc(reinterpret_cast<Parameter*>(&descriptor->curVal), client->pClientData);
    return RESULT_OK;
}
Result GlobalVariable::UnsubscribeFast(GlobalVariableHandle* handle, GlobalVariableClient* client)
{
    Result result = ValidateCsisHandle(handle, static_cast<CsisDef::GlobalVariableDesc*>(0));
    if (result < RESULT_OK) return result;
    static_cast<CsisDef::GlobalVariableDesc*>(handle->mpPrivate)->clients.Remove(
        reinterpret_cast<CListDNode*>(client));
    return RESULT_OK;
}
Result GlobalVariable::Set(GlobalVariableHandle* handle, void* value)
{
    System::Lock();
    Result result = SetFast(handle, value);
    System::Unlock();
    return result;
}
Result GlobalVariable::Subscribe(GlobalVariableHandle* handle, GlobalVariableClient* client)
{
    System::Lock();
    Result result = SubscribeFast(handle, client);
    System::Unlock();
    return result;
}
Result GlobalVariable::Unsubscribe(GlobalVariableHandle* handle, GlobalVariableClient* client)
{
    System::Lock();
    Result result = UnsubscribeFast(handle, client);
    System::Unlock();
    return result;
}
} // namespace Csis

// Original generated interface and handle storage. SDK/data: zero author credit.
namespace Csis {
#pragma data_seg(push, ".data$481")
InterfaceId PlayCommonSampleId = {"PlayCommonSample", 0x3332, 0x2629};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$482")
InterfaceId PlayFrontEndSampleId = {"PlayFrontEndSample", 0x3332, 0x1E3D};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$483")
InterfaceId gPcPlayFrontEndSampleRsId = {"PlayFrontEndSample_RS", 0x3332, 0x60E7};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$484")
InterfaceId gPcFEDriveOnId = {"FEDriveOn", 0x3332, 0x0DE5};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$485")
InterfaceId FX_NITROUSId = {"FX_NITROUS", 0x3EE6, 0x1A8B};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$486")
InterfaceId FX_PURGEId = {"FX_PURGE", 0x3EE6, 0x439C};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$487")
InterfaceId FX_SHIFTING_01Id = {"FX_SHIFTING_01", 0x3EE6, 0x7937};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$488")
InterfaceId gPcFX_SPARKCHATTERId = {"FX_SPARKCHATTER", 0x3EE6, 0x723E};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$489")
InterfaceId FX_SKIDId = {"FX_SKID", 0x3EE6, 0x005F};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$490")
InterfaceId gPcFX_HydraulicId = {"FX_Hydraulic", 0x3EE6, 0x6508};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$491")
InterfaceId FX_HelicopterId = {"FX_Helicopter", 0x3EE6, 0x0990};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$492")
InterfaceId gPcFX_Hydr_BounceId = {"FX_Hydr_Bounce", 0x3EE6, 0x6048};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$493")
InterfaceId FX_WeatherId = {"FX_Weather", 0x3EE6, 0x5390};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$494")
InterfaceId FX_CameraId = {"FX_Camera", 0x3EE6, 0x23B1};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$495")
InterfaceId FX_UVESId = {"FX_UVES", 0x3EE6, 0x61F6};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$496")
InterfaceId FX_RadarId = {"FX_Radar", 0x3EE6, 0x46AF};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$497")
InterfaceId FX_ScrapeId = {"FX_Scrape", 0x3EE6, 0x0625};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$466")
InterfaceId gPcSputter_MessageId = {"Sputter_Message", 0x383F, 0x0783};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$467")
InterfaceId CARId = {"CAR", 0x383F, 0x198B};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$468")
InterfaceId CAR_SWTNId = {"CAR_SWTN", 0x383F, 0x7859};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$469")
InterfaceId CAR_WHINEId = {"CAR_WHINE", 0x383F, 0x603F};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$470")
InterfaceId CAR_TRANNYId = {"CAR_TRANNY", 0x383F, 0x6F12};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$471")
InterfaceId CAR_SputterId = {"CAR_Sputter", 0x383F, 0x3686};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$472")
InterfaceId gPcCAR_SputOutputId = {"CAR_SputOutput", 0x383F, 0x1901};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$473")
InterfaceId FX_ROADNOISEId = {"FX_ROADNOISE", 0x1981, 0x2C48};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$474")
InterfaceId FX_ROADNOISE_TRANSId = {"FX_ROADNOISE_TRANS", 0x1981, 0x1B49};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$475")
InterfaceId ENV_STATICId = {"ENV_STATIC", 0x1981, 0x0002};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$476")
InterfaceId gPcFX_MAIN_MEMId = {"FX_MAIN_MEM", 0x1981, 0x58AB};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$477")
InterfaceId FX_WINDId = {"FX_WIND", 0x1981, 0x0DD5};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$478")
InterfaceId FX_WIND_WeatherId = {"FX_WIND_Weather", 0x1981, 0x31ED};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$479")
InterfaceId FX_TRAFFICId = {"FX_TRAFFIC", 0x1981, 0x5BE3};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$480")
InterfaceId FX_TRUCK_FXId = {"FX_TRUCK_FX", 0x1981, 0x5D9E};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$465")
InterfaceId SIRENId = {"SIREN", 0x4683, 0x0362};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$X65")
InterfaceId gPcSIREN_BEDId = {"SIREN_BED", 0x4683, 0x4321};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$501")
InterfaceId FX_TURBO_01Id = {"FX_TURBO_01", 0x5EF2, 0x5EF2};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$498")
InterfaceId AEMS_StichCollisionId = {"AEMS_StichCollision", 0x344F, 0x1F9A};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$499")
InterfaceId AEMS_StichWooshId = {"AEMS_StichWoosh", 0x344F, 0x3512};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$500")
InterfaceId AEMS_StichStaticId = {"AEMS_StichStatic", 0x344F, 0x5FA3};
#pragma data_seg(pop)
InterfaceId AcknowledgeId = {"Acknowledge", 0x5BA7, 0x2E86};
InterfaceId Setup_SpotterId = {"Setup_Spotter", 0x5BA7, 0x17C9};
InterfaceId Setup_SpotterWantedId = {"Setup_SpotterWanted", 0x5BA7, 0x47C7};
InterfaceId Setup_SpotterReplyId = {"Setup_SpotterReply", 0x5BA7, 0x0369};
InterfaceId Setup_AttmptVehStpId = {"Setup_AttmptVehStp", 0x5BA7, 0x668C};
InterfaceId Setup_DispGoAheadId = {"Setup_DispGoAhead", 0x5BA7, 0x17F9};
InterfaceId Setup_PrimaryEngageId = {"Setup_PrimaryEngage", 0x5BA7, 0x0A49};
InterfaceId Setup_InitPursuitId = {"Setup_InitPursuit", 0x5BA7, 0x1418};
InterfaceId Setup_SuspectConfirmedId = {"Setup_SuspectConfirmed", 0x5BA7, 0x4CBF};
InterfaceId Setup_ReInitPursuitId = {"Setup_ReInitPursuit", 0x5BA7, 0x4F90};
InterfaceId Setup_VehicleReportId = {"Setup_VehicleReport", 0x5BA7, 0x466D};
InterfaceId Setup_VehicleReportTagId = {"Setup_VehicleReportTag", 0x5BA7, 0x5E34};
InterfaceId Setup_DispVehDescripId = {"Setup_DispVehDescrip", 0x5BA7, 0x2FDF};
InterfaceId Setup_DispVehDescripVinylsId = {"Setup_DispVehDescripVinyls", 0x5BA7, 0x73EC};
InterfaceId Setup_DispNoVehDescripId = {"Setup_DispNoVehDescrip", 0x5BA7, 0x6555};
InterfaceId Setup_DispCustPaintId = {"Setup_DispCustPaint", 0x5BA7, 0x05C4};
InterfaceId Setup_MoreDetailsId = {"Setup_MoreDetails", 0x5BA7, 0x40A4};
InterfaceId Setup_LocationReportId = {"Setup_LocationReport", 0x5BA7, 0x7048};
InterfaceId Setup_BullhornPrefixId = {"Setup_BullhornPrefix", 0x5BA7, 0x5893};
InterfaceId Setup_BullhornId = {"Setup_Bullhorn", 0x5BA7, 0x5E0A};
InterfaceId Setup_SelfStrategyId = {"Setup_SelfStrategy", 0x5BA7, 0x3A53};
InterfaceId Setup_InitialCallForBUId = {"Setup_InitialCallForBU", 0x5BA7, 0x154B};
InterfaceId Setup_InitialCallForBU_MSId = {"Setup_InitialCallForBU_MS", 0x5BA7, 0x23E5};
InterfaceId Backup_CallForBUId = {"Backup_CallForBU", 0x5BA7, 0x398D};
InterfaceId Backup_UnitBUReplyId = {"Backup_UnitBUReply", 0x5BA7, 0x05D5};
InterfaceId Backup_DispBackupReplyId = {"Backup_DispBackupReply", 0x5BA7, 0x5C2F};
InterfaceId Backup_CallForSwarmingId = {"Backup_CallForSwarming", 0x5BA7, 0x5B23};
InterfaceId Backup_DispBUETAId = {"Backup_DispBUETA", 0x5BA7, 0x3C9E};
InterfaceId Backup_DispHeliBUETAId = {"Backup_DispHeliBUETA", 0x5BA7, 0x028D};
InterfaceId Backup_BUReminderId = {"Backup_BUReminder", 0x5BA7, 0x11A9};
InterfaceId Backup_NegativeBUReplyId = {"Backup_NegativeBUReply", 0x5BA7, 0x29E8};
InterfaceId Backup_DispBackupUpdateId = {"Backup_DispBackupUpdate", 0x5BA7, 0x70B2};
InterfaceId Backup_BUArrivesId = {"Backup_BUArrives", 0x5BA7, 0x4F76};
InterfaceId StaticRoadblock_CallForRBId = {"StaticRoadblock_CallForRB", 0x5BA7, 0x7D0E};
InterfaceId StaticRoadblock_RBReminderId = {"StaticRoadblock_RBReminder", 0x5BA7, 0x45D5};
InterfaceId StaticRoadblock_NegativeRBReplyId = {"StaticRoadblock_NegativeRBReply", 0x5BA7, 0x0955};
InterfaceId StaticRoadblock_DispRBReplyId = {"StaticRoadblock_DispRBReply", 0x5BA7, 0x1D9A};
InterfaceId StaticRoadblock_DispRBUpdateId = {"StaticRoadblock_DispRBUpdate", 0x5BA7, 0x7B7F};
InterfaceId StaticRoadblock_PursuitApproachingId = {"StaticRoadblock_PursuitApproaching", 0x5BA7, 0x58B5};
InterfaceId StaticRoadblock_RBApproachId = {"StaticRoadblock_RBApproach", 0x5BA7, 0x6AF1};
InterfaceId StaticRoadblock_RBEngageId = {"StaticRoadblock_RBEngage", 0x5BA7, 0x3E19};
InterfaceId StaticRoadblock_RBAvertedId = {"StaticRoadblock_RBAverted", 0x5BA7, 0x5E18};
InterfaceId StaticRoadblock_CallForRB_subId = {"StaticRoadblock_CallForRB_sub", 0x5BA7, 0x58FF};
InterfaceId StaticRoadblock_DispSubRBId = {"StaticRoadblock_DispSubRB", 0x5BA7, 0x1CEE};
InterfaceId Projectile_CallForSafetyId = {"Projectile_CallForSafety", 0x5BA7, 0x42C8};
InterfaceId Projectile_ProjectileLaunchId = {"Projectile_ProjectileLaunch", 0x5BA7, 0x0AA7};
InterfaceId Projectile_ProjectileHitId = {"Projectile_ProjectileHit", 0x5BA7, 0x6BED};
InterfaceId Projectile_ProjectileMissId = {"Projectile_ProjectileMiss", 0x5BA7, 0x1DF2};
InterfaceId RollingStrategy_InitStrategyId = {"RollingStrategy_InitStrategy", 0x5BA7, 0x3D7C};
InterfaceId RollingStrategy_CallToPositionId = {"RollingStrategy_CallToPosition", 0x5BA7, 0x2BBC};
InterfaceId RollingStrategy_CallToPositionRemId = {"RollingStrategy_CallToPositionRem", 0x5BA7, 0x4112};
InterfaceId RollingStrategy_StrategyExecuteId = {"RollingStrategy_StrategyExecute", 0x5BA7, 0x6CB7};
InterfaceId Outcome_AnticipateFailId = {"Outcome_AnticipateFail", 0x5BA7, 0x0AF9};
InterfaceId Outcome_AnticipateSuccessId = {"Outcome_AnticipateSuccess", 0x5BA7, 0x4116};
InterfaceId Outcome_OutcomeFailId = {"Outcome_OutcomeFail", 0x5BA7, 0x72D3};
InterfaceId Outcome_StrategyResetId = {"Outcome_StrategyReset", 0x5BA7, 0x4EA0};
InterfaceId Arrest_BullhornArrestId = {"Arrest_BullhornArrest", 0x5BA7, 0x1AB5};
InterfaceId Arrest_ArrestId = {"Arrest_Arrest", 0x5BA7, 0x7925};
InterfaceId Arrest_DispArrestReplyId = {"Arrest_DispArrestReply", 0x5BA7, 0x6C90};
InterfaceId AnytimeEvents_CollisionWorldId = {"AnytimeEvents_CollisionWorld", 0x5BA7, 0x6D79};
InterfaceId AnytimeEvents_CollWorld_CiviId = {"AnytimeEvents_CollWorld_Civi", 0x5BA7, 0x5569};
InterfaceId AnytimeEvents_CollWorld_SpinId = {"AnytimeEvents_CollWorld_Spin", 0x5BA7, 0x6378};
InterfaceId AnytimeEvents_CollWorld_AirId = {"AnytimeEvents_CollWorld_Air", 0x5BA7, 0x352F};
InterfaceId AnytimeEvents_CollWorld_FlipId = {"AnytimeEvents_CollWorld_Flip", 0x5BA7, 0x2DC0};
InterfaceId AnytimeEvents_DispPursuitUpdateId = {"AnytimeEvents_DispPursuitUpdate", 0x5BA7, 0x18EA};
InterfaceId AnytimeEvents_PursuitUpdateRepId = {"AnytimeEvents_PursuitUpdateRep", 0x5BA7, 0x795D};
InterfaceId AnytimeEvents_Disp911ReportId = {"AnytimeEvents_Disp911Report", 0x5BA7, 0x5E7B};
InterfaceId AnytimeEvents_Disp911CsPntId = {"AnytimeEvents_Disp911CsPnt", 0x5BA7, 0x19BC};
InterfaceId AnytimeEvents_Disp911NoDescripId = {"AnytimeEvents_Disp911NoDescrip", 0x5BA7, 0x1D71};
InterfaceId AnytimeEvents_Unit911ReplyId = {"AnytimeEvents_Unit911Reply", 0x5BA7, 0x383D};
InterfaceId AnytimeEvents_SuspectUTurnId = {"AnytimeEvents_SuspectUTurn", 0x5BA7, 0x72C0};
InterfaceId AnytimeEvents_SuspectOutrunId = {"AnytimeEvents_SuspectOutrun", 0x5BA7, 0x4847};
InterfaceId AnytimeEvents_LostVisualId = {"AnytimeEvents_LostVisual", 0x5BA7, 0x3DFC};
InterfaceId AnytimeEvents_RegainVisualId = {"AnytimeEvents_RegainVisual", 0x5BA7, 0x51D8};
InterfaceId AnytimeEvents_LostSuspectId = {"AnytimeEvents_LostSuspect", 0x5BA7, 0x34A4};
InterfaceId AnytimeEvents_DispBreakAwayId = {"AnytimeEvents_DispBreakAway", 0x5BA7, 0x54FC};
InterfaceId AnytimeEvents_DispTimeExpiredId = {"AnytimeEvents_DispTimeExpired", 0x5BA7, 0x784A};
InterfaceId AnytimeEvents_DispPursuitEscalationId = {"AnytimeEvents_DispPursuitEscalation", 0x5BA7, 0x2701};
InterfaceId AnytimeEvents_DispPursEscGenId = {"AnytimeEvents_DispPursEscGen", 0x5BA7, 0x6BAC};
InterfaceId AnytimeEvents_UnitDisabledId = {"AnytimeEvents_UnitDisabled", 0x5BA7, 0x4002};
InterfaceId AnytimeEvents_CallForEVId = {"AnytimeEvents_CallForEV", 0x5BA7, 0x216B};
InterfaceId AnytimeEvents_DispEVReplyId = {"AnytimeEvents_DispEVReply", 0x5BA7, 0x7BCE};
InterfaceId AnytimeEvents_IntentToRamId = {"AnytimeEvents_IntentToRam", 0x5BA7, 0x6C5E};
InterfaceId AnytimeEvents_BailoutId = {"AnytimeEvents_Bailout", 0x5BA7, 0x49F3};
InterfaceId AnytimeEvents_BailoutDenyId = {"AnytimeEvents_BailoutDeny", 0x5BA7, 0x416F};
InterfaceId AnytimeEvents_FocusChangeId = {"AnytimeEvents_FocusChange", 0x5BA7, 0x39B1};
InterfaceId AnytimeEvents_SuspectBehaviourId = {"AnytimeEvents_SuspectBehaviour", 0x5BA7, 0x688B};
InterfaceId AnytimeEvents_DriverHistoryId = {"AnytimeEvents_DriverHistory", 0x5BA7, 0x689E};
InterfaceId AnytimeEvents_OffroadMomentId = {"AnytimeEvents_OffroadMoment", 0x5BA7, 0x7B7E};
InterfaceId AnytimeEvents_SpottedId = {"AnytimeEvents_Spotted", 0x5BA7, 0x0CB3};
InterfaceId AnytimeEvents_SuspectBrakeId = {"AnytimeEvents_SuspectBrake", 0x5BA7, 0x54F4};
InterfaceId AnytimeEvents_WeatherReportId = {"AnytimeEvents_WeatherReport", 0x5BA7, 0x7F43};
InterfaceId AnytimeEvents_HeatJumpId = {"AnytimeEvents_HeatJump", 0x5BA7, 0x715F};
InterfaceId AnytimeEvents_DirectionHighId = {"AnytimeEvents_DirectionHigh", 0x5BA7, 0x6373};
InterfaceId AnytimeEvents_DispJurisShiftId = {"AnytimeEvents_DispJurisShift", 0x5BA7, 0x0C76};
InterfaceId HeliSpecific_HeliSelfStrategyId = {"HeliSpecific_HeliSelfStrategy", 0x5BA7, 0x2A4F};
InterfaceId HeliSpecific_HeliLostVisualId = {"HeliSpecific_HeliLostVisual", 0x5BA7, 0x0744};
InterfaceId HeliSpecific_HeliIntentToBailId = {"HeliSpecific_HeliIntentToBail", 0x5BA7, 0x4FED};
InterfaceId HeliSpecific_HeliBailoutId = {"HeliSpecific_HeliBailout", 0x5BA7, 0x2394};
InterfaceId HeliSpecific_HeliSwarmingId = {"HeliSpecific_HeliSwarming", 0x5BA7, 0x2274};
InterfaceId HeliSpecific_HeliSpotterId = {"HeliSpecific_HeliSpotter", 0x5BA7, 0x35F5};
InterfaceId HeliSpecific_HeliHazardAlertId = {"HeliSpecific_HeliHazardAlert", 0x5BA7, 0x4AFB};
InterfaceId HeliSpecific_HeliQuadrentId = {"HeliSpecific_HeliQuadrent", 0x5BA7, 0x4F58};
InterfaceId HeliSpecific_HeliQuadrentMovingId = {"HeliSpecific_HeliQuadrentMoving", 0x5BA7, 0x07F9};
InterfaceId HeliSpecific_HeliBullhornArrestId = {"HeliSpecific_HeliBullhornArrest", 0x5BA7, 0x0D4B};
InterfaceId E3_Events_E3_SetupId = {"E3_Events_E3_Setup", 0x5BA7, 0x16B2};
InterfaceId Interrupts_InterruptId = {"Interrupts_Interrupt", 0x5BA7, 0x1771};
InterfaceId Interrupts_InterruptRamId = {"Interrupts_InterruptRam", 0x5BA7, 0x5E3B};
InterfaceId Interrupts_InterruptRam_REId = {"Interrupts_InterruptRam_RE", 0x5BA7, 0x13B3};
InterfaceId Interrupts_InterruptRam_HOId = {"Interrupts_InterruptRam_HO", 0x5BA7, 0x6FB0};
InterfaceId Interrupts_InterruptRam_SSId = {"Interrupts_InterruptRam_SS", 0x5BA7, 0x1AD3};
InterfaceId Interrupts_InterruptRam_TBId = {"Interrupts_InterruptRam_TB", 0x5BA7, 0x327B};
InterfaceId Interrupts_InterruptRamHighId = {"Interrupts_InterruptRamHigh", 0x5BA7, 0x3FD5};
InterfaceId Interrupts_StaticInterruptId = {"Interrupts_StaticInterrupt", 0x5BA7, 0x5513};
InterfaceId Interrupts_RegainVisualInterruptId = {"Interrupts_RegainVisualInterrupt", 0x5BA7, 0x1F16};
InterfaceId CellCallId = {"CellCall", 0x5BA7, 0x107B};
InterfaceId ExtraCops_SwarmingReplyId = {"ExtraCops_SwarmingReply", 0x5BA7, 0x5B8C};
InterfaceId ExtraCops_SuperPursuitReplyId = {"ExtraCops_SuperPursuitReply", 0x5BA7, 0x77F5};
InterfaceId ExtraCops_SwarmingReplyFollowId = {"ExtraCops_SwarmingReplyFollow", 0x5BA7, 0x4A30};
InterfaceId ExtraCops_QuadrentFormingId = {"ExtraCops_QuadrentForming", 0x5BA7, 0x75EE};
InterfaceId ExtraCops_SuspectPossiblyGoneId = {"ExtraCops_SuspectPossiblyGone", 0x5BA7, 0x58D4};
InterfaceId ExtraCops_QuadrentMovingId = {"ExtraCops_QuadrentMoving", 0x5BA7, 0x1F0E};
InterfaceId ExtraCops_OtherLeadId = {"ExtraCops_OtherLead", 0x5BA7, 0x148A};
InterfaceId ExtraCops_PossibleSuspectId = {"ExtraCops_PossibleSuspect", 0x5BA7, 0x6AB8};
InterfaceId ExtraCops_WrongSuspectId = {"ExtraCops_WrongSuspect", 0x5BA7, 0x25E7};
InterfaceId ExtraCops_SuspectGoneId = {"ExtraCops_SuspectGone", 0x5BA7, 0x3ED4};
InterfaceId ExtraCops_RBWarningId = {"ExtraCops_RBWarning", 0x5BA7, 0x0DF4};
InterfaceId ExtraCops_RBPositionId = {"ExtraCops_RBPosition", 0x5BA7, 0x1566};
InterfaceId ExtraCops_ExtraRBEngageId = {"ExtraCops_ExtraRBEngage", 0x5BA7, 0x63D7};
InterfaceId ExtraCops_ExtraRBAvertedId = {"ExtraCops_ExtraRBAverted", 0x5BA7, 0x149C};
InterfaceId Cross_CrossBUReplyId = {"Cross_CrossBUReply", 0x5BA7, 0x4B6A};
InterfaceId Cross_CrossFailReplyId = {"Cross_CrossFailReply", 0x5BA7, 0x489E};
InterfaceId Cross_CrossRBFailReplyId = {"Cross_CrossRBFailReply", 0x5BA7, 0x5CF2};
InterfaceId Cross_CrossPursuitEscId = {"Cross_CrossPursuitEsc", 0x5BA7, 0x0677};
InterfaceId Cross_CrossSelfStrategyId = {"Cross_CrossSelfStrategy", 0x5BA7, 0x7E65};
InterfaceId Cross_CrossMultiStrategyId = {"Cross_CrossMultiStrategy", 0x5BA7, 0x4A25};
InterfaceId Cross_CrossBailoutDeny_subId = {"Cross_CrossBailoutDeny_sub", 0x5BA7, 0x4C05};
InterfaceId D_DayId = {"D_Day", 0x5BA7, 0x1AB7};
InterfaceId DispIntroRaceId = {"DispIntroRace", 0x5BA7, 0x3270};

} // namespace Csis
