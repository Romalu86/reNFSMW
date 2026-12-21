#pragma once
#include "MemoryCard.hpp"
class MemoryCardImp
{
public:
    MemoryCardImp();
    RealmcIface::SaveInfo* GetSaveInfo();
    RealmcIface::SaveReq** GetSaveReqArray();
    RealmcIface::SaveInfo* ConstructSaveInfo(MemoryCard::SaveType,const char*,int);
    void DestructSaveInfo();
    void BootupCheckDone(RealmcIface::CardStatus,RealmcIface::BootupCheckResults*);
    const char* GetPrefix();
    const char* GetTitleId();
    static unsigned short* gEntryType[3];
    static unsigned short gContentName[];
private:
    RealmcIface::SaveReq* m_pSaveReq;
    RealmcIface::SaveReq m_SaveReq;
};

// SaveReq construction performs its own two-field SDK initialization.
// PC 00517C30.
inline MemoryCardImp::MemoryCardImp()
{
    m_pSaveReq=&m_SaveReq;
    m_SaveReq.mNumSaves=1;
    m_SaveReq.mSaveInfo=0;
}

// PC 00517C60.
inline RealmcIface::SaveInfo* MemoryCardImp::GetSaveInfo()
{
    return m_SaveReq.mSaveInfo;
}

// PC 00517C70.
inline RealmcIface::SaveReq** MemoryCardImp::GetSaveReqArray()
{
    return &m_pSaveReq;
}

