#include "../../../../../../src/Identifiers/EngineFlags.hpp"
#include "../../../../../../src/Identifiers/Resources.hpp"
#include "../../../include/common/realmemcard/memcard_interface.h"
#include "FixedText.h"
#include "../../../include/common/realmemcard/memcard_system.h"
#include "../../../include/common/realmemcard/impl/memcard_interface_types.h"
#include "../../../include/common/realmemcard/impl/memcard_interface_impl.h"
#include <cstring>
#include <cwchar>
#include <new>

namespace RealmcIface {
static MemcardInterface* gInstance;
extern const char* allEntriesPattern;

MemcardInterface* MemcardInterface::CreateInstance(Realmc::SystemInterface* iSystem,IGameInterface* iGame,GameInfo* gameInfo)
{
    Realmc::SetMemAllocator(iSystem->mAllocator);
    if(!gInstance)
    {
        void* memory=Realmc::AllocateMemSize(0,sizeof(MemcardInterface),0,0,0);
        gInstance=memory ? ::new(memory) MemcardInterface(iSystem,iGame,gameInfo) : 0;
    }
    return gInstance;
}
MemcardInterface::MemcardInterface(Realmc::SystemInterface* iSystem,IGameInterface* iGame,GameInfo* gameInfo)
{
    void* memory=Realmc::AllocateMemSize(0,sizeof(MemcardInterfaceImpl),0,0,0);
    mImpl=memory ? ::new(memory) MemcardInterfaceImpl(iSystem,iGame,gameInfo) : 0;
}
MemcardInterface::~MemcardInterface() { if(mImpl)delete mImpl; }
void MemcardInterface::Release()
{
    if(gInstance)
    {
        gInstance->~MemcardInterface();
        Realmc::FreeMemSize(gInstance,sizeof(MemcardInterface));
    }
    gInstance=0;
}
const char* MemcardInterface::GetFilterForAllEntries() { return allEntriesPattern; }
#pragma optimize("s",on)
#pragma optimize("y",off)
void MemcardInterface::BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const char** entryNames,wchar_t* content)
{ mImpl->TaskManagerBootupCheck(params,nEntries,entryNames,content); }
void MemcardInterface::BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const AutoloadEntry* autoloadEntries)
{ mImpl->TaskManagerBootupCheck(params,nEntries,autoloadEntries); }
void MemcardInterface::SaveCheck(const char* entryName,const SaveInfo* saveInfo,const TitleInfo* titleInfo)
{
    if (titleInfo) mImpl->TaskManagerSaveCheck(entryName,saveInfo,titleInfo);
    else mImpl->TaskManagerSaveCheck(entryName,saveInfo,0);
}
void MemcardInterface::Save(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* titleInfo)
{
    if (titleInfo) mImpl->TaskManagerSave(entryName,header,body,saveInfo,titleInfo);
    else mImpl->TaskManagerSave(entryName,header,body,saveInfo,0);
}
void MemcardInterface::Load(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo)
{
    if (titleInfo && (titleInfo->mDataFormat==FORMAT_RAW || titleInfo->mTitleType==TITLE_ALTERNATE)) mImpl->TaskManagerLoad(entryName,header,body,contentName,titleInfo);
    else mImpl->TaskManagerLoad(entryName,header,body,contentName,0);
}
void MemcardInterface::Delete(const char* entryName,const wchar_t* contentName) { mImpl->TaskManagerDelete(entryName,contentName); }
void MemcardInterface::DeleteMultiple(unsigned int nEntryNames,const char** entryNames,const wchar_t* contentName) { mImpl->TaskManagerDeleteMultiple(nEntryNames,entryNames,contentName); }
void MemcardInterface::FindEntries(const char* entryNamePattern,const TitleInfo* titleInfo)
{
    if (titleInfo && (titleInfo->mDataFormat==FORMAT_RAW || titleInfo->mTitleType==TITLE_ALTERNATE)) mImpl->TaskManagerFindEntries(entryNamePattern,titleInfo);
    else mImpl->TaskManagerFindEntries(entryNamePattern,0);
}
void MemcardInterface::MessageDone(MessageChoices choice) { mImpl->MessageDone(choice); }
void MemcardInterface::CheckCard(CardId cardId) { mImpl->TaskManagerCheckCard(cardId); }
void MemcardInterface::SetActiveCard(CardId cardId) { mImpl->SetActiveCard(cardId); }
void MemcardInterface::SetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId)
{ mImpl->TaskManagerSetAutosave(state,nSaveReqs,saveReqs,entryName,cardId); }
void MemcardInterface::SetMonitor(MonitorState state) { mImpl->TaskManagerSetMonitor(state); }
void MemcardInterface::SetMessage(MessageState state,unsigned int message) { mImpl->SetMessage(state,message); }
#pragma optimize("",on)

