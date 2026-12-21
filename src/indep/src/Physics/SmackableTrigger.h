#pragma once
#include "../Main/Event.h"
#include "../interfaces/simmodels/IModel.h"
#include "../../libs/support/utility/FastMem.h"
class WTrigger;
struct HMODEL__;
// Declaration names: PS2 type record 0x01232618.
class ESpawnSmackable : public Event
{
public:
    // Original nested type record 0x0123260C.
    struct StaticData : public Event::StaticData
    {
        UMath::Vector3 fPosition;
        HMODEL__* fScenery;
        UMath::Vector4 fOrientation;
        bool fVirginSpawn;
    };
    ESpawnSmackable(UMath::Vector3 pPosition, HMODEL__* pScenery, UMath::Vector4 pOrientation, bool pVirginSpawn, WTrigger* pTrigger, unsigned int phSimable);
    virtual ~ESpawnSmackable();
    virtual const char* GetEventName() const;
private:
    UMath::Vector3 fPosition;
    HMODEL__* fScenery;
    UMath::Vector4 fOrientation;
    bool fVirginSpawn;
    WTrigger* fTrigger;
    unsigned int fhSimable;
};

class SmackableTrigger
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    static void* operator new(std::size_t size, void* memory);
    static void operator delete(void* memory, void* placement);
    static void* operator new(std::size_t size, const char* name);
    static void operator delete(void* memory, const char* name);
    static void operator delete(void* memory, std::size_t size, const char* name);
    SmackableTrigger(HMODEL model, bool virgin, const UMath::Matrix4& matrix,
        const UMath::Vector3& dimensions, unsigned int extraFlags);
    ~SmackableTrigger();
    void Fire();
    void Disable();
    void Enable();
    bool IsEnabled() const;
    void GetObjectMatrix(UMath::Matrix4& matrix) const;
    void Move(const UMath::Matrix4& matrix, const UMath::Vector3& dimensions, bool virgin);
private:
    friend class HeirarchyModel;
    friend class SceneryModel;
    WTrigger* mTrigger;
    ESpawnSmackable::StaticData* mEventData;
};
