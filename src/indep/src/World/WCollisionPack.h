#pragma once
#include "WCollision.h"
#include "../../bware/inc/bChunk.hpp"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
class UGroup;
class WCollisionPack
{
public:
    WCollisionPack(bChunk*);
    ~WCollisionPack();
    const WCollisionInstance* Instance(unsigned short) const;
    const WCollisionObject* Object(unsigned short) const;
    unsigned int InstanceCount() { return mInstanceNum; }
    static void* operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size) { if(memory)gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
private:
    void Init(bChunk*);void DeInit();void Resolve(const UGroup*,unsigned int);
    unsigned int mSectionNumber,mInstanceNum;
    const WCollisionInstance* mInstanceList;
    unsigned int mObjectNum;
    const WCollisionObject* mObjectList;
    bChunkCarpHeader* mCarpChunkHeader;
};

inline const WCollisionInstance* WCollisionPack::Instance(unsigned short index) const { return &mInstanceList[index]; }
