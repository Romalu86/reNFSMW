#include "GRuntimeInstance.h"
#include "GTrigger.h"
#include "GMarker.h"
#include "GCharacter.h"
#include "GActivity.h"
#include "GState.h"
#include "GHandler.h"
#include "../world/WTrigger.h"
#include "../../bware/inc/bware.hpp"

// R09 vault and gameplay-object lifecycle.
class LoggingAttribAllocator;
struct AttribVaultPackEntry;
struct AttribVaultPackImage;
struct GObjectBlock;
class GVault
{
    friend class GRaceParameters;
    friend class GManager;
    friend class GRaceDatabase;
    friend class GRaceCustom;
    friend class GRaceBin;
    friend class GRaceStatus;
public:
    GVault(AttribVaultPackEntry* entry, const char* name);
    ~GVault();
    void LoadResident(AttribVaultPackImage* image);
    void PreloadTransient(AttribVaultPackImage* image, int pool);
    void LoadSyncTransient();
    void LoadAsyncTransient();
    void Unload();
    void CreateGameplayObjects();
    void DestroyGameplayObjects();
    unsigned int InitTransient(unsigned char* binData, unsigned char* vaultData);
    const char* GetName() const;
    Attrib::Vault* GetAttribVault() const { return mVault; }
    GObjectBlock* GetObjectBlock() const;
    unsigned int GetObjectCount() const;
    unsigned int GetFootprint() const { return mGameObjSize + mAttribObjSize + mBinSize; }
    unsigned int GetDataOffset() const;
    unsigned int GetDataSize() const;
    unsigned int GetLoadDataOffset() const;
    unsigned int GetLoadDataSize() const;
    bool IsLoaded() const;
    bool IsResident() const;
    bool IsTransient() const;
    bool IsRaceBin() const;
    void SetRaceBin();
private:
    Attrib::Vault* mVault;
    const char* mVaultName;
    unsigned int mFlags;
    unsigned char* mBinResidentData;
    unsigned int mBinOffset, mBinSize, mVltOffset, mVltSize;
    LoggingAttribAllocator* mAttribAllocator;
    unsigned int mAttribObjSize, mAttribAllocChecksum;
    unsigned char* mAttribTransientData;
    unsigned int mGameObjSize, mGameObjCount;
    GObjectBlock* mGameObjBlock;
    unsigned char* mGameObjData;
};
struct _type_ID_AttribKeyList;
class GTrigger; class GMarker; class GCharacter; class GActivity; class GState; class GHandler;
struct GObjectBlock
{
    GVault* mVault;
    unsigned char* mObjectBuffer;
    unsigned int mObjectCount[6];
    unsigned int mObjectSize[6];
    GRuntimeInstance* mObjectList[6];
    GObjectBlock(GVault* vault, unsigned char* buffer);
    ~GObjectBlock();
    void Initialize(unsigned int size);
    static unsigned int CalcSpaceRequired(GVault* vault, unsigned int* count);
    static bool CollectionIsInstanceOfTemplate(Attrib::Gen::gameplay& object, Attrib::Gen::gameplay& objectTemplate);
    static unsigned int CalcNumConnections(unsigned int key);
    template<class T> unsigned int CreateObjects(GVault* vault, unsigned char* buffer);
    template<class T> void DeleteObjects();
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GObjectBlock) == 80, "PC gameplay object-block layout");
#endif


namespace {
template<class T> struct GameplayObjectIndex;
template<> struct GameplayObjectIndex<GActivity> { enum { index = kGameplayObjType_Activity }; };
template<> struct GameplayObjectIndex<GCharacter> { enum { index = kGameplayObjType_Character }; };
template<> struct GameplayObjectIndex<GHandler> { enum { index = kGameplayObjType_Handler }; };
template<> struct GameplayObjectIndex<GMarker> { enum { index = kGameplayObjType_Marker }; };
template<> struct GameplayObjectIndex<GState> { enum { index = kGameplayObjType_State }; };
template<> struct GameplayObjectIndex<GTrigger> { enum { index = kGameplayObjType_Trigger }; };
}
#include <new>
typedef UTL::Std::list<unsigned int, _type_ID_AttribKeyList> AttribKeyList;

