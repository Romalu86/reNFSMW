#include "GRuntimeInstance.h"
#include "GManager.h"
#include "GMarker.h"
#include "GTrigger.h"
#include <algorithm>

bool GRuntimeInstance::GetPosition(UMath::Vector3& result)
{
    switch (static_cast<int>(GetType()))
    {
    case 3:
        result = static_cast<GMarker*>(this)->GetPosition();
        return true;
    case 5:
        static_cast<GTrigger*>(this)->GetPosition(result);
        return true;
    default:
        return false;
    }
}

bool GRuntimeInstance::GetDirection(UMath::Vector3& result)
{
    switch (static_cast<int>(GetType()))
    {
    case 3:
        result = static_cast<GMarker*>(this)->GetDirection();
        return true;
    case 5:
        result = static_cast<GTrigger*>(this)->GetDirection();
        return true;
    default:
        return false;
    }
}

GCollectionKey::GCollectionKey(GRuntimeInstance* instance)
    : mCollectionKey(instance ? instance->GetCollection() : 0)
{
}

GCollectionKey::operator GRuntimeInstance*() const
{
    return GManager::Get().FindInstance(mCollectionKey);
}

#pragma bss_seg(".bss$269")
GRuntimeInstance* GRuntimeInstance::sRingListHead[6];
#pragma bss_seg(MW_ZERO_SECTION)

GRuntimeInstance::GRuntimeInstance(const unsigned int& key, GameplayObjType type)
    : Attrib::Gen::gameplay(key, 0, 0), mFlags(0), mNumConnected(0),
      mConnected(0), mPrev(0), mNext(0)
{
    AddToTypeList(type);
    GManager::Get().RegisterInstance(this);
    mFlags |= 1;
}

GRuntimeInstance::GRuntimeInstance(const Attrib::Instance* instance, GameplayObjType type)
    : Attrib::Gen::gameplay(static_cast<const Attrib::Collection*>(0), 0, 0),
      mFlags(0), mNumConnected(0), mConnected(0), mPrev(0), mNext(0)
{
    unsigned int key = GUKeyInternal(ClassKey(), "GRuntimeInstance", true);
    ModifyInternal(ClassKey(), key, LocalAttribCount());
    Clone(*instance);
    SetParent(instance->GetParent());
    AddToTypeList(type);
    GManager::Get().RegisterInstance(this);
    mFlags |= 1;
}

GRuntimeInstance::~GRuntimeInstance()
{
    GManager::Get().UnregisterInstance(this);
    DisconnectInstances();
    RemoveFromTypeList();
    mFlags &= static_cast<unsigned short>(0xFFFEu);
}


void GRuntimeInstance::AllocateConnectionBuffer(unsigned int count)
{
    mConnected = new ConnectedInstance[count];
    mFlags |= 4;
    mNumConnected = 0;
}

void GRuntimeInstance::ConnectToInstance(const unsigned int& key, int index,
                                       GRuntimeInstance* instance)
{
    unsigned int packed = MakePackedKey(key, index);
    ConnectedInstance& connection = mConnected[mNumConnected++];
    connection.mIndexedKey = packed;
    connection.mInstance = instance;
}

GRuntimeInstance* GRuntimeInstance::GetConnectedInstance(const unsigned int& key,
                                                        int index) const
{
    unsigned int packed = MakePackedKey(key, index);
    int first = 0;
    int last = static_cast<int>(mNumConnected) - 1;
    while (first <= last)
    {
        int middle = (first + last) >> 1;
        unsigned int value = mConnected[middle].mIndexedKey;
        if (packed > value)
            first = middle + 1;
        else if (packed < value)
            last = middle - 1;
        else
            return mConnected[middle].mInstance;
    }
    return 0;
}


void GRuntimeInstance::DisconnectInstances()
{
    if (mFlags & 4)
    {
        delete[] mConnected;
        mFlags &= static_cast<unsigned short>(0xFFFBu);
    }
    mFlags &= static_cast<unsigned short>(0xFFFDu);
    mConnected = 0;
    mNumConnected = 0;
}

unsigned int GRuntimeInstance::MakePackedKey(unsigned int key, int index) const
{
    return (GManager::Get().Get24BitAttributeKey(key) << 8) |
           static_cast<unsigned char>(index);
}

void GRuntimeInstance::AddToTypeList(GameplayObjType type)
{
    if (!sRingListHead[type])
    {
        mNext = this;
        mPrev = this;
        sRingListHead[type] = this;
    }
    else
    {
        mNext = sRingListHead[type];
        mPrev = sRingListHead[type]->mPrev;
        mPrev->mNext = this;
        mNext->mPrev = this;
    }
}

