#pragma once
#include "MemoryCard.hpp"
class MemoryCardImp
{
public:
    MemoryCardImp();
    RealmcIface::SaveInfo* GetSaveInfo();
    RealmcIface::SaveReq** GetSaveReqArray();
    RealmcIface::SaveInfo* ConstructSaveInfo(MemoryCard::SaveType type,const char* entryName,int aSize);
    void DestructSaveInfo();
    void BootupCheckDone(RealmcIface::CardStatus status,RealmcIface::BootupCheckResults* pParam);
    const char* GetPrefix();
    const char* GetTitleId();
    static unsigned short* gEntryType[3];
    static unsigned short gContentName[];
private:
    RealmcIface::SaveReq* m_pSaveReq;
    RealmcIface::SaveReq m_SaveReq;
};

inline MemoryCardImp::MemoryCardImp()
{
    m_pSaveReq=&m_SaveReq;
    m_SaveReq.mNumSaves=1;
    m_SaveReq.mSaveInfo=0;
}

inline RealmcIface::SaveInfo* MemoryCardImp::GetSaveInfo()
{
    return m_SaveReq.mSaveInfo;
}

inline RealmcIface::SaveReq** MemoryCardImp::GetSaveReqArray()
{
    return &m_pSaveReq;
}
