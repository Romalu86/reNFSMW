#pragma once
#include "../memcard_interface.h"

namespace RealmcIface {
struct FileHeader
{
    unsigned int mFileHeaderVersion,mFileSize,mUserHeaderSize,mUserBodySize;
    unsigned int mUserHeaderSignature,mUserBodySignature,mFileHeaderSignature;
    FileHeader();
    void Clear();
    void Init(unsigned int,unsigned int,unsigned int,unsigned int,unsigned int);
};
enum EntryType { TYPE_FILE=0,TYPE_DIRECTORY=1,TYPE_UNKNOWN=2 };
struct FindResult
{
    long mFindhandle;
    CardStatus mStatus;
    EntryInfo mEntryInfo;
    EntryType mEntryType;
    FindResult();
    void Clear();
};
struct LoadInfo
{
    char mEntryName[64];
    const wchar_t* mContentName;
    char* mHeader;
    char* mBody;
    TitleInfo mTitleInfo;
    bool mTryLoad;
    void Clear();
    void Init(const char*,const wchar_t*,char*,char*,const TitleInfo*);
};
struct FindEntriesInfo
{
    char mEntryNamePattern[64];
    TitleInfo mTitleInfo;
    void Clear();
    void Init(const char*,const TitleInfo*);
};
struct McTask
{
    MemcardTask mTask;
    union Details
    {
        FindEntriesInfo mFindEntries;
        CardId mCheckCardId;
        CardStatus mMonitorStatus;
        struct { const BootupCheckParams* mBootupParams;CardStatus mCardStatus;
            BootupCheckResults mBootupResults; } mBootupCheck;
        struct { unsigned int mNumEntries,mCurEntry,mLastEntryFound;
            LoadInfo* mLoadInfos; } mLoad;
        struct { const char* mEntryName;const SaveInfo* mSaveInfo;
            const TitleInfo* mTitleInfo; } mSaveCheck;
        struct { const char* mEntryName;const char* mHeader;const char* mBody;
            const SaveInfo* mSaveInfo;const TitleInfo* mTitleInfo; } mSave;
        struct { unsigned int mNumEntries;const char* mEntryName;
            const char** mEntryNames;const wchar_t* mContentName; } mDelete;
        struct { AutosaveState mState;unsigned int mNumSaveReqs;
            SaveReq** mSaveReqs;const char* mEntryName;CardId mCardId; } mSetAutosave;
    } mDetails;
    void Clear();
    void InitBootupCheck(const BootupCheckParams*);
    void InitLoad(unsigned int,const char**,const wchar_t*,const TitleInfo*);
    void InitLoad(unsigned int,const AutoloadEntry*,const TitleInfo*);
    void InitFindEntries(const char*,const TitleInfo*);
    void InitSaveCheck(const char*,const SaveInfo*,const TitleInfo*);
    void InitSave(const char*,const char*,const char*,const SaveInfo*,const TitleInfo*);
    void InitDelete(unsigned int,const char**,const wchar_t*);
    void InitCheckCard(CardId);
    void InitSetAutosave(AutosaveState,unsigned int,SaveReq**,const char*,CardId);
    void InitMonitor();
};
}
