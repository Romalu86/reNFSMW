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
MemcardTask MemcardInterfaceImpl::Update(unsigned int ticks)
{
    if(mAutosaveEnabled)_CheckForCardRemoval();
    if(mActiveTask==TASK_NONE)return TASK_NONE;
    Realmc::Message* message=mIMemcard->GetMessage(static_cast<int>(ticks));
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
void MemcardInterfaceImpl::SetMessage(MessageState state,unsigned int mask)
{
    if(state==MESSAGE_HIDE) { mHiddenMessages|=mask;mForceMessages&=~mask; }
    else if(state==MESSAGE_FORCE) { mForceMessages|=mask;mHiddenMessages&=~mask; }
    else { mHiddenMessages&=~mask;mForceMessages&=~mask; }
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
void MemcardInterfaceImpl::_ShowGuidelinesMessage(const Realmc::Message::DetailInfo::Trc* info)
{
    mUserChoice=CHOICE_NONE;const wchar_t* options[4];
    for(unsigned int i=0;i<info->mNumOptions;++i)options[i]=info->mOptions[i].mMsg;
    _ClearMessage();mIGame->ShowMessage(info->mMsg,info->mNumOptions,options);mMessageShowing=true;
}
void MemcardInterfaceImpl::TaskManagerBootupCheck(const BootupCheckParams* p,unsigned int n,const char** a,wchar_t* c) { mTaskManager->BootupCheck(p,n,a,c); }
void MemcardInterfaceImpl::TaskManagerBootupCheck(const BootupCheckParams* p,unsigned int n,const AutoloadEntry* a) { mTaskManager->BootupCheck(p,n,a); }
void MemcardInterfaceImpl::TaskManagerFindEntries(const char* n,const TitleInfo* t) { mTaskManager->FindEntries(n,t); }
void MemcardInterfaceImpl::TaskManagerLoad(const char* n,char* h,char* b,const wchar_t* c,const TitleInfo* t) { mTaskManager->Load(n,h,b,c,t); }
void MemcardInterfaceImpl::TaskManagerSaveCheck(const char* n,const SaveInfo* s,const TitleInfo* t) { mTaskManager->SaveCheck(n,s,t); }
void MemcardInterfaceImpl::TaskManagerSave(const char* n,const char* h,const char* b,const SaveInfo* s,const TitleInfo* t) { mTaskManager->Save(n,h,b,s,t); }
void MemcardInterfaceImpl::TaskManagerDelete(const char* n,const wchar_t* c) { mEntryList=&n;mTaskManager->Delete(1,&n,c); }
void MemcardInterfaceImpl::TaskManagerDeleteMultiple(unsigned int n,const char** a,const wchar_t* c) { mTaskManager->Delete(n,a,c); }
void MemcardInterfaceImpl::TaskManagerCheckCard(CardId c) { mTaskManager->CheckCard(c); }
void MemcardInterfaceImpl::TaskManagerSetAutosave(AutosaveState s,unsigned int n,SaveReq** r,const char* e,CardId c) { mTaskManager->SetAutosave(s,n,r,e,c); }
void MemcardInterfaceImpl::TaskManagerSetMonitor(MonitorState s) { mMonitorState=s;mTaskManager->SetMonitor(s); }
}
