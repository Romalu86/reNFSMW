#pragma once
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../../../libs/support/utility/UTLVector.h"
#include "../../misc/Hermes.h"
class MGamePlayMoment;
class MPursuitBreaker;

class SFXObj_MomentStrm : public CARSFX
{
public:
    SFXObj_MomentStrm();
    virtual ~SFXObj_MomentStrm();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Destroy() ;
    void InitSFX() ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

    struct stMomentDecription { UMath::Vector4 vPos; unsigned int key; };
    Hermes::HHANDLER mMsgReceiveMoment;
    Hermes::HHANDLER mMsgPursuitBreaker;
    UTL::FixedVector<stMomentDecription, 64, 16> mMomentPositonsList;
    SFXCTL_3DObjPos* m_p3DPos;
public:

    void AttachController(SFXCTL* psfxctl);
public:

    void ProcessUpdate();
public:

    static bool bHoldStream;
    static float m_TimeBeforeRetrigger;
    bool ShouldStreamPlay(unsigned int key, bool IsQueueing, float dist_sqrd);
    static void CBPlayMomentStream();
public:

    eVOL_MOMENT VolSlot;
public:

    bool m_IsPositioned;
public:

    __declspec(align(16)) bVector3 fPosition;
public:

    bVector3 fVector;
public:

    bVector3 fVelocity;
public:

    unsigned int m_CurMoment;
    stMomentDecription* mHeldMoment;
    bool UseUserPos;
public:

    void CommitStreamReq(UMath::Vector4 pos4, unsigned int collectionkey);
public:

    unsigned int mPcCarWorldID;

    bool mPcExtraMomentFlag;
    void ReceiveMoment(const MGamePlayMoment& message);
    void ReceivePursuitBreaker(const MPursuitBreaker& message);
};

class SFXCTL_3DMomentPos : public SFXCTL_3DObjPos
{
public:

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline SndBase::TypeInfo* SFXObj_MomentStrm::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DMomentPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
