#include "../../../indep/src/frontend/MemoryCard/MemoryCardImp.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include <new>
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>

static const char* saveDirectoryName="NFS Most Wanted";
extern unsigned short gSaveType0[32];
extern unsigned short gSaveType1[32];
extern unsigned short gSaveType2[16];
#pragma data_seg(push, ".data$520")
unsigned short* MemoryCardImp::gEntryType[3]={gSaveType0,gSaveType1,gSaveType2};
#pragma data_seg(pop)
unsigned short MemoryCardImp::gContentName[32];

const char* MemoryCardImp::GetPrefix()
{
    return "";
}

RealmcIface::SaveInfo* MemoryCardImp::ConstructSaveInfo(
    MemoryCard::SaveType type, const char* entryName , int aSize)
{
    m_SaveReq.mSaveInfo = ::new ("MC_SaveInfo", 0) RealmcIface::SaveInfo;
    m_SaveReq.mSaveInfo->Clear();
    m_SaveReq.mSaveInfo->mTypeName = reinterpret_cast<wchar_t*>(gEntryType[type]);
    m_SaveReq.mSaveInfo->mContentName = reinterpret_cast<wchar_t*>(gContentName);
    m_SaveReq.mSaveInfo->mHeaderSize = 8;
    m_SaveReq.mSaveInfo->mBodySize = static_cast<unsigned int>(aSize);
    return m_SaveReq.mSaveInfo;
}

void MemoryCardImp::DestructSaveInfo()
{
    ::operator delete(m_SaveReq.mSaveInfo);
    m_SaveReq.mSaveInfo = 0;
}

const char* MemoryCardImp::GetTitleId()
{
    return "";
}

void MemoryCardImp::BootupCheckDone(RealmcIface::CardStatus status,RealmcIface::BootupCheckResults* pParam)
{
    char directory[256];
    WIN32_FIND_DATAA entry;
    SHGetFolderPathA(0,CSIDL_PERSONAL|CSIDL_FLAG_CREATE,0,0,directory);
    CreateDirectoryA(directory,0);
    bStrCat(directory,directory,"\\");
    bStrCat(directory,directory,saveDirectoryName);
    CreateDirectoryA(directory,0);
    MemoryCard::GetInstance()->m_pIMemcard->SetRootPath(directory);
    bStrCat(directory,directory,"\\*");
    HANDLE search=FindFirstFileA(directory,&entry);
    if (search!=INVALID_HANDLE_VALUE)
    {
        unsigned int count=1;
        if (FindNextFileA(search,&entry))
        {
            do { ++count; } while (FindNextFileA(search,&entry));
            if (count>2) pParam->mEntryFound=true;
        }
        FindClose(search);
    }
    else pParam->mEntryFound=false;
}
