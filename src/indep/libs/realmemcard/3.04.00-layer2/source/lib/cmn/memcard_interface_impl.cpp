#include "../../../include/common/realmemcard/impl/memcard_interface_impl.h"
#include "memcard_taskmanager.h"
#include "MemoryCardMessage.hpp"
#include <cstring>
#include <cstdio>
#include <ctime>
#include <cstdint>
#include <direct.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <new>

namespace RealmcIface {
Realmc::Interface* MemcardInterfaceImpl::GetLowlevelInterface() { return mIMemcard; }
bool MemcardInterfaceImpl::IsResettable() { return mIsResettable; }
bool MemcardInterfaceImpl::IsActiveTaskNone() { return mActiveTask==TASK_NONE; }
void MemcardInterfaceImpl::MessageDone(MessageChoices choice)
{
    mUserChoice=choice;int code=0;
    switch(choice) { case CHOICE_OPTION1:code=10;break;case CHOICE_OPTION2:code=11;break;case CHOICE_OPTION3:code=12;break;case CHOICE_OPTION4:code=13;break;default:break; }
    mIMemcard->SendMessage(static_cast<Realmc::UserMessage>(code),0);
}
MemcardTask MemcardInterfaceImpl::Update(unsigned int elapsedTime)
{
    if(mAutosaveEnabled)_CheckForCardRemoval();
    if(mActiveTask==TASK_NONE)return TASK_NONE;
    Realmc::Message* message=mIMemcard->GetMessage(static_cast<int>(elapsedTime));
    if(message)
    {
        switch(mActiveTask)
        {
        case TASK_CHECKCARD:_ProcessCheckCard(message);break;
        case TASK_BOOTUPCHECK:_ProcessBootupCheck(message);break;
        case TASK_SAVECHECK:case TASK_SAVE:_ProcessSave(message);break;
        case TASK_LOAD:_ProcessLoad(message);break;
        case TASK_DELETE:_ProcessDelete(message);break;
        case TASK_FINDENTRIES:_ProcessFindEntries(message);break;
        case TASK_SETAUTOSAVE:_ProcessSetAutosave(message);break;
        default:break;
        }
    }
    return mMonitorState==MONITOR_ON && mActiveTask==TASK_CHECKCARD ? TASK_MONITOR : mActiveTask;
}
void MemcardInterfaceImpl::SetMessage(MessageState state,unsigned int message)
{
    if(state==MESSAGE_HIDE) { mHiddenMessages|=message;mForceMessages&=~message; }
    else if(state==MESSAGE_FORCE) { mForceMessages|=message;mHiddenMessages&=~message; }
    else { mHiddenMessages&=~message;mForceMessages&=~message; }
}
void MemcardInterfaceImpl::_ClearMessage()
{ if(mMessageShowing) { mIGame->ClearMessage();mMessageShowing=false; } }
TaskResult MemcardInterfaceImpl::_TranslateTaskResult(Realmc::TaskResult result)
{ switch(result) { case Realmc::RESULT_SUCCESS:return RESULT_SUCCESS;case Realmc::RESULT_FAILED:return RESULT_FAILED;case Realmc::RESULT_CANCELLED:return RESULT_CANCELLED;case Realmc::RESULT_RETRY:return RESULT_RETRY;default:return RESULT_UNKNOWN; } }
CardStatus MemcardInterfaceImpl::_TranslateCardStatus(Realmc::CardStatus status)
{
    static const CardStatus values[24]={STATUS_OK,STATUS_NO_CARD,STATUS_CARD_CHANGED,STATUS_CARD_UNFORMATTED,STATUS_CARD_DAMAGED,STATUS_WRONG_DEVICE,STATUS_INSUFFICIENT_SPACE,STATUS_WRONG_DEVICE,STATUS_INSUFFICIENT_SPACE,STATUS_ENTRY_NOT_FOUND,STATUS_ENTRY_NOT_FOUND,STATUS_CARD_ERROR,STATUS_CARD_ERROR,STATUS_ENTRY_CORRUPTED,STATUS_ENTRY_NOT_FOUND,STATUS_CARD_ERROR,STATUS_CARD_ERROR,STATUS_CANNOTMOUNT,STATUS_ENTRY_DELETED,STATUS_ENTRY_CORRUPTED,STATUS_CARD_REMOVED,STATUS_CARD_ERROR,STATUS_EXIT_TO_CARD_MANAGER,STATUS_CARD_ERROR};
    return static_cast<unsigned int>(status)<24 ? values[status] : STATUS_UNKNOWN;
}
void MemcardInterfaceImpl::ClearTask() { mIMemcard->ClearTask();mActiveTask=TASK_NONE;mActiveSubtask=SUBTASK_NONE; }
void MemcardInterfaceImpl::_ShowGuidelinesMessage(const Realmc::Message::DetailInfo::Trc* message)
{
    mUserChoice=CHOICE_NONE;const wchar_t* options[4];
    for(unsigned int i=0;i<message->mNumOptions;++i)options[i]=message->mOptions[i].mMsg;
    _ClearMessage();mIGame->ShowMessage(message->mMsg,message->mNumOptions,options);mMessageShowing=true;
}
void MemcardInterfaceImpl::TaskManagerBootupCheck(const BootupCheckParams* params,unsigned int nEntries,const char** entryNames,wchar_t* content) { mTaskManager->BootupCheck(params,nEntries,entryNames,content); }
void MemcardInterfaceImpl::TaskManagerBootupCheck(const BootupCheckParams* params,unsigned int nEntries,const AutoloadEntry* autoloadEntries) { mTaskManager->BootupCheck(params,nEntries,autoloadEntries); }
void MemcardInterfaceImpl::TaskManagerFindEntries(const char* entryNamePattern,const TitleInfo* titleInfo) { mTaskManager->FindEntries(entryNamePattern,titleInfo); }
void MemcardInterfaceImpl::TaskManagerLoad(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo) { mTaskManager->Load(entryName,header,body,contentName,titleInfo); }
void MemcardInterfaceImpl::TaskManagerSaveCheck(const char* entryName,const SaveInfo* saveInfo,const TitleInfo* titleInfo) { mTaskManager->SaveCheck(entryName,saveInfo,titleInfo); }
void MemcardInterfaceImpl::TaskManagerSave(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* titleInfo) { mTaskManager->Save(entryName,header,body,saveInfo,titleInfo); }
void MemcardInterfaceImpl::TaskManagerDelete(const char* entryName,const wchar_t* contentName) { mEntryList=&entryName;mTaskManager->Delete(1,&entryName,contentName); }
void MemcardInterfaceImpl::TaskManagerDeleteMultiple(unsigned int nEntryNames,const char** entryNames,const wchar_t* contentName) { mTaskManager->Delete(nEntryNames,entryNames,contentName); }
void MemcardInterfaceImpl::TaskManagerCheckCard(CardId cardId) { mTaskManager->CheckCard(cardId); }
void MemcardInterfaceImpl::TaskManagerSetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId) { mTaskManager->SetAutosave(state,nSaveReqs,saveReqs,entryName,cardId); }
void MemcardInterfaceImpl::TaskManagerSetMonitor(MonitorState state) { mMonitorState=state;mTaskManager->SetMonitor(state); }
}
