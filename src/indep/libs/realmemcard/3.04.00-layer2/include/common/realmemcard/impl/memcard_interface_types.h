#pragma once
#include "../memcard_interface.h"

namespace RealmcIface {
struct FileHeader
{
    unsigned int mFileHeaderVersion,mFileSize,mUserHeaderSize,mUserBodySize;
    unsigned int mUserHeaderSignature,mUserBodySignature,mFileHeaderSignature;
    FileHeader();
    void Clear();
    void Init(unsigned int headerSize,unsigned int bodySize,unsigned int fileSize,unsigned int headerSignature,unsigned int bodySignature);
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
    void Init(const char* entry,const wchar_t* content,char* header,char* body,const TitleInfo* title);
};
struct FindEntriesInfo
{
    char mEntryNamePattern[64];
    TitleInfo mTitleInfo;
    void Clear();
    void Init(const char* pattern,const TitleInfo* title);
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
    void InitBootupCheck(const BootupCheckParams* params);
    void InitLoad(unsigned int count,const char** entries,const wchar_t* content,const TitleInfo* title);
    void InitLoad(unsigned int count,const AutoloadEntry* entries,const TitleInfo* title);
    void InitFindEntries(const char* pattern,const TitleInfo* title);
    void InitSaveCheck(const char* entry,const SaveInfo* saveInfo,const TitleInfo* title);
    void InitSave(const char* entry,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* title);
    void InitDelete(unsigned int count,const char** entries,const wchar_t* content);
    void InitCheckCard(CardId card);
    void InitSetAutosave(AutosaveState state,unsigned int count,SaveReq** requests,const char* entry,CardId card);
    void InitMonitor();
};
}