template<class T>
unsigned int GetPaddedObjectSize()
{
    return (static_cast<unsigned int>(sizeof(T)) + 15u) & ~15u;
}

template<class T>
unsigned int FindInstances(GVault* vault, AttribKeyList* keys,
                           unsigned int* outObjCount, unsigned int* outConnCount)
{
    const unsigned int currentType = static_cast<unsigned int>(GameplayObjectIndex<T>::index);
    static const unsigned int templateKeys[] =
    { 0x7FCB7ABAu, 0xFF4FE4B0u, 0xBB61C9E5u, 0xA7BCCF63u, 0x5F91F83Du, 0x3C779B79u };
    Attrib::Gen::gameplay templateObj(templateKeys[currentType], 0, 0);
    Attrib::Vault* attribVault = vault->GetAttribVault();
    const unsigned int collectionType = Attrib::StringToTypeID("Attrib::CollectionLoadData");
    const unsigned int numExports = attribVault->CountExports();
    unsigned int objCount = 0, connectionCount = 0;
    for (unsigned int onExport = 0; onExport < numExports; ++onExport)
    {
        if (attribVault->GetExportType(onExport) != collectionType) continue;
        const unsigned int collectionKey = Attrib::GetCollectionKey(
            static_cast<const Attrib::Collection*>(attribVault->GetExportData(onExport)));
        Attrib::Gen::gameplay gameplayInst(collectionKey, 0, 0);
        if (GObjectBlock::CollectionIsInstanceOfTemplate(gameplayInst, templateObj))
        {
            if (keys) keys->push_back(collectionKey);
            connectionCount += GObjectBlock::CalcNumConnections(collectionKey);
            ++objCount;
        }
    }
    if (outObjCount) *outObjCount += objCount;
    if (outConnCount) *outConnCount += connectionCount;
    return (objCount * GetPaddedObjectSize<T>() +
        connectionCount * static_cast<unsigned int>(sizeof(GRuntimeInstance::ConnectedInstance)) + 15u) & ~15u;
}

template<class T>
unsigned int GObjectBlock::CreateObjects(GVault* vault, unsigned char* buffer)
{
    const unsigned int currentType = static_cast<unsigned int>(GameplayObjectIndex<T>::index);
    AttribKeyList keys;
    FindInstances<T>(vault, &keys, 0, 0);
    const unsigned int objSize = GetPaddedObjectSize<T>();
    unsigned int objCount = 0;
    GRuntimeInstance::ConnectedInstance* connectionDest =
        reinterpret_cast<GRuntimeInstance::ConnectedInstance*>(buffer + keys.size() * objSize);
    for (AttribKeyList::iterator iterObj = keys.begin(); iterObj != keys.end(); ++iterObj)
    {
        const unsigned int collectionKey = *iterObj;
        T* pMem = reinterpret_cast<T*>(buffer + objCount * objSize);
        T* newObj = pMem ? ::new (pMem) T(collectionKey) : 0;
        const unsigned int numConnections = CalcNumConnections(collectionKey);
        newObj->SetConnectionBuffer(connectionDest, numConnections);
        connectionDest += numConnections;
        ++objCount;
    }
    mObjectCount[currentType] = objCount;
    mObjectSize[currentType] = objSize;
    mObjectList[currentType] = reinterpret_cast<T*>(buffer);
    const unsigned int spaceUsed = static_cast<unsigned int>(reinterpret_cast<unsigned char*>(connectionDest) - buffer);
    return (spaceUsed + 15u) & ~15u;
}

