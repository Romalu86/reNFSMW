#include "../../../../../../src/Identifiers/EngineFlags.hpp"
#include "memcard_taskmanager.h"
#include <cstring>
namespace RealmcIface {
extern const char* allEntriesPattern;
TaskManager::TaskManager(MemcardInterfaceImpl* impl,IGameInterface* iGame)
    : mMemcardImpl(impl),mIGame(iGame),mCurTask(0),mMainTask(TASK_NONE),mMonitorState(MONITOR_OFF),
      mCheckingMsgShown(false),mWarningMsgShown(false),mLastMessageId(0),mSetMonitorDoneCalled(false),
      mRecentCardInfo(),mCancelledCardChangedCalled(false)
{

    mRecentCardInfo.Clear();_InitTaskList();
}
TaskManager::~TaskManager()
{
    mMemcardImpl=0;mIGame=0;mCurTask=0;mMainTask=TASK_NONE;mMonitorState=MONITOR_OFF;
    mCheckingMsgShown=false;mWarningMsgShown=false;_ClearTaskList();
}
void TaskManager::_InitTaskList() { for(unsigned int i=0;i<3;++i)mTaskList[i].mTask=TASK_NONE; }
void TaskManager::_ClearTaskList()
{
    for(unsigned int i=0;i<3;++i)
    {
        if(mTaskList[i].mTask==TASK_LOAD && mTaskList[i].mDetails.mLoad.mLoadInfos)
        { Realmc::FreeMem(mTaskList[i].mDetails.mLoad.mLoadInfos);mTaskList[i].mDetails.mLoad.mLoadInfos=0; }
        mTaskList[i].mTask=TASK_NONE;
    }
    mCurTask=0;
}
void TaskManager::_ClearMainTask() { if(mMainTask!=TASK_MONITOR && mMainTask!=TASK_BOOTUPCHECK)mMainTask=TASK_NONE; }
void TaskManager::_ClearOldMsgs() { mCheckingMsgShown=false;mWarningMsgShown=false;mLastMessageId=0; }
bool TaskManager::_HasStatusChanged(CardStatus status)
{
    CardStatus& old=mTaskList[0].mDetails.mMonitorStatus;
    if(old==STATUS_CARD_CHANGED)
    { if(status==STATUS_OK) { old=STATUS_OK;return false; }return true; }
    if(old==STATUS_CARD_REMOVED)
    { if(status==STATUS_NO_CARD) { old=STATUS_NO_CARD;return false; }return true; }
    return old!=status;
}
void TaskManager::BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const char** entryNames,wchar_t* content)
{
    mMainTask=TASK_BOOTUPCHECK;_ClearTaskList();mTaskList[0].InitBootupCheck(params);
    if(nEntries) { mTaskList[1].InitFindEntries(allEntriesPattern,0);mTaskList[2].InitLoad(nEntries,entryNames,content,0); }
    _StartTask();
}
void TaskManager::BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const AutoloadEntry* autoloadEntries)
{
    mMainTask=TASK_BOOTUPCHECK;_ClearTaskList();mTaskList[0].InitBootupCheck(params);
    if(nEntries) { mTaskList[1].InitFindEntries(allEntriesPattern,0);mTaskList[2].InitLoad(nEntries,autoloadEntries,0); }
    _StartTask();
}
void TaskManager::Load(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo)
{
    if(mMainTask==TASK_NONE)
    {
        _ClearTaskList();mMainTask=TASK_LOAD;mTaskList[0].InitLoad(1,&entryName,contentName,titleInfo);
        LoadInfo* info=mTaskList[0].mDetails.mLoad.mLoadInfos;
        info->mHeader=header;info->mBody=body;info->mTryLoad=true;_StartTask();
    }
    else
    {
        mTaskList[1].InitLoad(1,&entryName,contentName,titleInfo);
        LoadInfo* info=mTaskList[1].mDetails.mLoad.mLoadInfos;
        info->mHeader=header;info->mBody=body;info->mTryLoad=true;
        if(mMemcardImpl->IsActiveTaskNone())--mCurTask;
    }
}
void TaskManager::FindEntries(const char* entryNamePattern,const TitleInfo* titleInfo)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_FINDENTRIES;mTaskList[0].InitFindEntries(entryNamePattern,titleInfo);_StartTask(); }
    else { mTaskList[1].InitFindEntries(entryNamePattern,titleInfo);if(mMemcardImpl->IsActiveTaskNone())--mCurTask; }
}
void TaskManager::SaveCheck(const char* entryName,const SaveInfo* saveInfo,const TitleInfo* titleInfo)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_SAVECHECK;mTaskList[0].InitSaveCheck(entryName,saveInfo,titleInfo);_StartTask(); }
    else { mTaskList[1].InitSaveCheck(entryName,saveInfo,titleInfo);if(mMemcardImpl->IsActiveTaskNone())--mCurTask; }
}
void TaskManager::Save(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* titleInfo)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_SAVE;mTaskList[0].InitSave(entryName,header,body,saveInfo,titleInfo);_StartTask(); }
    else { mTaskList[1].InitSave(entryName,header,body,saveInfo,titleInfo);if(mMemcardImpl->IsActiveTaskNone())--mCurTask; }
}
void TaskManager::Delete(unsigned int nEntries,const char** entryNames,const wchar_t* contentName)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_DELETE;mTaskList[0].InitDelete(nEntries,entryNames,contentName);_StartTask(); }
    else { mTaskList[1].InitDelete(nEntries,entryNames,contentName);if(mMemcardImpl->IsActiveTaskNone())--mCurTask; }
}
void TaskManager::SetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_SETAUTOSAVE;mTaskList[0].InitSetAutosave(state,nSaveReqs,saveReqs,entryName,cardId);_StartTask(); }
    else { mTaskList[1].InitSetAutosave(state,nSaveReqs,saveReqs,entryName,cardId);if(mMemcardImpl->IsActiveTaskNone())--mCurTask; }
}
void TaskManager::CheckCard(CardId cardId)
{
    if(mMainTask==TASK_NONE)
    { _ClearTaskList();mMainTask=TASK_CHECKCARD;mTaskList[0].InitCheckCard(cardId);_StartTask(); }
    else { mTaskList[1].Clear();mIGame->CardChecked(&mRecentCardInfo); }
}
void TaskManager::SetMonitor(MonitorState state)
{
    mMonitorState=state;
    if(mMainTask==TASK_NONE)
    {
        if(state==MONITOR_OFF)mIGame->SetMonitorDone(mRecentCardInfo.mStatus,MONITOR_OFF);
        else
        {
            _ClearOldMsgs();_ClearTaskList();mMainTask=TASK_MONITOR;mSetMonitorDoneCalled=false;
            mTaskList[0].InitMonitor();_StartTask();
        }
    }
    else if(mMainTask==TASK_MONITOR)
    {
        if(state==MONITOR_OFF) { mMemcardImpl->ClearTask();mMainTask=TASK_NONE;_ClearOldMsgs(); }
        mIGame->SetMonitorDone(mRecentCardInfo.mStatus,mMonitorState);
    }
}
void TaskManager::FoundEntry(EntryInfo* entryInfo)
{
    if(mMainTask==TASK_BOOTUPCHECK)
    {
        for(unsigned int i=0;i<mTaskList[2].mDetails.mLoad.mNumEntries;++i)
        {
            LoadInfo& load=mTaskList[2].mDetails.mLoad.mLoadInfos[i];
            if(_strnicmp(entryInfo->mName,load.mEntryName,31)==0)load.mTryLoad=true;
        }
    }
    else mIGame->FoundEntry(entryInfo);
}
void TaskManager::ClearEntries() { if(mMainTask==TASK_FINDENTRIES)mIGame->ClearEntries(); }
unsigned int TaskManager::FilterGuidelinesMessage(const Realmc::Message* message)
{
    unsigned int mask=0;
    if(mMainTask==TASK_BOOTUPCHECK)mask=message->mCardStatus==Realmc::STATUS_FILE_NOT_FOUND ? MEMCARD_BOOT_MISSING_FILE_MASK : MEMCARD_BOOT_GUIDELINES_MASK;
    mLastMessageId=message->info.trc.mMsgId;
    return mask;
}
void TaskManager::_StartTask()
{
    McTask& task=mTaskList[mCurTask];
    switch(task.mTask)
    {
    case TASK_SAVE:
        _ClearOldMsgs();
        if(!task.mDetails.mSave.mTitleInfo || task.mDetails.mSave.mTitleInfo->mDataFormat==FORMAT_LAYER2)
            mMemcardImpl->Save(task.mDetails.mSave.mEntryName,task.mDetails.mSave.mHeader,task.mDetails.mSave.mBody,task.mDetails.mSave.mSaveInfo);
        break;
    case TASK_SAVECHECK:
    {
        _ClearOldMsgs();SaveReq req;req.mNumSaves=1;req.mSaveInfo=const_cast<SaveInfo*>(task.mDetails.mSaveCheck.mSaveInfo);SaveReq* array=&req;
        if(!task.mDetails.mSaveCheck.mTitleInfo || task.mDetails.mSaveCheck.mTitleInfo->mDataFormat==FORMAT_LAYER2)
            mMemcardImpl->SaveCheck(task.mDetails.mSaveCheck.mEntryName,1,&array);
        break;
    }
    case TASK_BOOTUPCHECK:
        _ClearOldMsgs();mMemcardImpl->BootupCheck(task.mDetails.mBootupCheck.mBootupParams);break;
    case TASK_CHECKCARD:
        if(mMainTask==TASK_CHECKCARD) { _ClearOldMsgs();mMemcardImpl->CheckCard(task.mDetails.mCheckCardId); }
        else mMemcardImpl->CheckCard(CARD_UNKNOWN);
        break;
    case TASK_LOAD:
    {
        _ClearOldMsgs();LoadInfo& info=task.mDetails.mLoad.mLoadInfos[task.mDetails.mLoad.mCurEntry++];
        if(info.mTryLoad)
        {
            if(info.mTitleInfo.mDataFormat!=FORMAT_RAW && info.mTitleInfo.mTitleType==TITLE_DEFAULT)
                mMemcardImpl->Load(info.mEntryName,info.mHeader,info.mBody,info.mContentName);
            else mMemcardImpl->LoadAlternate(info.mEntryName,info.mHeader,info.mBody,info.mContentName,&info.mTitleInfo);
        }
        else CompleteTask(RESULT_FAILED,STATUS_ENTRY_NOT_FOUND,0);
        break;
    }
    case TASK_FINDENTRIES:
        if(mMainTask!=TASK_BOOTUPCHECK)_ClearOldMsgs();
        if(task.mDetails.mFindEntries.mTitleInfo.mDataFormat==FORMAT_RAW || task.mDetails.mFindEntries.mTitleInfo.mTitleType!=TITLE_DEFAULT)
            mMemcardImpl->FindEntriesAlternate(task.mDetails.mFindEntries.mEntryNamePattern,&task.mDetails.mFindEntries.mTitleInfo);
        else mMemcardImpl->FindEntries(task.mDetails.mFindEntries.mEntryNamePattern);
        break;
    case TASK_SETAUTOSAVE:
        _ClearOldMsgs();mMemcardImpl->SetAutosave(task.mDetails.mSetAutosave.mState,task.mDetails.mSetAutosave.mNumSaveReqs,task.mDetails.mSetAutosave.mSaveReqs,task.mDetails.mSetAutosave.mEntryName,task.mDetails.mSetAutosave.mCardId);break;
    case TASK_DELETE:
        _ClearOldMsgs();
        if(task.mDetails.mDelete.mNumEntries==1)mMemcardImpl->Delete(task.mDetails.mDelete.mEntryName,task.mDetails.mDelete.mContentName);
        else mMemcardImpl->DeleteMultiple(task.mDetails.mDelete.mNumEntries,task.mDetails.mDelete.mEntryNames,task.mDetails.mDelete.mContentName);
        break;
    default:break;
    }
}
void TaskManager::CompleteTask(TaskResult result,CardStatus status,void* data)
{
    McTask& task=mTaskList[mCurTask];
    switch(task.mTask)
    {
    case TASK_SAVE:
        if(result==RESULT_SUCCESS) { ++mCurTask;_ClearMainTask();mIGame->SaveDone(static_cast<const char*>(data)); }
        else if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
        else { ++mCurTask;_ClearMainTask();mIGame->Failed(result,status); }
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    case TASK_SAVECHECK:
        if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
        else { ++mCurTask;_ClearMainTask();mIGame->SaveCheckDone(result,status); }
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    case TASK_BOOTUPCHECK:
        task.mDetails.mBootupCheck.mCardStatus=status;
        task.mDetails.mBootupCheck.mBootupResults=*static_cast<BootupCheckResults*>(data);
        mMemcardImpl->SetActiveCard(task.mDetails.mBootupCheck.mBootupResults.mFirstGoodCard);
        if(status!=STATUS_OK && status!=STATUS_INSUFFICIENT_SPACE && mTaskList[1].mTask!=TASK_NONE && mTaskList[2].mDetails.mLoad.mNumEntries)
        { Realmc::FreeMem(mTaskList[2].mDetails.mLoad.mLoadInfos);mTaskList[2].mDetails.mLoad.mLoadInfos=0;_ClearTaskList(); }
        ++mCurTask;break;
    case TASK_CHECKCARD:
        mRecentCardInfo=*static_cast<CardInfo*>(data);
        if(mMainTask==TASK_CHECKCARD)
        {
            if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
            else { ++mCurTask;_ClearMainTask();mIGame->CardChecked(&mRecentCardInfo); }
            break;
        }
        if(mSetMonitorDoneCalled)
        {
            if(_HasStatusChanged(status))
            { task.mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status);mCancelledCardChangedCalled=false; }
            else if(result==RESULT_CANCELLED && !mCancelledCardChangedCalled)
            { mIGame->CardChanged(RESULT_CANCELLED,status);mCancelledCardChangedCalled=true; }
            if(status!=STATUS_NO_CARD) { mLastMessageId=0;mWarningMsgShown=false; }
        }
        else if(result!=RESULT_RETRY)
        {
            const CardStatus checked=status==STATUS_CARD_CHANGED ? STATUS_OK : status;
            task.mDetails.mMonitorStatus=checked;
            if(result==RESULT_CANCELLED)mMonitorState=MONITOR_ON_USER_CANCELLED;
            _ClearMainTask();mIGame->SetMonitorDone(checked,mMonitorState);mSetMonitorDoneCalled=true;
        }
        if(result==RESULT_CANCELLED)mCancelledCardChangedCalled=true;
        if(result==RESULT_RETRY)_ClearOldMsgs();
        else if(mTaskList[mCurTask+1].mTask!=TASK_NONE)++mCurTask;
        break;
    case TASK_LOAD:
    {
        McTask::Details& details=task.mDetails;
        if(result==RESULT_SUCCESS)
        {
            if((details.mLoad.mLastEntryFound<=details.mLoad.mCurEntry && details.mLoad.mNumEntries<=details.mLoad.mLastEntryFound) || details.mLoad.mNumEntries<=details.mLoad.mCurEntry)
            { Realmc::FreeMem(details.mLoad.mLoadInfos);details.mLoad.mLoadInfos=0;++mCurTask; }
            _ClearMainTask();mIGame->LoadDone(static_cast<const char*>(data));
        }
        else if(result==RESULT_RETRY)
        {
            if(mMainTask==TASK_BOOTUPCHECK) { details.mLoad.mLastEntryFound=0;--mCurTask; }
            details.mLoad.mCurEntry=0;mIGame->Retry(status);_ClearOldMsgs();
        }
        else
        {
            if(mMainTask==TASK_BOOTUPCHECK)
            {
                if(status==STATUS_NO_CARD || status==STATUS_CARD_REMOVED || status==STATUS_CARD_UNFORMATTED || status==STATUS_WRONG_DEVICE)
                { Realmc::FreeMem(details.mLoad.mLoadInfos);details.mLoad.mLoadInfos=0;++mCurTask; }
                else
                {
                    _ClearOldMsgs();
                    if(status==STATUS_CARD_CHANGED)
                    {
                        --mCurTask;details.mLoad.mLastEntryFound=0;details.mLoad.mCurEntry=0;
                        for(unsigned int i=0;i<details.mLoad.mNumEntries;++i)details.mLoad.mLoadInfos[i].mTryLoad=false;
                    }
                    else if((details.mLoad.mLastEntryFound<=details.mLoad.mCurEntry && details.mLoad.mNumEntries<=details.mLoad.mLastEntryFound) || details.mLoad.mNumEntries<=details.mLoad.mCurEntry)
                    { Realmc::FreeMem(details.mLoad.mLoadInfos);details.mLoad.mLoadInfos=0;++mCurTask; }
                }
                mTaskList[0].mDetails.mBootupCheck.mCardStatus=status;
            }
            else { Realmc::FreeMem(details.mLoad.mLoadInfos);details.mLoad.mLoadInfos=0;++mCurTask; }
            _ClearMainTask();mIGame->Failed(result,status);
        }
        if(status==STATUS_ENTRY_NOT_FOUND || status==STATUS_ENTRY_CORRUPTED || status==STATUS_ENTRY_DELETED)status=STATUS_OK;
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    }
    case TASK_FINDENTRIES:
        if(result==RESULT_SUCCESS)
        {
            ++mCurTask;
            if(mMainTask==TASK_BOOTUPCHECK)
            {
                McTask::Details& details=mTaskList[2].mDetails;
                for(unsigned int i=0;i<details.mLoad.mNumEntries;++i)if(details.mLoad.mLoadInfos[i].mTryLoad)details.mLoad.mLastEntryFound=i+1;
            }
            else { _ClearMainTask();mIGame->FindEntriesDone(status); }
        }
        else if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
        else
        {
            if(mMainTask==TASK_FINDENTRIES || (mMainTask==TASK_MONITOR && task.mTask==TASK_FINDENTRIES))
            { _ClearMainTask();mIGame->Failed(result,status); }
            else if(mMainTask==TASK_BOOTUPCHECK)mTaskList[0].mDetails.mBootupCheck.mCardStatus=status;
            ++mCurTask;
        }
        if(status==STATUS_ENTRY_NOT_FOUND)status=STATUS_OK;
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    case TASK_SETAUTOSAVE:
        if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
        else { ++mCurTask;_ClearMainTask();mIGame->SetAutosaveDone(result,status,*static_cast<AutosaveState*>(data)); }
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    case TASK_DELETE:
        if(result==RESULT_SUCCESS) { ++mCurTask;_ClearMainTask();mIGame->DeleteDone(static_cast<const char*>(data)); }
        else if(result==RESULT_RETRY) { mIGame->Retry(status);_ClearOldMsgs(); }
        else
        {
            if(result==RESULT_CANCELLED)mCheckingMsgShown=true;
            ++mCurTask;_ClearMainTask();mIGame->Failed(result,status);
        }
        if(status==STATUS_ENTRY_NOT_FOUND)status=STATUS_OK;
        if(mMainTask==TASK_MONITOR && _HasStatusChanged(status))
        { mTaskList[0].mDetails.mMonitorStatus=status;mIGame->CardChanged(result,status); }
        break;
    default:break;
    }
    if(mCurTask<3 && mTaskList[mCurTask].mTask!=TASK_NONE)
    { if(mMemcardImpl->IsActiveTaskNone())_StartTask(); }
    else if(mMainTask==TASK_MONITOR)
    {
        while(mCurTask>0) { mTaskList[mCurTask].mTask=TASK_NONE;--mCurTask; }
        _StartTask();
    }
    else if(mMainTask==TASK_BOOTUPCHECK)
    {
        mMainTask=TASK_NONE;
        mIGame->BootupCheckDone(mTaskList[0].mDetails.mBootupCheck.mCardStatus,mTaskList[0].mDetails.mBootupCheck.mBootupResults);
    }
    else mMainTask=TASK_NONE;
}
}