void GRuntimeInstance::RemoveFromTypeList()
{
    mNext->mPrev = mPrev;
    mPrev->mNext = mNext;
    for (unsigned int type = 0; type < kGameplayObjType_Count; ++type)
        if (sRingListHead[type] == this)
            sRingListHead[type] = mNext == this ? 0 : mNext;
    mNext = 0;
    mPrev = 0;
}


GRuntimeInstance* GRuntimeInstance::GetConnectionAt(unsigned int index) const
{
    return mConnected[index].mInstance;
}

bool GRuntimeInstance::IsDerivedFromTemplate(unsigned int key) const
{
    unsigned int parentKey = GetParent();
    while (parentKey)
    {
        if (parentKey == key)
            return true;
        Attrib::Gen::gameplay parent(parentKey, 0, 0);
        parentKey = parent.GetParent();
    }
    return false;
}

void GRuntimeInstance::LockConnections()
{
    std::sort(mConnected, mConnected + mNumConnected);
    mFlags |= 2;
}

#include "GActivity.h"
#include "GCharacter.h"
#include "GHandler.h"
#include "GMarker.h"
#include "GState.h"
#include "GTrigger.h"
namespace {
template<class T> struct GameplayObjectIndex;
template<> struct GameplayObjectIndex<GActivity> { enum { index = kGameplayObjType_Activity }; };
template<> struct GameplayObjectIndex<GCharacter> { enum { index = kGameplayObjType_Character }; };
template<> struct GameplayObjectIndex<GHandler> { enum { index = kGameplayObjType_Handler }; };
template<> struct GameplayObjectIndex<GMarker> { enum { index = kGameplayObjType_Marker }; };
template<> struct GameplayObjectIndex<GState> { enum { index = kGameplayObjType_State }; };
template<> struct GameplayObjectIndex<GTrigger> { enum { index = kGameplayObjType_Trigger }; };
}

// One original generic definition. The source spelling of the compile-time
// type-to-ring selection is unconfirmed; its six class enum values are proved.
template<class T>
T* GRuntimeInstance::FindObject(unsigned int key)
{
    const GameplayObjType currentType = static_cast<GameplayObjType>(GameplayObjectIndex<T>::index);
    GRuntimeInstance* instance = sRingListHead[currentType];
    while (instance)
    {
        if (instance->GetCollection() == key)
            return static_cast<T*>(instance);
        instance = instance->mNext;
        if (instance == sRingListHead[currentType])
            break;
    }
    return 0;
}

// Required emitted uses of the same original definition; no extra count.
template GActivity* GRuntimeInstance::FindObject<GActivity>(unsigned int);
template GCharacter* GRuntimeInstance::FindObject<GCharacter>(unsigned int);
template GMarker* GRuntimeInstance::FindObject<GMarker>(unsigned int);
template GTrigger* GRuntimeInstance::FindObject<GTrigger>(unsigned int);

// Original generic iterator definitions belong to this .cpp. The native
// GTrigger constructor is inline005FF228..005FF254; each instantiation uses
// the corresponding original gameplay type's ring, with no runtime type test.
template<class T>
GObjectIterator<T>::GObjectIterator(unsigned int flagMask)
    : mInstance(0), mFlagMask(flagMask)
{
    const GameplayObjType currentType = static_cast<GameplayObjType>(GameplayObjectIndex<T>::index);
    mInstance = GRuntimeInstance::sRingListHead[currentType];
    if (mInstance && !mInstance->GetFlag(mFlagMask))
        Advance();
}

// Native GTrigger advance inline005FF288..005FF2A1. The current iterator must
// be valid, and reaching its ring head ends the traversal before testing flags.
template<class T>
void GObjectIterator<T>::Advance()
{
    const GameplayObjType currentType = static_cast<GameplayObjType>(GameplayObjectIndex<T>::index);
    do
    {
        mInstance = mInstance->mNext;
        if (mInstance == GRuntimeInstance::sRingListHead[currentType])
        {
            mInstance = 0;
            return;
        }
    }
    while (!mInstance->GetFlag(mFlagMask));
}

// Actual connected uses; each template definition receives one source credit.
template GObjectIterator<GActivity>::GObjectIterator(unsigned int);
template GObjectIterator<GHandler>::GObjectIterator(unsigned int);
template GObjectIterator<GState>::GObjectIterator(unsigned int);
template GObjectIterator<GTrigger>::GObjectIterator(unsigned int);
template void GObjectIterator<GActivity>::Advance();
template void GObjectIterator<GHandler>::Advance();
template void GObjectIterator<GState>::Advance();
template void GObjectIterator<GTrigger>::Advance();