const wchar_t* MemcardInterface::GetCardName() { return mImpl->GetCardName(); }
const wchar_t* MemcardInterface::GetCardName(CardId cardId) { return mImpl->GetCardName(cardId); }
MemcardTask MemcardInterface::Update(unsigned int elapsedTime) { return mImpl->Update(elapsedTime); }
unsigned int MemcardInterface::CalcSaveSize(const SaveInfo* saveInfo,DataFormat dataFormat) { return mImpl->CalcSaveSize(saveInfo,dataFormat); }
void MemcardInterface::SetMaxCardNameLength(unsigned int maxLength) { mImpl->SetMaxCardNameLength(maxLength); }
void MemcardInterface::ConvertAsciiToSjisString(const char* asciiStr,wchar_t* sjisStr) { mImpl->ConvertAsciiToSjisString(asciiStr,sjisStr); }
Realmc::Interface* MemcardInterface::GetLowlevelInterface() { return mImpl->GetLowlevelInterface(); }
bool MemcardInterface::IsResettable() { return mImpl->IsResettable(); }
void MemcardInterface::SetRootPath(const char* path) { mImpl->SetRootPath(path); }

void IGameInterface::CardChanged(CardStatus status)
{
}

GameInfo::GameInfo(const wchar_t* gameTitle,const char* titleId,bool multipleSaveTypesUsed,bool multitapSupported)
{
    std::memset(mGameTitle,0,sizeof mGameTitle);
    std::memcpy(mGameTitle,gameTitle,std::wcslen(gameTitle)*sizeof(wchar_t));
    mTitleId=titleId;
    mMultipleSaveTypesUsed=multipleSaveTypesUsed;
    mMultitapSupported=multitapSupported;
}

void GameInfo::Clear()
{
    std::memset(mGameTitle,0,sizeof mGameTitle);
    mTitleId=0;
    mMultipleSaveTypesUsed=false;
    mMultitapSupported=false;
}

Ps2SaveInfo::Ps2SaveInfo() { Clear(); }
void Ps2SaveInfo::Clear()
{
    mIconSysData=0;
    mIconSysDataSize=0;
    mStaticIconData=0;
    mStaticIconDataSize=0;
    mStaticIconFilename=0;
    mCopyIconData=0;
    mCopyIconDataSize=0;
    mCopyIconFilename=0;
    mDeleteIconData=0;
    mDeleteIconDataSize=0;
    mDeleteIconFilename=0;
}

XboxSaveInfo::XboxSaveInfo() { Clear(); }
void XboxSaveInfo::Clear()
{
    mImageData=0;
    mImageDataSize=0;
}

GcSaveInfo::GcSaveInfo() { Clear(); }
void GcSaveInfo::Clear()
{
    mComment1=0;
    mComment1Size=0;
    mComment2=0;
    mComment2Size=0;
    mIconDataInfo=0;
    mBannerDataInfo=0;
}

SaveInfo::SaveInfo() : mPs2Info(),mXboxInfo(),mGcInfo() { Clear(); }
void SaveInfo::Clear()
{
    mPs2Info.Clear();
    mXboxInfo.Clear();
    mGcInfo.Clear();
    mHeaderSize=0;
    mBodySize=0;
    mTypeName=0;
    mContentName=0;
}

