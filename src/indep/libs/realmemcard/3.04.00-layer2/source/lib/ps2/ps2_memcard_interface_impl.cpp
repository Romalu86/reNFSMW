#include "../../../../../../src/Identifiers/EngineFlags.hpp"
#include "../../../../../../src/Identifiers/Resources.hpp"
#include <C99Format.h>
#include <cerrno>
#include "../../../include/common/realmemcard/impl/memcard_interface_impl.h"
#include "FixedText.h"
#include "../cmn/memcard_taskmanager.h"
#include "../cmn/MemoryCardMessage.hpp"
#include <cstring>
#include <cstdio>
#include <ctime>
#include <cstdint>
#include <direct.h>
#include <io.h>
#include <share.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <new>

namespace RealmcIface {
const char* allEntriesPattern="*";
static const wchar_t* operationContentName;
static _finddata_t findData;

static unsigned int ConvertFileTime(std::time_t value)
{
    if(value<0)return 0;
    const std::tm* time=std::localtime(&value);
    if(!time)return 0;
    const unsigned int year=static_cast<unsigned int>(time->tm_year-100);
    unsigned int seconds=((year*365u+time->tm_yday)*24u+time->tm_hour)*3600u+
        time->tm_min*60u+time->tm_sec;
    unsigned int leap=(year>>2)+1u;
    if((year&3u)==0 && time->tm_mon<=1)--leap;
    return seconds+leap*86400u;
}
static void FindPathEntry(FindResult& result,const char* path)
{
    std::memset(&findData,0,sizeof findData);
    const bool first=result.mFindhandle==0;
    bool failed;
    if(first)
    {
        result.mFindhandle=static_cast<long>(_findfirst(path,&findData));
        failed=result.mFindhandle==-1;
    }
    else failed=_findnext(result.mFindhandle,&findData)!=0;
    if(failed)
    {
        result.mStatus=STATUS_ENTRY_NOT_FOUND;
        _findclose(result.mFindhandle);result.mFindhandle=0;
        return;
    }
    result.mStatus=STATUS_OK;
    result.mEntryType=static_cast<EntryType>((findData.attrib>>4)&1);
    result.mEntryInfo.mName=findData.name;
    if(findData.size==0)
    {
        result.mEntryInfo.mStatus=STATUS_ENTRY_CORRUPTED;
        return;
    }
    result.mEntryInfo.mEntryBlocks=findData.size;
    if(first)
    {
        const int size=static_cast<int>(findData.size-28u);
        result.mEntryInfo.mUserDataSize=size<0 ? 0u : static_cast<unsigned int>(size);
        result.mEntryInfo.mStatus=size<0 ? STATUS_ENTRY_CORRUPTED : STATUS_OK;
    }
    else
    {
        result.mEntryInfo.mStatus=STATUS_OK;
        result.mEntryInfo.mUserDataSize=findData.size-28u;
    }
    result.mEntryInfo.mTime.mCreated=ConvertFileTime(findData.time_create);
    result.mEntryInfo.mTime.mLastModified=ConvertFileTime(findData.time_write);
    result.mEntryInfo.mTime.mLastAccessed=ConvertFileTime(findData.time_access);
}
static void _SplitPath(const char* path,char* dirname,char* filename)
{
    char copy[64];C99Format::Print(copy,sizeof copy,"%s",path);
    char* separator=0;
    for(unsigned int n=static_cast<unsigned int>(std::strlen(copy));n && !separator;--n)
        if(copy[n]=='\\' || copy[n]=='/') { separator=copy+n;*separator=0; }
    CopyFixedText(dirname,copy,31);
    CopyFixedText(filename,separator+1,31);
}
static bool CreateSaveDirectory(const char* path) { return _mkdir(path)==0; }

MemcardInterfaceImpl::MemcardInterfaceImpl(Realmc::SystemInterface* iSystem,IGameInterface* iGame,GameInfo* gameInfo)
    : mISystem(*iSystem),mIGame(iGame),mGameInfo(*gameInfo),mAutosaveEnabled(false),
      mActiveTask(TASK_NONE),mActiveSubtask(SUBTASK_NONE),mUserChoice(CHOICE_NONE),
      mMessageShowing(false),mHiddenMessages(0),mForceMessages(0),mIsResettable(true),
      mMonitorState(MONITOR_OFF),mCardInfo(),mFileSize(0),mEntryInfo(),mBlockSize(0),
      mFilehandle(0),mFileHeader(),mUserHeader(0),mUserBody(0),mEntryFound(false),
      mDataFormat(FORMAT_LAYER2),mTaskStatus(TASK_CONTINUE),mBlocksNeeded(0),mEntryList(0),
      mNumEntries(0),mCurEntry(0),directoryFind_(),fileFind_(),mFileFound(false),
      taskResult_(RESULT_UNKNOWN),cardStatus_(STATUS_UNKNOWN),mNameType(NAME_ENTRY),saveWritesData_(1)
{

    std::memset(&mStartGameInfo,0,12);
    std::memset(&mFileInfo,0,sizeof mFileInfo);
    void* memory=Realmc::AllocateMemSize(0,sizeof(TaskManager),0,0,0);
    mTaskManager=memory ? ::new(memory) TaskManager(this,iGame) : 0;
    std::memset(mEntryName,0,sizeof mEntryName);
    std::memset(&mStartGameInfo,0,sizeof mStartGameInfo);
    std::memset(&mFileInfo,0,sizeof mFileInfo);
    Realmc::SystemInterface copy=*iSystem;
    mIMemcard=static_cast<Realmc::InterfaceImp*>(Realmc::Interface::CreateInstance(copy));
}
MemcardInterfaceImpl::~MemcardInterfaceImpl()
{
    mIMemcard->Release();mIMemcard=0;mIGame=0;
    if(mTaskManager)delete mTaskManager;
    mTaskManager=0;
    std::memset(&mGameInfo,0,sizeof mGameInfo);
}
void MemcardInterfaceImpl::BootupCheck(const BootupCheckParams* params)
{ mIMemcard->CheckMessageCompatibility();mActiveTask=TASK_BOOTUPCHECK; }
void MemcardInterfaceImpl::SaveCheck(const char* entryName,unsigned int nSaveReqs,SaveReq** saveReqs)
{
    std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,entryName,31);
    cardStatus_=STATUS_UNKNOWN;saveWritesData_=0;taskResult_=RESULT_UNKNOWN;
    mActiveTask=TASK_SAVECHECK;mActiveSubtask=SUBTASK_SAVE_OVERWRITE_CONFIRM;
}
void MemcardInterfaceImpl::Save(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo)
{
    std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,entryName,31);
    operationContentName=saveInfo->mContentName;
    mUserHeader=const_cast<char*>(header);mUserBody=const_cast<char*>(body);
    const unsigned int hs=saveInfo->mHeaderSize,bs=saveInfo->mBodySize;
    const unsigned int bodySignature=_CalcSignature(body,bs);
    const unsigned int headerSignature=_CalcSignature(header,hs);
    mFileHeader.Init(hs,bs,hs+bs+28u,headerSignature,bodySignature);
    mFileHeader.mFileHeaderSignature=_CalcSignature(&mFileHeader,24);
    cardStatus_=STATUS_UNKNOWN;taskResult_=RESULT_UNKNOWN;saveWritesData_=1;
    mActiveTask=TASK_SAVE;mActiveSubtask=SUBTASK_SAVE_OVERWRITE_CONFIRM;
}
void MemcardInterfaceImpl::Load(const char* entryName,char* header,char* body,const wchar_t* contentName)
{
    mDataFormat=FORMAT_LAYER2;mNameType=NAME_ENTRY;
    std::memset(mDirName,0,sizeof mDirName);std::memset(mEntryName,0,sizeof mEntryName);
    CopyFixedText(mDirName,entryName,31);CopyFixedText(mEntryName,entryName,31);
    operationContentName=contentName;mUserHeader=header;mUserBody=body;mFileHeader.Clear();
    cardStatus_=STATUS_UNKNOWN;taskResult_=RESULT_UNKNOWN;
    mActiveTask=TASK_LOAD;mActiveSubtask=SUBTASK_LOAD_LOAD;
}
void MemcardInterfaceImpl::LoadAlternate(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo)
{
    mDataFormat=titleInfo->mDataFormat;mNameType=titleInfo->mNameType;
    std::memset(mDirName,0,sizeof mDirName);std::memset(mEntryName,0,sizeof mEntryName);
    if(titleInfo->mNameType==NAME_ENTRY) { CopyFixedText(mDirName,entryName,31);CopyFixedText(mEntryName,entryName,31); }
    else _SplitPath(entryName,mDirName,mEntryName);
    operationContentName=contentName;mUserHeader=header;mUserBody=body;mFileHeader.Clear();
    cardStatus_=STATUS_UNKNOWN;taskResult_=RESULT_UNKNOWN;
    mActiveTask=TASK_LOAD;mActiveSubtask=SUBTASK_LOAD_LOAD;
}
void MemcardInterfaceImpl::Delete(const char* entryName,const wchar_t* contentName)
{
    mCurEntry=0;mNumEntries=1;mEntryFound=false;
    std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,entryName,31);
    cardStatus_=STATUS_UNKNOWN;taskResult_=RESULT_UNKNOWN;
    mActiveTask=TASK_DELETE;mActiveSubtask=SUBTASK_DELETE_CONFIRM;operationContentName=contentName;
}
void MemcardInterfaceImpl::DeleteMultiple(unsigned int nEntryNames,const char** entryNames,const wchar_t* contentName)
{
    mNumEntries=nEntryNames;mEntryList=entryNames;mCurEntry=0;mEntryFound=false;
    std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,entryNames[mCurEntry],31);
    cardStatus_=STATUS_UNKNOWN;taskResult_=RESULT_UNKNOWN;
    mActiveTask=TASK_DELETE;mActiveSubtask=SUBTASK_DELETE_CONFIRM;operationContentName=contentName;
}
void MemcardInterfaceImpl::FindEntries(const char* entryNamePattern)
{
    mNameType=NAME_ENTRY;
    std::memset(mDirName,0,sizeof mDirName);std::memset(mEntryName,0,sizeof mEntryName);std::memset(mFileName,0,sizeof mFileName);
    CopyFixedText(mDirName,entryNamePattern,31);CopyFixedText(mEntryName,entryNamePattern,31);
    mTaskManager->ClearEntries();cardStatus_=STATUS_UNKNOWN;mEntryFound=false;mFileFound=false;
    taskResult_=RESULT_UNKNOWN;mActiveTask=TASK_FINDENTRIES;
}
void MemcardInterfaceImpl::FindEntriesAlternate(const char* entryNamePattern,const TitleInfo* titleInfo)
{
    mNameType=titleInfo->mNameType;
    std::memset(mDirName,0,sizeof mDirName);std::memset(mEntryName,0,sizeof mEntryName);std::memset(mFileName,0,sizeof mFileName);
    if(titleInfo->mNameType==NAME_ENTRY) { CopyFixedText(mDirName,entryNamePattern,31);CopyFixedText(mEntryName,entryNamePattern,31); }
    else _SplitPath(entryNamePattern,mDirName,mEntryName);
    std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,entryNamePattern,31);
    mTaskManager->ClearEntries();cardStatus_=STATUS_UNKNOWN;mEntryFound=false;mFileFound=false;
    taskResult_=RESULT_UNKNOWN;mActiveTask=TASK_FINDENTRIES;
}
void MemcardInterfaceImpl::CheckCard(CardId cardId) { mActiveTask=TASK_CHECKCARD; }
void MemcardInterfaceImpl::SetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId)
{
    if(state==AUTOSAVE_ENABLE) { mAutosaveEnabled=true;mActiveTask=TASK_SETAUTOSAVE; }
    else { mAutosaveEnabled=false;mTaskManager->CompleteTask(RESULT_SUCCESS,STATUS_OK,&state); }
}
const wchar_t* MemcardInterfaceImpl::GetCardName()
{ return mIMemcard->GetCardName(*reinterpret_cast<const Realmc::CardID*>(cardSelection_)); }
const wchar_t* MemcardInterfaceImpl::GetCardName(CardId cardId) { return GetCardName(); }
unsigned int MemcardInterfaceImpl::CalcSaveSize(const SaveInfo* saveInfo,DataFormat dataFormat) { return saveInfo->mHeaderSize+saveInfo->mBodySize+28u; }
void MemcardInterfaceImpl::SetRootPath(const char* path) { CopyFixedText(rootPath_,path,260); }
unsigned int MemcardInterfaceImpl::_CalcSignature(const void* data,unsigned int size) { return RealmcUtils::Crc32(data,static_cast<int>(size)); }
void MemcardInterfaceImpl::ConvertAsciiToSjisString(const char* asciiStr,wchar_t* sjisStr) {}
void MemcardInterfaceImpl::SetMaxCardNameLength(unsigned int maxCardNameLength) {}
void MemcardInterfaceImpl::SetActiveCard(CardId cardId) {}
void MemcardInterfaceImpl::_CheckForCardRemoval() {}
void MemcardInterfaceImpl::_ProcessBootupCheck(const Realmc::Message* message)
{
    taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;mActiveTask=TASK_NONE;
    BootupCheckResults results;results.mFirstGoodCard=PORT5_SLOT1;
    _ClearMessage();mTaskManager->CompleteTask(RESULT_SUCCESS,STATUS_OK,&results);
}
void MemcardInterfaceImpl::_ProcessCheckCard(const Realmc::Message* message)
{
    mCardInfo.Clear();_diskfree_t info={};
    if(_getdiskfree(_getdrive(),&info)==0)
    { mCardInfo.mFreeSpace=info.avail_clusters;mCardInfo.mStatus=STATUS_OK;mCardInfo.mTotalSpace=info.total_clusters; }
    else mCardInfo.mStatus=STATUS_CARD_ERROR;
    taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;mActiveTask=TASK_NONE;
    _ClearMessage();mTaskManager->CompleteTask(RESULT_SUCCESS,mCardInfo.mStatus,&mCardInfo);
}
void MemcardInterfaceImpl::_ProcessSetAutosave(const Realmc::Message* message)
{
    mAutosaveEnabled=true;taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;mActiveTask=TASK_NONE;
    AutosaveState state=AUTOSAVE_ENABLE;mTaskManager->CompleteTask(RESULT_SUCCESS,STATUS_OK,&state);
}
void MemcardInterfaceImpl::_ProcessFindEntries(const Realmc::Message* message)
{
    char path[260];C99Format::Print(path, sizeof(path), "%s/%s",rootPath_,mDirName);
    directoryFind_.Clear();FindPathEntry(directoryFind_,path);
    while(directoryFind_.mStatus==STATUS_OK)
    {
        if(directoryFind_.mEntryType==TYPE_DIRECTORY)
        {
            mFileFound=false;
            const char* name=directoryFind_.mEntryInfo.mName;
            if(std::strcmp(name,".")!=0 && std::strcmp(name,"..")!=0)
            {
                mEntryFound=true;std::memset(mDirName,0,sizeof mDirName);std::memset(mFileName,0,sizeof mFileName);
                CopyFixedText(mDirName,name,31);
                if(mNameType==NAME_ENTRY) { std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,mDirName,31); }
                mEntryInfo.Clear();char filePath[260];C99Format::Print(filePath, sizeof(filePath), "%s/%s/%s",rootPath_,mDirName,mEntryName);
                fileFind_.Clear();FindPathEntry(fileFind_,filePath);
                if(fileFind_.mStatus==STATUS_OK && fileFind_.mEntryType==TYPE_FILE)
                {
                    CopyFixedText(mFileName,fileFind_.mEntryInfo.mName,31);mEntryInfo=fileFind_.mEntryInfo;mFileFound=true;
                    _findclose(fileFind_.mFindhandle);fileFind_.mFindhandle=0;
                }
                if(mNameType==NAME_ENTRY) { mEntryInfo.mName=mDirName;mTaskManager->FoundEntry(&mEntryInfo); }
                else if(mFileFound)
                { char namePath[64]={};C99Format::Print(namePath, sizeof(namePath), "%s/%s",mDirName,mFileName);mEntryInfo.mName=namePath;mTaskManager->FoundEntry(&mEntryInfo); }
            }
        }
        FindPathEntry(directoryFind_,path);
    }
    taskResult_=RESULT_SUCCESS;cardStatus_=(mNameType==NAME_ENTRY ? mEntryFound : mFileFound) ? STATUS_OK : STATUS_ENTRY_NOT_FOUND;
    mActiveTask=TASK_NONE;mTaskManager->CompleteTask(RESULT_SUCCESS,cardStatus_,0);
}
void MemcardInterfaceImpl::_ProcessSave(const Realmc::Message* message)
{
    switch(mActiveSubtask)
    {
    case SUBTASK_SAVE_OVERWRITE_CONFIRM:
    {
        char path[260]={};C99Format::Print(path, sizeof(path), "%s/%s",rootPath_,mEntryName);
        fileFind_.Clear();bool directory=false;FindPathEntry(fileFind_,path);
        while(fileFind_.mStatus==STATUS_OK)
        {
            if(fileFind_.mEntryType==TYPE_DIRECTORY)directory=true;
            FindPathEntry(fileFind_,path);if(directory)break;
        }
        if(!directory)mActiveSubtask=SUBTASK_SAVE_SAVE;
        else { Realmc::MemoryCardMessage msg;msg.TRC_msg(7,MEMCARD_CONFIRMATION_OPTIONS);_ProcessGuidelinesMessage(&msg);mActiveSubtask=SUBTASK_SAVE_WAIT_FOR_OVERWRITE_CONFIRMATION; }
        break;
    }
    case SUBTASK_SAVE_WAIT_FOR_OVERWRITE_CONFIRMATION:
        if(mUserChoice==CHOICE_OPTION1) { cardStatus_=STATUS_OK;taskResult_=RESULT_CANCELLED;mActiveSubtask=SUBTASK_SAVE_DONE; }
        else if(mUserChoice==CHOICE_OPTION2)mActiveSubtask=SUBTASK_SAVE_SAVE;
        break;
    case SUBTASK_SAVE_SAVE:
    {
        if(!saveWritesData_) { taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;mActiveSubtask=SUBTASK_SAVE_DONE;break; }
        char path[260]={};C99Format::Print(path, sizeof(path), "%s/%s",rootPath_,mEntryName);CreateSaveDirectory(path);
        std::memset(path,0,sizeof path);C99Format::Print(path, sizeof(path), "%s/%s/%s",rootPath_,mEntryName,mEntryName);
        mIsResettable=false;
        mFilehandle=_sopen(path,MEMCARD_OPEN_BINARY_TRUNCATE,_SH_DENYNO,MEMCARD_READ_WRITE_PERMISSIONS);
        if(mFilehandle!=-1)
        {
            for(unsigned int part=0;part<3;++part)
            {
                const void* data;
                unsigned int bytes;
                if(part==0)
                {
                    data=&mFileHeader;bytes=28;
                }
                else if(part==1)
                {
                    if(!mFileHeader.mUserHeaderSize || !mUserHeader || taskResult_==RESULT_FAILED) continue;
                    data=mUserHeader;bytes=mFileHeader.mUserHeaderSize;
                }
                else
                {
                    if(!mFileHeader.mUserBodySize || !mUserBody || taskResult_==RESULT_FAILED) continue;
                    data=mUserBody;bytes=mFileHeader.mUserBodySize;
                }
                const int written=_write(mFilehandle,data,bytes);
                if(written==static_cast<int>(bytes)) continue;
                taskResult_=RESULT_FAILED;
                cardStatus_=STATUS_CARD_ERROR;
            }
            _close(mFilehandle);
            mFilehandle=0;taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;
        }
        else { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
        mIsResettable=true;mActiveSubtask=SUBTASK_SAVE_SHOW_TASK_RESULT;break;
    }
    case SUBTASK_SAVE_SHOW_TASK_RESULT:
    {
        Realmc::MemoryCardMessage msg;
        if(taskResult_==RESULT_SUCCESS)msg.TRC_msg(8,5);
        else if(taskResult_==RESULT_FAILED)msg.TRC_msg(9,operationContentName,5);
        mUserChoice=CHOICE_NONE;_ProcessGuidelinesMessage(&msg);mActiveSubtask=SUBTASK_SAVE_WAIT_FOR_RESULT_DISMISSAL;break;
    }
    case SUBTASK_SAVE_WAIT_FOR_RESULT_DISMISSAL:
        if(mUserChoice==CHOICE_OPTION1)mActiveSubtask=SUBTASK_SAVE_DONE;
        break;
    case SUBTASK_SAVE_DONE:
        mActiveTask=TASK_NONE;mActiveSubtask=SUBTASK_NONE;operationContentName=0;_ClearMessage();
        mTaskManager->CompleteTask(taskResult_,cardStatus_,mEntryName);break;
    default:break;
    }
}
void MemcardInterfaceImpl::_ProcessLoad(const Realmc::Message* message)
{
    switch(mActiveSubtask)
    {
    case SUBTASK_LOAD_LOAD:
    {
        char path[260];C99Format::Print(path, sizeof(path), "%s/%s/%s",rootPath_,mDirName,mEntryName);
        mFilehandle=_sopen(path,MEMCARD_OPEN_BINARY_READ,_SH_DENYNO,MEMCARD_READ_WRITE_PERMISSIONS);
        if(mFilehandle!=-1)
        {
            mFileSize=static_cast<unsigned int>(_filelength(mFilehandle));
            if(mFileSize==MEMCARD_INVALID_FILE_SIZE) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
            if(mDataFormat==FORMAT_LAYER2)
            {
                if(taskResult_!=RESULT_FAILED && _read(mFilehandle,&mFileHeader,28)!=28)
                { cardStatus_=STATUS_CARD_ERROR;taskResult_=RESULT_FAILED; }
                else if(mFileHeader.mFileSize!=mFileSize || mFileHeader.mFileHeaderVersion!=MEMCARD_FORMAT_VERSION_TWO || _CalcSignature(&mFileHeader,24)!=mFileHeader.mFileHeaderSignature)
                { cardStatus_=STATUS_ENTRY_CORRUPTED;taskResult_=RESULT_FAILED; }
                if(!mUserHeader && !mUserBody)mTaskStatus=mIGame->LoadReady(mEntryName,mFileHeader.mUserHeaderSize,mFileHeader.mUserBodySize,mUserHeader,mUserBody);
                if(mTaskStatus==TASK_CANCEL) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
                if(taskResult_!=RESULT_FAILED)
                {
                    if(mFileHeader.mUserHeaderSize && mUserHeader)
                        if(_read(mFilehandle,mUserHeader,mFileHeader.mUserHeaderSize)!=static_cast<int>(mFileHeader.mUserHeaderSize)) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
                    if(taskResult_!=RESULT_FAILED && mFileHeader.mUserBodySize && mUserBody)
                    {
                        if(!mUserHeader && static_cast<unsigned int>(_lseek(mFilehandle,mFileHeader.mUserHeaderSize,SEEK_CUR))!=mFileHeader.mUserHeaderSize+28u)
                        { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
                        if(taskResult_!=RESULT_FAILED && _read(mFilehandle,mUserBody,mFileHeader.mUserBodySize)!=static_cast<int>(mFileHeader.mUserBodySize))
                        { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
                    }
                }
                _close(mFilehandle);mFilehandle=0;
            }
            else
            {
                if(!mUserBody)mTaskStatus=mIGame->LoadReady(mEntryName,0,mFileSize,mUserHeader,mUserBody);
                if(mTaskStatus==TASK_CANCEL) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
                if(taskResult_==RESULT_FAILED) { mActiveSubtask=SUBTASK_LOAD_SHOW_TASK_RESULT;break; }
                if(_read(mFilehandle,mUserBody,mFileSize)!=static_cast<int>(mFileSize)) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
            }
        }
        else { cardStatus_=STATUS_ENTRY_NOT_FOUND;taskResult_=RESULT_FAILED; }
        if(taskResult_!=RESULT_FAILED)
        {
            if(mDataFormat==FORMAT_LAYER2)
            {
                if(mFileHeader.mFileSize!=mFileSize || mFileHeader.mFileHeaderVersion!=MEMCARD_FORMAT_VERSION_TWO || _CalcSignature(&mFileHeader,24)!=mFileHeader.mFileHeaderSignature)
                { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
                else
                {
                    if(mUserHeader && _CalcSignature(mUserHeader,mFileHeader.mUserHeaderSize)!=mFileHeader.mUserHeaderSignature)
                    { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
                    if(mUserBody && _CalcSignature(mUserBody,mFileHeader.mUserBodySize)!=mFileHeader.mUserBodySignature)
                    { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
                    taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK;
                }
            }
            else if(mIGame->CheckLoadedData(mUserBody)==DATA_OK) { taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK; }
            else { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_CORRUPTED; }
        }
        mActiveSubtask=SUBTASK_LOAD_SHOW_TASK_RESULT;break;
    }
    case SUBTASK_LOAD_SHOW_TASK_RESULT:
    {
        Realmc::MemoryCardMessage msg;
        if(taskResult_==RESULT_SUCCESS)msg.TRC_msg(10,5);
        else if(taskResult_==RESULT_FAILED)msg.TRC_msg(11,operationContentName,5);
        mUserChoice=CHOICE_NONE;_ProcessGuidelinesMessage(&msg);mActiveSubtask=SUBTASK_LOAD_WAIT_FOR_RESULT_DISMISSAL;break;
    }
    case SUBTASK_LOAD_WAIT_FOR_RESULT_DISMISSAL:
        if(mUserChoice==CHOICE_OPTION1)mActiveSubtask=SUBTASK_LOAD_DONE;
        break;
    case SUBTASK_LOAD_DONE:
        mActiveTask=TASK_NONE;mActiveSubtask=SUBTASK_NONE;operationContentName=0;
        mTaskManager->CompleteTask(taskResult_,cardStatus_,mEntryName);break;
    default:break;
    }
}
void MemcardInterfaceImpl::_ProcessDelete(const Realmc::Message* message)
{
    switch(mActiveSubtask)
    {
    case SUBTASK_DELETE_CONFIRM:
    { Realmc::MemoryCardMessage msg;msg.TRC_msg(12,operationContentName,MEMCARD_CONFIRMATION_OPTIONS);_ProcessGuidelinesMessage(&msg);mActiveSubtask=SUBTASK_DELETE_WAIT_FOR_DELETE_CONFIRMATION;break; }
    case SUBTASK_DELETE_WAIT_FOR_DELETE_CONFIRMATION:
        if(mUserChoice==CHOICE_OPTION1) { cardStatus_=STATUS_OK;taskResult_=RESULT_CANCELLED;mActiveSubtask=SUBTASK_DELETE_DONE; }
        else if(mUserChoice==CHOICE_OPTION2)mActiveSubtask=SUBTASK_DELETE_DELETE;
        break;
    case SUBTASK_DELETE_DELETE:
    {
        bool deleted=false;
        while(mNumEntries>mCurEntry)
        {
            if(mNumEntries>=2 && mCurEntry>=1) { std::memset(mEntryName,0,sizeof mEntryName);CopyFixedText(mEntryName,mEntryList[mCurEntry],31); }
            ++mCurEntry;
            char pattern[260];C99Format::Print(pattern, sizeof(pattern), "%s/%s/%s",rootPath_,mEntryName,allEntriesPattern);
            mIsResettable=false;fileFind_.Clear();FindPathEntry(fileFind_,pattern);
            if(fileFind_.mStatus==STATUS_ENTRY_NOT_FOUND)cardStatus_=STATUS_ENTRY_NOT_FOUND;
            else
            {
                while(taskResult_!=RESULT_FAILED && fileFind_.mStatus==STATUS_OK)
                {
                    if(fileFind_.mEntryType==TYPE_FILE)
                    {
                        char file[260];C99Format::Print(file, sizeof(file), "%s/%s/%s",rootPath_,mEntryName,fileFind_.mEntryInfo.mName);
                        if(_unlink(file)!=0) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
                        else deleted=true;
                    }
                    FindPathEntry(fileFind_,pattern);
                }
                if(taskResult_!=RESULT_FAILED)
                {
                    char directory[260];C99Format::Print(directory, sizeof(directory), "%s/%s",rootPath_,mEntryName);
                    if(_rmdir(directory)!=0) { taskResult_=RESULT_FAILED;cardStatus_=STATUS_CARD_ERROR; }
                    else deleted=true;
                }
            }
            mIsResettable=true;
        }
        if((taskResult_!=RESULT_FAILED && deleted) || (cardStatus_==STATUS_ENTRY_NOT_FOUND && deleted))
        { taskResult_=RESULT_SUCCESS;cardStatus_=STATUS_OK; }
        else { taskResult_=RESULT_FAILED;cardStatus_=STATUS_ENTRY_NOT_FOUND; }
        mActiveSubtask=SUBTASK_DELETE_SHOW_TASK_RESULT;break;
    }
    case SUBTASK_DELETE_SHOW_TASK_RESULT:
    {
        Realmc::MemoryCardMessage msg;
        if(taskResult_==RESULT_SUCCESS)msg.TRC_msg(13,5);
        else if(taskResult_==RESULT_FAILED)msg.TRC_msg(14,operationContentName,5);
        mUserChoice=CHOICE_NONE;_ProcessGuidelinesMessage(&msg);mActiveSubtask=SUBTASK_DELETE_WAIT_FOR_RESULT_DISMISSAL;break;
    }
    case SUBTASK_DELETE_WAIT_FOR_RESULT_DISMISSAL:
        if(mUserChoice==CHOICE_OPTION1)mActiveSubtask=SUBTASK_DELETE_DONE;
        break;
    case SUBTASK_DELETE_DONE:
        mActiveTask=TASK_NONE;mActiveSubtask=SUBTASK_NONE;operationContentName=0;_ClearMessage();
        mTaskManager->CompleteTask(taskResult_,cardStatus_,mEntryName);break;
    default:break;
    }
}
void MemcardInterfaceImpl::_ProcessGuidelinesMessage(const Realmc::Message* message)
{
    unsigned int hidden=mHiddenMessages;
    if(mAutosaveEnabled)hidden|=MEMCARD_AUTOSAVE_HIDDEN_MASK;
    hidden|=mTaskManager->FilterGuidelinesMessage(message);
    if(mForceMessages)hidden&=~mForceMessages;
    const int id=message->info.trc.mMsgId;
    bool show=true;MessageChoices automatic=CHOICE_NONE;
    if(id>=7 && id<=14)
    {
        static const unsigned int bits[8]={8,10,11,14,15,16,18,19};
        show=((hidden>>bits[id-7])&1)==0;
        automatic=(id==7 || id==12) ? CHOICE_OPTION2 : CHOICE_OPTION1;
    }
    if(show)_ShowGuidelinesMessage(&message->info.trc);
    else if(automatic!=CHOICE_NONE)mUserChoice=automatic;
}

}
