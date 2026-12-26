#pragma once
#include "../Identifiers/GameplayFlags.hpp"
#include "GReflected.h"
#include "../Generated/attribsys/classes/gameplay.h"

namespace UMath { struct Vector3; }
enum GameplayObjType
{
    kGameplayObjType_Invalid = -1,
    kGameplayObjType_Activity = 0,
    kGameplayObjType_Character = 1,
    kGameplayObjType_Handler = 2,
    kGameplayObjType_Marker = 3,
    kGameplayObjType_State = 4,
    kGameplayObjType_Trigger = 5,
    kGameplayObjType_Count = 6
};
class GRuntimeInstance;

class GRuntimeInstance : public Attrib::Gen::gameplay
{

    template<class T> friend class GObjectIterator;
    friend class GActivity;
public:
    struct ConnectedInstance
    {
        unsigned int mIndexedKey;
        GRuntimeInstance* mInstance;
        bool operator<(const ConnectedInstance& rhs) const
        {
            return mIndexedKey < rhs.mIndexedKey;
        }
    };
    GRuntimeInstance(const unsigned int& key, GameplayObjType type);
    GRuntimeInstance(const Attrib::Instance* instance, GameplayObjType type);
    virtual ~GRuntimeInstance();
    virtual GameplayObjType GetType() const = 0;
    template<class T> static T* FindObject(unsigned int key);
    static void* operator new(size_t size);
    static void operator delete(void* memory, size_t size);
    void SetConnectionBuffer(ConnectedInstance* destBuffer, unsigned int numEntries);
    void AllocateConnectionBuffer(unsigned int numEntries);
    void ConnectToInstance(const unsigned int& key, int index, GRuntimeInstance* instance);
    void LockConnections();
    void ResetConnections();
    void DisconnectInstances();
    GRuntimeInstance* GetConnectedInstance(const unsigned int& key, int index) const;
    bool GetPosition(UMath::Vector3& result);
    bool GetDirection(UMath::Vector3& result);
    bool GetFlag(unsigned int flag) const { return static_cast<bool>(mFlags & flag); }
protected:
    unsigned int MakePackedKey(unsigned int key, int index) const;
    void AddToTypeList(GameplayObjType type);
    void RemoveFromTypeList();
    unsigned int GetConnectionCount() const;
    GRuntimeInstance* GetConnectionAt(unsigned int index) const;
    void SetFlag(unsigned int flag) { mFlags |= static_cast<unsigned short>(flag); }
    bool IsDerivedFromTemplate(unsigned int templateKey) const;
    unsigned short mFlags;
    unsigned short mNumConnected;
    ConnectedInstance* mConnected;
    GRuntimeInstance* mPrev;
    GRuntimeInstance* mNext;
    static GRuntimeInstance* sRingListHead[6];
};

template<class T> class GObjectIterator
{
public:
    explicit GObjectIterator(unsigned int flagMask);
    void Advance();
    bool IsValid() const;
    T* GetInstance() const;
private:
    GRuntimeInstance* mInstance;
    unsigned int mFlagMask;
};

template<class T> inline bool GObjectIterator<T>::IsValid() const { return mInstance!=0; }

template<class T> inline T* GObjectIterator<T>::GetInstance() const { return static_cast<T*>(mInstance); }

#include "../../libs/support/utility/FastMem.h"
inline void* GRuntimeInstance::operator new(size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}
inline void GRuntimeInstance::operator delete(void* mem, size_t size)
{
    if (mem) gFastMem.Free(mem, static_cast<unsigned int>(size), 0);
}

inline unsigned int GRuntimeInstance::GetConnectionCount() const
{
    return mNumConnected;
}

inline void GRuntimeInstance::ResetConnections()
{
    mFlags &= static_cast<unsigned short>(GAME_INSTANCE_CLEAR_CONNECTIONS);
    mNumConnected = 0;
}

inline void GRuntimeInstance::SetConnectionBuffer(ConnectedInstance* buffer, unsigned int count )
{
    mConnected = buffer;
    mNumConnected = 0;
}