TimeInfo::TimeInfo() { Clear(); }
void TimeInfo::Clear()
{
    mCreated=0;
    mLastModified=0;
    mLastAccessed=0;
}

EntryInfo::EntryInfo() : mTime() { Clear(); }
void EntryInfo::Clear()
{
    mName=0;
    mStatus=STATUS_ENTRY_CORRUPTED;
    mEntryBlocks=0;
    mUserDataSize=0;
    mTime.Clear();
    std::memset(mCompanyCode,0,sizeof mCompanyCode);
    std::memset(mGameCode,0,sizeof mGameCode);
}

CardInfo::CardInfo() { Clear(); }
void CardInfo::Clear()
{
    mCardId=CARD_UNKNOWN;
    mStatus=STATUS_UNKNOWN;
    mFreeSpace=0;
    mFreeFiles=0;
    mTotalSpace=0;
    mFreeSpaceOverLimit=false;
    mTotalSpaceOverLimit=false;
}

SaveReq::SaveReq() { Clear(); }
void SaveReq::Clear()
{
    mNumSaves=0;
    mSaveInfo=0;
}

void BootupCheckParams::Clear()
{
    mEntryNamePattern=0;
    mNumSaveTypes=0;
    mSaveReqs=0;
    mValidCardIds=MEMCARD_ALL_CARD_IDS;
}

void BootupCheckResults::Clear()
{
    mFirstGoodCard=CARD_UNKNOWN;
    mEntryFound=false;
    mNumBlocksNeeded=0;
}

void TitleInfo::Clear()
{
    mTitleType=TITLE_DEFAULT;
    mTitleId=0;
    mNameType=NAME_ENTRY;
    mDataFormat=FORMAT_LAYER2;
}

void TitleInfo::Init(TitleType titleType,const char* titleId,NameType nameType,DataFormat dataFormat)
{
    mTitleType=titleType;
    mTitleId=titleId;
    mNameType=nameType;
    mDataFormat=dataFormat;
}

