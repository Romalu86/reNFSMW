#include "../Identifiers/SoundInterfaces.hpp"
#include "CsisRuntime.hpp"
#include "CSISAllocator.h"
#include "../../libs/allocator/1.5.0/include/allocator/iallocator.h"
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <new>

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
    char pad[2];
    FunctionDesc* pFunctionDesc;
    ClassDesc* pClassDesc;
    GlobalVariableDesc* pGlobalVariableDesc;
    CListDNode linkNode;
};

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
    void SendParameters(Parameter* parameters);
    void DecRefInline();
    friend Result Class::CreateInstanceFast(ClassHandle* handle, void* memberData, Class** instance);
    friend Result Class::ReleaseFast();
    friend Result Class::SetMemberDataFast(void* parameters);
    friend Result Class::GetRefCount(int* count);
    friend Result Class::AddRef();
    friend Result Class::DecRef();
    friend Result Class::SubscribeDestructorFast(ClassDestructorClient* client);
    friend Result Class::UnsubscribeDestructorFast(ClassDestructorClient* client);
    friend Result Class::SubscribeMemberDataFast(FunctionClient* client);
    friend Result Class::UnsubscribeMemberDataFast(FunctionClient* client);
};

class IAllocatorToICoreAdaptor : public EA::Allocator::IAllocator {
public:
    static IAllocatorToICoreAdaptor* CreateInstance(EA::Allocator::ICoreAllocator* allocator);

    void* Alloc(unsigned int size, const EA::TagValuePair& tagValuePair) ;
    void Free(void* block, unsigned int size) ;
    int AddRef() ;
    int Release() ;
};
class ICoreToIAllocatorAdaptor : public EA::Allocator::ICoreAllocator {
public:
    static ICoreToIAllocatorAdaptor* CreateInstance(EA::Allocator::IAllocator* allocator);
    void* Alloc(unsigned int size, const char* allocationName, unsigned int flags) ;
    void* Alloc(unsigned int size, const char* allocationName, unsigned int flags, unsigned int alignment, unsigned int alignmentOffset) ;
    void Free(void* block, unsigned int size) ;
    void Release();
};

void* IAllocatorToICoreAdaptor::Alloc(unsigned int size, const EA::TagValuePair& tagValuePair)
{
    return gpCoreAllocator->Alloc(size, "CsisAlloc", 1);
}
void IAllocatorToICoreAdaptor::Free(void* block, unsigned int size)
{
    gpCoreAllocator->Free(block, 0);
}

int IAllocatorToICoreAdaptor::AddRef() { return 0; }

int IAllocatorToICoreAdaptor::Release()
{
    this->~IAllocatorToICoreAdaptor();
    gpCoreAllocator->Free(this, 0);
    return 0;
}

void* ICoreToIAllocatorAdaptor::Alloc(unsigned int size, const char* allocationName, unsigned int flags)
{
    EA::TagValuePair tags = {};
    return gpAllocator->Alloc(size, tags);
}
void* ICoreToIAllocatorAdaptor::Alloc(unsigned int size, const char* allocationName, unsigned int flags,
                                    unsigned int alignment, unsigned int alignmentOffset)
{
    EA::TagValuePair tags = {};
    return gpAllocator->Alloc(size, tags);
}

void ICoreToIAllocatorAdaptor::Free(void* block, unsigned int size)
{
    gpAllocator->Free(block, 0);
}
void ICoreToIAllocatorAdaptor::Release()
{
    gpAllocator->Free(this, 0);
}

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

void* System::AllocFast(int size)
{
    return gpCoreAllocator->Alloc(static_cast<unsigned int>(size), "CsisAlloc", 1);
}
void System::FreeFast(void* memory)
{
    gpCoreAllocator->Free(memory, 0);
}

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

static short NextCsisInterfaceKey()
{
    gUniqueKeyId = static_cast<short>(static_cast<unsigned short>(gUniqueKeyId) + 1u);
    if (gUniqueKeyId < 0) gUniqueKeyId = 1;
    return gUniqueKeyId;
}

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

Result System::Unsubscribe(void* memory)
{
    CsisDef::SystemDesc* system = static_cast<CsisDef::SystemDesc*>(memory);
    for (int i = 0; i < system->numFunctions; ++i) system->pFunctionDesc[i].u.key = -1;
    for (int i = 0; i < system->numClasses; ++i) system->pClassDesc[i].u.key = -1;
    for (int i = 0; i < system->numGlobalVariables; ++i) system->pGlobalVariableDesc[i].u.key = -1;
    gSystems.Remove(&system->linkNode);
    return RESULT_OK;
}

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

