#pragma once
#include "AnimBank.hpp"
class CAnimSkeleton : public bTNode<CAnimSkeleton> {
public:
    CAnimSkeleton();
    ~CAnimSkeleton();
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* memory);
    static void operator delete(void* memory, const char* allocationName) noexcept { operator delete(memory); }
    int Initialize(char* data,int size);
    void Cleanup();
    void PrintfSkeletonBoneData();
    void SetAssociatedChunk(bChunk* chunk) { mAssocChunk = chunk; }
    bChunk* GetAssociatedChunk() { return mAssocChunk; }
    const char* GetSkeletonName() { return m_pName; }
    unsigned int GetSkeletonNameHash();
    EAGL4Anim::Skeleton* GetEAGLSkeleton() { return m_pSkeleton; }
private:
    void DynamicLoadResolve();
    int m_loaded;
    bChunk* mAssocChunk;
    const char* m_pName;
    unsigned int m_NameHash;
    int m_internalDynLoader;
    EAGL4::DynamicLoader* m_pDynLoader;
    int m_DynLoaderSize;
    EAGL4Anim::Skeleton* m_pSkeleton;
};
CAnimSkeleton* GetSkeletonFromList(unsigned int nameHash);