FileHeader::FileHeader() { Clear(); }
void FileHeader::Clear()
{
    mFileHeaderVersion=0;
    mFileSize=0;
    mUserHeaderSize=0;
    mUserBodySize=0;
    mUserHeaderSignature=0;
    mUserBodySignature=0;
    mFileHeaderSignature=0;
}
void FileHeader::Init(unsigned int headerSize,unsigned int bodySize,unsigned int fileSize,
    unsigned int headerSignature,unsigned int bodySignature)
{
    mUserHeaderSize=headerSize;
    mUserBodySize=bodySize;
    mFileSize=fileSize;
    mUserHeaderSignature=headerSignature;
    mUserBodySignature=bodySignature;
    mFileHeaderVersion=MEMCARD_FORMAT_VERSION_TWO_INT;
    mFileHeaderSignature=0;
}
FindResult::FindResult() : mEntryInfo() { Clear(); }
void FindResult::Clear()
{
    mFindhandle=0;
    mStatus=STATUS_UNKNOWN;
    mEntryType=TYPE_UNKNOWN;
    mEntryInfo.Clear();
}
void LoadInfo::Clear()
{
    std::memset(mEntryName,0,sizeof mEntryName);
    mContentName=0;mHeader=0;mBody=0;
    mTitleInfo.Clear();mTryLoad=false;
}
void LoadInfo::Init(const char* entry,const wchar_t* content,char* header,char* body,
    const TitleInfo* title)
{
    Clear();
    CopyFixedText(mEntryName,entry,sizeof mEntryName);
    mContentName=content;mHeader=header;mBody=body;
    if(title)mTitleInfo=*title;
    mTryLoad=false;
}
void FindEntriesInfo::Clear()
{
    std::memset(mEntryNamePattern,0,sizeof mEntryNamePattern);
    mTitleInfo.Clear();
}
void FindEntriesInfo::Init(const char* pattern,const TitleInfo* title)
{
    Clear();
    CopyFixedText(mEntryNamePattern,pattern,sizeof mEntryNamePattern);
    if(title)mTitleInfo=*title;
}
void McTask::Clear() { mTask=TASK_NONE; }
void McTask::InitBootupCheck(const BootupCheckParams* params)
{
    mTask=TASK_BOOTUPCHECK;
    mDetails.mBootupCheck.mBootupParams=params;
    mDetails.mBootupCheck.mCardStatus=STATUS_UNKNOWN;
    mDetails.mBootupCheck.mBootupResults.Clear();
}
void McTask::InitLoad(unsigned int count,const char** entries,const wchar_t* content,
    const TitleInfo* title)
{
    mTask=TASK_LOAD;
    mDetails.mLoad.mNumEntries=count;
    mDetails.mLoad.mCurEntry=0;
    mDetails.mLoad.mLastEntryFound=0;
    mDetails.mLoad.mLoadInfos=static_cast<LoadInfo*>(Realmc::AllocateMem(0,count*sizeof(LoadInfo),0,4,0));
    for(unsigned int i=0;i<count;++i)
        mDetails.mLoad.mLoadInfos[i].Init(entries[i],content,0,0,title);
}
void McTask::InitLoad(unsigned int count,const AutoloadEntry* entries,const TitleInfo* title)
{
    mTask=TASK_LOAD;
    mDetails.mLoad.mNumEntries=count;
    mDetails.mLoad.mCurEntry=0;
    mDetails.mLoad.mLastEntryFound=0;
    mDetails.mLoad.mLoadInfos=static_cast<LoadInfo*>(Realmc::AllocateMem(0,count*sizeof(LoadInfo),0,4,0));
    for(unsigned int i=0;i<count;++i)
        mDetails.mLoad.mLoadInfos[i].Init(entries[i].entryName,entries[i].content,0,0,title);
}
void McTask::InitFindEntries(const char* pattern,const TitleInfo* title)
{
    mTask=TASK_FINDENTRIES;mDetails.mFindEntries.Init(pattern,title);
}
void McTask::InitSaveCheck(const char* entry,const SaveInfo* save,const TitleInfo* title)
{
    mTask=TASK_SAVECHECK;
    mDetails.mSaveCheck.mEntryName=entry;
    mDetails.mSaveCheck.mSaveInfo=save;
    mDetails.mSaveCheck.mTitleInfo=title;
}
void McTask::InitSave(const char* entry,const char* header,const char* body,
    const SaveInfo* save,const TitleInfo* title)
{
    mTask=TASK_SAVE;
    mDetails.mSave.mEntryName=entry;
    mDetails.mSave.mHeader=header;
    mDetails.mSave.mBody=body;
    mDetails.mSave.mSaveInfo=save;
    mDetails.mSave.mTitleInfo=title;
}
void McTask::InitDelete(unsigned int count,const char** entries,const wchar_t* content)
{
    mTask=TASK_DELETE;
    mDetails.mDelete.mNumEntries=count;
    mDetails.mDelete.mContentName=content;
    if(count==1)mDetails.mDelete.mEntryName=*entries;
    else mDetails.mDelete.mEntryNames=entries;
}
void McTask::InitCheckCard(CardId card)
{
    mTask=TASK_CHECKCARD;mDetails.mCheckCardId=card;
}
void McTask::InitSetAutosave(AutosaveState state,unsigned int count,SaveReq** requests,
    const char* entry,CardId card)
{
    mTask=TASK_SETAUTOSAVE;
    mDetails.mSetAutosave.mState=state;
    mDetails.mSetAutosave.mNumSaveReqs=count;
    mDetails.mSetAutosave.mSaveReqs=requests;
    mDetails.mSetAutosave.mEntryName=entry;
    mDetails.mSetAutosave.mCardId=card;
}
void McTask::InitMonitor()
{
    mTask=TASK_CHECKCARD;mDetails.mMonitorStatus=STATUS_UNKNOWN;
}

}