template<class T>
void GObjectBlock::DeleteObjects()
{
    const unsigned int currentType = static_cast<unsigned int>(GameplayObjectIndex<T>::index);
    T* currentObject = static_cast<T*>(mObjectList[currentType]);
    for (unsigned int currentIndex = 0; currentIndex < mObjectCount[currentType]; ++currentIndex)
    {
        currentObject->~T();
        currentObject = reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(currentObject) + GetPaddedObjectSize<T>());
    }
    mObjectCount[currentType] = 0;
    mObjectSize[currentType] = 0;
    mObjectList[currentType] = 0;
}

unsigned int GObjectBlock::CalcSpaceRequired(GVault* vault, unsigned int* outObjCount)
{
    unsigned int objCount = 0;
    unsigned int bytesUsed = FindInstances<GHandler>(vault, 0, &objCount, 0);
    bytesUsed += FindInstances<GState>(vault, 0, &objCount, 0);
    bytesUsed += FindInstances<GActivity>(vault, 0, &objCount, 0);
    bytesUsed += FindInstances<GCharacter>(vault, 0, &objCount, 0);
    bytesUsed += FindInstances<GMarker>(vault, 0, &objCount, 0);
    bytesUsed += FindInstances<GTrigger>(vault, 0, &objCount, 0);
    if (outObjCount) *outObjCount = objCount;
    return bytesUsed;
}

// The vault owns block lifetime. Instantiate the six typed cleanups here, where all types are complete.
template void GObjectBlock::DeleteObjects<GTrigger>();
template void GObjectBlock::DeleteObjects<GMarker>();
template void GObjectBlock::DeleteObjects<GCharacter>();
template void GObjectBlock::DeleteObjects<GActivity>();
template void GObjectBlock::DeleteObjects<GState>();
template void GObjectBlock::DeleteObjects<GHandler>();

void GObjectBlock::Initialize(unsigned int size )
{
    unsigned char* buffer = mObjectBuffer;
    buffer += CreateObjects<GHandler>(mVault, buffer);
    buffer += CreateObjects<GState>(mVault, buffer);
    buffer += CreateObjects<GActivity>(mVault, buffer);
    buffer += CreateObjects<GCharacter>(mVault, buffer);
    buffer += CreateObjects<GMarker>(mVault, buffer);
    CreateObjects<GTrigger>(mVault, buffer);
}


bool GObjectBlock::CollectionIsInstanceOfTemplate(Attrib::Gen::gameplay& instanceObj,
                                                 Attrib::Gen::gameplay& templateObj)
{
    if (instanceObj.Template())
        return false;
    unsigned int key = instanceObj.GetParent();
    while (key) {
        Attrib::Gen::gameplay parent(key, 0, 0);
        unsigned int templateKey = templateObj.GetCollection();
        if (parent.GetCollection() == templateKey)
            return true;
        key = parent.GetParent();
    }
    return false;
}


unsigned int GObjectBlock::CalcNumConnections(unsigned int collectionKey)
{
    const Attrib::Class* gameplayClass = Attrib::Database::Get()->GetClass(Attrib::Gen::gameplay::ClassKey());
    Attrib::Gen::gameplay initial(collectionKey, 0, 0);
    unsigned int count = initial.Num_Children();
    while (collectionKey) {
        Attrib::Gen::gameplay instance(collectionKey, 0, 0);
        Attrib::AttributeIterator iterator = instance.Iterator();
        while (iterator.mCurrentKey) {
            {
                unsigned int attributeKey = iterator.mCurrentKey;
                Attrib::Attribute attribute = instance.Get(attributeKey);
                if (attributeKey != 0x916E0E78u && attribute.IsValid()) {
                    const Attrib::TypeDesc* type = Attrib::Database::Get()->GetTypeDesc(attribute.GetType());
                    if (bStrCmp(type->mName, "GCollectionKey") == 0) {
                        const Attrib::Definition* definition = gameplayClass->GetDefinition(attribute.GetKey());
                        count += definition->GetFlag(1u) ? attribute.GetLength() : 1u;
                    }
                }
            }
            iterator.Advance();
        }
        collectionKey = instance.GetParent();
    }
    return count;
}