template<class Handle, class Descriptor>
Result ValidateCsisHandle(Handle* handle, Descriptor* expectedDescriptor)
{
    if (handle->mKey < 0) return static_cast<Result>(handle->mKey);
    if (!handle->mpPrivate) return RESULT_ERR_UNINITIALIZED;
    Descriptor* descriptor = static_cast<Descriptor*>(handle->mpPrivate);
    if (handle->mKey == descriptor->u.key) return RESULT_OK;
    handle->mpPrivate = 0;
    handle->mKey = RESULT_ERR_HANDLEEXPIRED;
    return RESULT_ERR_HANDLEEXPIRED;
}

FunctionHandle::FunctionHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}
ClassHandle::ClassHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}
GlobalVariableHandle::GlobalVariableHandle() : mKey(RESULT_ERR_HANDLEEXPIRED) {}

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

void* FunctionHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void FunctionHandle::operator delete(void* memory) { System::FreeFast(memory); }
void* ClassHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void ClassHandle::operator delete(void* memory) { System::FreeFast(memory); }
void* GlobalVariableHandle::operator new(std::size_t size) { return System::AllocFast(static_cast<int>(size)); }
void GlobalVariableHandle::operator delete(void* memory) { System::FreeFast(memory); }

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
}

namespace Csis {
#pragma data_seg(push, ".data$481")
InterfaceId PlayCommonSampleId = {"PlayCommonSample", CSIS_SYSTEM_FRONTEND, CSIS_INTERFACE_PLAY_COMMON_SAMPLE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$482")
InterfaceId PlayFrontEndSampleId = {"PlayFrontEndSample", CSIS_SYSTEM_FRONTEND, CSIS_INTERFACE_PLAY_FRONT_END_SAMPLE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$483")
InterfaceId gPcPlayFrontEndSampleRsId = {"PlayFrontEndSample_RS", CSIS_SYSTEM_FRONTEND, CSIS_INTERFACE_PLAY_FRONT_END_SAMPLE_RS};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$484")
InterfaceId gPcFEDriveOnId = {"FEDriveOn", CSIS_SYSTEM_FRONTEND, CSIS_INTERFACE_FE_DRIVE_ON};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$485")
InterfaceId FX_NITROUSId = {"FX_NITROUS", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_NITROUS};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$486")
InterfaceId FX_PURGEId = {"FX_PURGE", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_PURGE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$487")
InterfaceId FX_SHIFTING_01Id = {"FX_SHIFTING_01", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_SHIFTING01};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$488")
InterfaceId gPcFX_SPARKCHATTERId = {"FX_SPARKCHATTER", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_SPARKCHATTER};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$489")
InterfaceId FX_SKIDId = {"FX_SKID", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_SKID};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$490")
InterfaceId gPcFX_HydraulicId = {"FX_Hydraulic", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_HYDRAULIC};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$491")
InterfaceId FX_HelicopterId = {"FX_Helicopter", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_HELICOPTER};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$492")
InterfaceId gPcFX_Hydr_BounceId = {"FX_Hydr_Bounce", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_HYDR_BOUNCE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$493")
InterfaceId FX_WeatherId = {"FX_Weather", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_WEATHER};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$494")
InterfaceId FX_CameraId = {"FX_Camera", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_CAMERA};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$495")
InterfaceId FX_UVESId = {"FX_UVES", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_UVES};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$496")
InterfaceId FX_RadarId = {"FX_Radar", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_RADAR};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$497")
InterfaceId FX_ScrapeId = {"FX_Scrape", CSIS_SYSTEM_VEHICLE_EFFECTS, CSIS_INTERFACE_FX_SCRAPE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$466")
InterfaceId gPcSputter_MessageId = {"Sputter_Message", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_SPUTTER_MESSAGE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$467")
InterfaceId CARId = {"CAR", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$468")
InterfaceId CAR_SWTNId = {"CAR_SWTN", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR_SWTN};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$469")
InterfaceId CAR_WHINEId = {"CAR_WHINE", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR_WHINE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$470")
InterfaceId CAR_TRANNYId = {"CAR_TRANNY", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR_TRANNY};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$471")
InterfaceId CAR_SputterId = {"CAR_Sputter", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR_SPUTTER};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$472")
InterfaceId gPcCAR_SputOutputId = {"CAR_SputOutput", CSIS_SYSTEM_CAR_ENGINE, CSIS_INTERFACE_CAR_SPUT_OUTPUT};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$473")
InterfaceId FX_ROADNOISEId = {"FX_ROADNOISE", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_ROADNOISE};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$474")
InterfaceId FX_ROADNOISE_TRANSId = {"FX_ROADNOISE_TRANS", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_ROADNOISE_TRANS};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$475")
InterfaceId ENV_STATICId = {"ENV_STATIC", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_ENV_STATIC};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$476")
InterfaceId gPcFX_MAIN_MEMId = {"FX_MAIN_MEM", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_MAIN_MEM};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$477")
InterfaceId FX_WINDId = {"FX_WIND", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_WIND};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$478")
InterfaceId FX_WIND_WeatherId = {"FX_WIND_Weather", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_WIND_WEATHER};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$479")
InterfaceId FX_TRAFFICId = {"FX_TRAFFIC", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_TRAFFIC};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$480")
InterfaceId FX_TRUCK_FXId = {"FX_TRUCK_FX", CSIS_SYSTEM_ENVIRONMENT, CSIS_INTERFACE_FX_TRUCK_FX};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$465")
InterfaceId SIRENId = {"SIREN", CSIS_SYSTEM_SIREN, CSIS_INTERFACE_SIREN};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$X65")
InterfaceId gPcSIREN_BEDId = {"SIREN_BED", CSIS_SYSTEM_SIREN, CSIS_INTERFACE_SIREN_BED};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$501")
InterfaceId FX_TURBO_01Id = {"FX_TURBO_01", CSIS_SYSTEM_TURBO, CSIS_SYSTEM_TURBO};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$498")
InterfaceId AEMS_StichCollisionId = {"AEMS_StichCollision", CSIS_SYSTEM_STITCH, CSIS_INTERFACE_AEMS_STICH_COLLISION};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$499")
InterfaceId AEMS_StichWooshId = {"AEMS_StichWoosh", CSIS_SYSTEM_STITCH, CSIS_INTERFACE_AEMS_STICH_WOOSH};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$500")
InterfaceId AEMS_StichStaticId = {"AEMS_StichStatic", CSIS_SYSTEM_STITCH, CSIS_INTERFACE_AEMS_STICH_STATIC};
#pragma data_seg(pop)
InterfaceId AcknowledgeId = {"Acknowledge", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ACKNOWLEDGE};
InterfaceId Setup_SpotterId = {"Setup_Spotter", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_SPOTTER};
InterfaceId Setup_SpotterWantedId = {"Setup_SpotterWanted", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_SPOTTER_WANTED};
InterfaceId Setup_SpotterReplyId = {"Setup_SpotterReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_SPOTTER_REPLY};
InterfaceId Setup_AttmptVehStpId = {"Setup_AttmptVehStp", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_ATTMPT_VEH_STP};
InterfaceId Setup_DispGoAheadId = {"Setup_DispGoAhead", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_DISP_GO_AHEAD};
InterfaceId Setup_PrimaryEngageId = {"Setup_PrimaryEngage", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_PRIMARY_ENGAGE};
InterfaceId Setup_InitPursuitId = {"Setup_InitPursuit", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_INIT_PURSUIT};
InterfaceId Setup_SuspectConfirmedId = {"Setup_SuspectConfirmed", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_SUSPECT_CONFIRMED};
InterfaceId Setup_ReInitPursuitId = {"Setup_ReInitPursuit", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_RE_INIT_PURSUIT};
InterfaceId Setup_VehicleReportId = {"Setup_VehicleReport", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_VEHICLE_REPORT};
InterfaceId Setup_VehicleReportTagId = {"Setup_VehicleReportTag", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_VEHICLE_REPORT_TAG};
InterfaceId Setup_DispVehDescripId = {"Setup_DispVehDescrip", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_DISP_VEH_DESCRIP};
InterfaceId Setup_DispVehDescripVinylsId = {"Setup_DispVehDescripVinyls", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_DISP_VEH_DESCRIP_VINYLS};
InterfaceId Setup_DispNoVehDescripId = {"Setup_DispNoVehDescrip", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_DISP_NO_VEH_DESCRIP};
InterfaceId Setup_DispCustPaintId = {"Setup_DispCustPaint", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_DISP_CUST_PAINT};
InterfaceId Setup_MoreDetailsId = {"Setup_MoreDetails", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_MORE_DETAILS};
InterfaceId Setup_LocationReportId = {"Setup_LocationReport", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_LOCATION_REPORT};
InterfaceId Setup_BullhornPrefixId = {"Setup_BullhornPrefix", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_BULLHORN_PREFIX};
InterfaceId Setup_BullhornId = {"Setup_Bullhorn", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_BULLHORN};
InterfaceId Setup_SelfStrategyId = {"Setup_SelfStrategy", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_SELF_STRATEGY};
InterfaceId Setup_InitialCallForBUId = {"Setup_InitialCallForBU", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_INITIAL_CALL_FOR_BU};
InterfaceId Setup_InitialCallForBU_MSId = {"Setup_InitialCallForBU_MS", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_SETUP_INITIAL_CALL_FOR_BU_MS};
InterfaceId Backup_CallForBUId = {"Backup_CallForBU", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_CALL_FOR_BU};
InterfaceId Backup_UnitBUReplyId = {"Backup_UnitBUReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_UNIT_BU_REPLY};
InterfaceId Backup_DispBackupReplyId = {"Backup_DispBackupReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_DISP_BACKUP_REPLY};
InterfaceId Backup_CallForSwarmingId = {"Backup_CallForSwarming", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_CALL_FOR_SWARMING};
InterfaceId Backup_DispBUETAId = {"Backup_DispBUETA", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_DISP_BUETA};
InterfaceId Backup_DispHeliBUETAId = {"Backup_DispHeliBUETA", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_DISP_HELI_BUETA};
InterfaceId Backup_BUReminderId = {"Backup_BUReminder", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_BU_REMINDER};
InterfaceId Backup_NegativeBUReplyId = {"Backup_NegativeBUReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_NEGATIVE_BU_REPLY};
InterfaceId Backup_DispBackupUpdateId = {"Backup_DispBackupUpdate", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_DISP_BACKUP_UPDATE};
InterfaceId Backup_BUArrivesId = {"Backup_BUArrives", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_BACKUP_BU_ARRIVES};
InterfaceId StaticRoadblock_CallForRBId = {"StaticRoadblock_CallForRB", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_CALL_FOR_RB};
InterfaceId StaticRoadblock_RBReminderId = {"StaticRoadblock_RBReminder", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_RB_REMINDER};
InterfaceId StaticRoadblock_NegativeRBReplyId = {"StaticRoadblock_NegativeRBReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_NEGATIVE_RB_REPLY};
InterfaceId StaticRoadblock_DispRBReplyId = {"StaticRoadblock_DispRBReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_DISP_RB_REPLY};
InterfaceId StaticRoadblock_DispRBUpdateId = {"StaticRoadblock_DispRBUpdate", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_DISP_RB_UPDATE};
InterfaceId StaticRoadblock_PursuitApproachingId = {"StaticRoadblock_PursuitApproaching", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_PURSUIT_APPROACHING};
InterfaceId StaticRoadblock_RBApproachId = {"StaticRoadblock_RBApproach", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_RB_APPROACH};
InterfaceId StaticRoadblock_RBEngageId = {"StaticRoadblock_RBEngage", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_RB_ENGAGE};
InterfaceId StaticRoadblock_RBAvertedId = {"StaticRoadblock_RBAverted", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_RB_AVERTED};
InterfaceId StaticRoadblock_CallForRB_subId = {"StaticRoadblock_CallForRB_sub", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_CALL_FOR_RB_ALTERNATE};
InterfaceId StaticRoadblock_DispSubRBId = {"StaticRoadblock_DispSubRB", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_STATIC_ROADBLOCK_DISP_SUB_RB};
InterfaceId Projectile_CallForSafetyId = {"Projectile_CallForSafety", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_PROJECTILE_CALL_FOR_SAFETY};
InterfaceId Projectile_ProjectileLaunchId = {"Projectile_ProjectileLaunch", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_PROJECTILE_PROJECTILE_LAUNCH};
InterfaceId Projectile_ProjectileHitId = {"Projectile_ProjectileHit", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_PROJECTILE_PROJECTILE_HIT};
InterfaceId Projectile_ProjectileMissId = {"Projectile_ProjectileMiss", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_PROJECTILE_PROJECTILE_MISS};
InterfaceId RollingStrategy_InitStrategyId = {"RollingStrategy_InitStrategy", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ROLLING_STRATEGY_INIT_STRATEGY};
InterfaceId RollingStrategy_CallToPositionId = {"RollingStrategy_CallToPosition", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ROLLING_STRATEGY_CALL_TO_POSITION};
InterfaceId RollingStrategy_CallToPositionRemId = {"RollingStrategy_CallToPositionRem", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ROLLING_STRATEGY_CALL_TO_POSITION_REM};
InterfaceId RollingStrategy_StrategyExecuteId = {"RollingStrategy_StrategyExecute", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ROLLING_STRATEGY_STRATEGY_EXECUTE};
InterfaceId Outcome_AnticipateFailId = {"Outcome_AnticipateFail", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_OUTCOME_ANTICIPATE_FAIL};
InterfaceId Outcome_AnticipateSuccessId = {"Outcome_AnticipateSuccess", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_OUTCOME_ANTICIPATE_SUCCESS};
InterfaceId Outcome_OutcomeFailId = {"Outcome_OutcomeFail", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_OUTCOME_OUTCOME_FAIL};
InterfaceId Outcome_StrategyResetId = {"Outcome_StrategyReset", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_OUTCOME_STRATEGY_RESET};
InterfaceId Arrest_BullhornArrestId = {"Arrest_BullhornArrest", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ARREST_BULLHORN_ARREST};
InterfaceId Arrest_ArrestId = {"Arrest_Arrest", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ARREST_ARREST};
InterfaceId Arrest_DispArrestReplyId = {"Arrest_DispArrestReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ARREST_DISP_ARREST_REPLY};
InterfaceId AnytimeEvents_CollisionWorldId = {"AnytimeEvents_CollisionWorld", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_COLLISION_WORLD};
InterfaceId AnytimeEvents_CollWorld_CiviId = {"AnytimeEvents_CollWorld_Civi", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_COLL_WORLD_CIVI};
InterfaceId AnytimeEvents_CollWorld_SpinId = {"AnytimeEvents_CollWorld_Spin", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_COLL_WORLD_SPIN};
InterfaceId AnytimeEvents_CollWorld_AirId = {"AnytimeEvents_CollWorld_Air", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_COLL_WORLD_AIR};
InterfaceId AnytimeEvents_CollWorld_FlipId = {"AnytimeEvents_CollWorld_Flip", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_COLL_WORLD_FLIP};
InterfaceId AnytimeEvents_DispPursuitUpdateId = {"AnytimeEvents_DispPursuitUpdate", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_PURSUIT_UPDATE};
InterfaceId AnytimeEvents_PursuitUpdateRepId = {"AnytimeEvents_PursuitUpdateRep", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_PURSUIT_UPDATE_REP};
InterfaceId AnytimeEvents_Disp911ReportId = {"AnytimeEvents_Disp911Report", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP911_REPORT};
InterfaceId AnytimeEvents_Disp911CsPntId = {"AnytimeEvents_Disp911CsPnt", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP911_CS_PNT};
InterfaceId AnytimeEvents_Disp911NoDescripId = {"AnytimeEvents_Disp911NoDescrip", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP911_NO_DESCRIP};
InterfaceId AnytimeEvents_Unit911ReplyId = {"AnytimeEvents_Unit911Reply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_UNIT911_REPLY};
InterfaceId AnytimeEvents_SuspectUTurnId = {"AnytimeEvents_SuspectUTurn", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_SUSPECT_U_TURN};
InterfaceId AnytimeEvents_SuspectOutrunId = {"AnytimeEvents_SuspectOutrun", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_SUSPECT_OUTRUN};
InterfaceId AnytimeEvents_LostVisualId = {"AnytimeEvents_LostVisual", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_LOST_VISUAL};
InterfaceId AnytimeEvents_RegainVisualId = {"AnytimeEvents_RegainVisual", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_REGAIN_VISUAL};
InterfaceId AnytimeEvents_LostSuspectId = {"AnytimeEvents_LostSuspect", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_LOST_SUSPECT};
InterfaceId AnytimeEvents_DispBreakAwayId = {"AnytimeEvents_DispBreakAway", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_BREAK_AWAY};
InterfaceId AnytimeEvents_DispTimeExpiredId = {"AnytimeEvents_DispTimeExpired", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_TIME_EXPIRED};
InterfaceId AnytimeEvents_DispPursuitEscalationId = {"AnytimeEvents_DispPursuitEscalation", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_PURSUIT_ESCALATION};
InterfaceId AnytimeEvents_DispPursEscGenId = {"AnytimeEvents_DispPursEscGen", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_PURS_ESC_GEN};
InterfaceId AnytimeEvents_UnitDisabledId = {"AnytimeEvents_UnitDisabled", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_UNIT_DISABLED};
InterfaceId AnytimeEvents_CallForEVId = {"AnytimeEvents_CallForEV", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_CALL_FOR_EV};
InterfaceId AnytimeEvents_DispEVReplyId = {"AnytimeEvents_DispEVReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_EV_REPLY};
InterfaceId AnytimeEvents_IntentToRamId = {"AnytimeEvents_IntentToRam", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_INTENT_TO_RAM};
InterfaceId AnytimeEvents_BailoutId = {"AnytimeEvents_Bailout", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_BAILOUT};
InterfaceId AnytimeEvents_BailoutDenyId = {"AnytimeEvents_BailoutDeny", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_BAILOUT_DENY};
InterfaceId AnytimeEvents_FocusChangeId = {"AnytimeEvents_FocusChange", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_FOCUS_CHANGE};
InterfaceId AnytimeEvents_SuspectBehaviourId = {"AnytimeEvents_SuspectBehaviour", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_SUSPECT_BEHAVIOUR};
InterfaceId AnytimeEvents_DriverHistoryId = {"AnytimeEvents_DriverHistory", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DRIVER_HISTORY};
InterfaceId AnytimeEvents_OffroadMomentId = {"AnytimeEvents_OffroadMoment", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_OFFROAD_MOMENT};
InterfaceId AnytimeEvents_SpottedId = {"AnytimeEvents_Spotted", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_SPOTTED};
InterfaceId AnytimeEvents_SuspectBrakeId = {"AnytimeEvents_SuspectBrake", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_SUSPECT_BRAKE};
InterfaceId AnytimeEvents_WeatherReportId = {"AnytimeEvents_WeatherReport", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_WEATHER_REPORT};
InterfaceId AnytimeEvents_HeatJumpId = {"AnytimeEvents_HeatJump", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_HEAT_JUMP};
InterfaceId AnytimeEvents_DirectionHighId = {"AnytimeEvents_DirectionHigh", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DIRECTION_HIGH};
InterfaceId AnytimeEvents_DispJurisShiftId = {"AnytimeEvents_DispJurisShift", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_ANYTIME_EVENTS_DISP_JURIS_SHIFT};
InterfaceId HeliSpecific_HeliSelfStrategyId = {"HeliSpecific_HeliSelfStrategy", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_SELF_STRATEGY};
InterfaceId HeliSpecific_HeliLostVisualId = {"HeliSpecific_HeliLostVisual", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_LOST_VISUAL};
InterfaceId HeliSpecific_HeliIntentToBailId = {"HeliSpecific_HeliIntentToBail", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_INTENT_TO_BAIL};
InterfaceId HeliSpecific_HeliBailoutId = {"HeliSpecific_HeliBailout", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_BAILOUT};
InterfaceId HeliSpecific_HeliSwarmingId = {"HeliSpecific_HeliSwarming", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_SWARMING};
InterfaceId HeliSpecific_HeliSpotterId = {"HeliSpecific_HeliSpotter", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_SPOTTER};
InterfaceId HeliSpecific_HeliHazardAlertId = {"HeliSpecific_HeliHazardAlert", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_HAZARD_ALERT};
InterfaceId HeliSpecific_HeliQuadrentId = {"HeliSpecific_HeliQuadrent", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_QUADRENT};
InterfaceId HeliSpecific_HeliQuadrentMovingId = {"HeliSpecific_HeliQuadrentMoving", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_QUADRENT_MOVING};
InterfaceId HeliSpecific_HeliBullhornArrestId = {"HeliSpecific_HeliBullhornArrest", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_HELI_SPECIFIC_HELI_BULLHORN_ARREST};
InterfaceId E3_Events_E3_SetupId = {"E3_Events_E3_Setup", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_E3_EVENTS_E3_SETUP};
InterfaceId Interrupts_InterruptId = {"Interrupts_Interrupt", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT};
InterfaceId Interrupts_InterruptRamId = {"Interrupts_InterruptRam", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM};
InterfaceId Interrupts_InterruptRam_REId = {"Interrupts_InterruptRam_RE", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM_RE};
InterfaceId Interrupts_InterruptRam_HOId = {"Interrupts_InterruptRam_HO", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM_HO};
InterfaceId Interrupts_InterruptRam_SSId = {"Interrupts_InterruptRam_SS", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM_SS};
InterfaceId Interrupts_InterruptRam_TBId = {"Interrupts_InterruptRam_TB", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM_TB};
InterfaceId Interrupts_InterruptRamHighId = {"Interrupts_InterruptRamHigh", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_INTERRUPT_RAM_HIGH};
InterfaceId Interrupts_StaticInterruptId = {"Interrupts_StaticInterrupt", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_STATIC_INTERRUPT};
InterfaceId Interrupts_RegainVisualInterruptId = {"Interrupts_RegainVisualInterrupt", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_INTERRUPTS_REGAIN_VISUAL_INTERRUPT};
InterfaceId CellCallId = {"CellCall", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CELL_CALL};
InterfaceId ExtraCops_SwarmingReplyId = {"ExtraCops_SwarmingReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_SWARMING_REPLY};
InterfaceId ExtraCops_SuperPursuitReplyId = {"ExtraCops_SuperPursuitReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_SUPER_PURSUIT_REPLY};
InterfaceId ExtraCops_SwarmingReplyFollowId = {"ExtraCops_SwarmingReplyFollow", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_SWARMING_REPLY_FOLLOW};
InterfaceId ExtraCops_QuadrentFormingId = {"ExtraCops_QuadrentForming", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_QUADRENT_FORMING};
InterfaceId ExtraCops_SuspectPossiblyGoneId = {"ExtraCops_SuspectPossiblyGone", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_SUSPECT_POSSIBLY_GONE};
InterfaceId ExtraCops_QuadrentMovingId = {"ExtraCops_QuadrentMoving", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_QUADRENT_MOVING};
InterfaceId ExtraCops_OtherLeadId = {"ExtraCops_OtherLead", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_OTHER_LEAD};
InterfaceId ExtraCops_PossibleSuspectId = {"ExtraCops_PossibleSuspect", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_POSSIBLE_SUSPECT};
InterfaceId ExtraCops_WrongSuspectId = {"ExtraCops_WrongSuspect", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_WRONG_SUSPECT};
InterfaceId ExtraCops_SuspectGoneId = {"ExtraCops_SuspectGone", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_SUSPECT_GONE};
InterfaceId ExtraCops_RBWarningId = {"ExtraCops_RBWarning", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_RB_WARNING};
InterfaceId ExtraCops_RBPositionId = {"ExtraCops_RBPosition", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_RB_POSITION};
InterfaceId ExtraCops_ExtraRBEngageId = {"ExtraCops_ExtraRBEngage", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_EXTRA_RB_ENGAGE};
InterfaceId ExtraCops_ExtraRBAvertedId = {"ExtraCops_ExtraRBAverted", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_EXTRA_COPS_EXTRA_RB_AVERTED};
InterfaceId Cross_CrossBUReplyId = {"Cross_CrossBUReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_BU_REPLY};
InterfaceId Cross_CrossFailReplyId = {"Cross_CrossFailReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_FAIL_REPLY};
InterfaceId Cross_CrossRBFailReplyId = {"Cross_CrossRBFailReply", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_RB_FAIL_REPLY};
InterfaceId Cross_CrossPursuitEscId = {"Cross_CrossPursuitEsc", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_PURSUIT_ESC};
InterfaceId Cross_CrossSelfStrategyId = {"Cross_CrossSelfStrategy", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_SELF_STRATEGY};
InterfaceId Cross_CrossMultiStrategyId = {"Cross_CrossMultiStrategy", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_MULTI_STRATEGY};
InterfaceId Cross_CrossBailoutDeny_subId = {"Cross_CrossBailoutDeny_sub", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_CROSS_CROSS_BAILOUT_DENY_ALTERNATE};
InterfaceId D_DayId = {"D_Day", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_D_DAY};
InterfaceId DispIntroRaceId = {"DispIntroRace", CSIS_SYSTEM_POLICE_SPEECH, CSIS_INTERFACE_DISP_INTRO_RACE};

}
