#pragma once
#include <new>
#include "AnimSkeleton.hpp"
#include "../eagl4anim/Skeleton.h"

class CAnimPart {
public:
    CAnimPart();
    ~CAnimPart();
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* ptr);
    int Init(CAnimSkeleton* skeleton);
    void Purge();
    CAnimSkeleton* GetSkeleton() { return m_pSkeleton; }
    float* GetSQTptr() { return m_pSQTs; }
    int GetSQTsize();
    EAGL4::Transform* GetGlobalMatrices() { return m_pGlobalMatrices; }
    int GetNumGlobalMatrices() { return m_numGlobalMatrices; }
private:
    CAnimSkeleton* m_pSkeleton;
    float* m_pSQTs;
    int m_SQTsize;
    EAGL4::Transform* m_pGlobalMatrices;
    int m_numGlobalMatrices;
};
void InitAnimPartSlotPool();
void CloseAnimPartSlotPool();
EAGL4::Transform* AnimBridgeNewTransform(char* name,int size);
void AnimBridgeDeleteTransform(EAGL4::Transform* pTransform);

namespace EAGL4Internal {
    extern void (*EAGL4Free)(void*,unsigned int);
}

inline void CAnimPart::Purge()
{
    m_pSkeleton=0;
    if(m_pSQTs) {
        ::operator delete[](m_pSQTs);
        m_pSQTs=0;
    }
    m_SQTsize=0;
    if(m_pGlobalMatrices) {
        EAGL4Internal::EAGL4Free(m_pGlobalMatrices,64);
        m_pGlobalMatrices=0;
    }
    m_numGlobalMatrices=0;
}

inline CAnimPart::~CAnimPart()
{
    Purge();
}

inline CAnimPart::CAnimPart() : m_pSkeleton(0), m_pSQTs(0), m_SQTsize(0),
    m_pGlobalMatrices(0), m_numGlobalMatrices(0) {}
