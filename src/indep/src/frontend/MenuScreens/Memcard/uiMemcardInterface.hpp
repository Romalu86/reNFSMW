#pragma once
#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/FrontEnd.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"

void MemcardEnter(const char* from,const char* to,unsigned int op,
                  void (*pTermFunc)(void*),void* pTermFuncParam,
                  unsigned int msgSuccess,unsigned int msgFailed);

class MemoryCardSetup
{
public:
    unsigned int mOp;
    const char *mFromScreen,*mToScreen,*mMemScreen;
    void (*mTermFunc)(void*);
    void* mTermFuncParam;
    unsigned int mLastMessage,mPreviousCommand,mPreviousPrompt,mSuccessMsg,mFailedMsg,mLastController;
    bool mInBootFlow;
    void Clear();
    unsigned int GetCommand(); unsigned int GetMethod(); unsigned int GetExtraOptions(); unsigned int GetPrompt();
    void SetExtraOption(int extraOption); void SetPrompt(int prompt); void SetMethod(int method); void SetCommand(int command);
    void ClearPrompt(); void ClearMethod(); void ClearCommand();
    bool IsSaving(); void SendTermMessage(unsigned int msg); void Complete(unsigned int message);
};
extern MemoryCardSetup gMemcardSetup;

enum MemCardFileFlag { MCFF_OK=0, MCFF_DeleteOnly=1, MCFF_Corrupted=2 };

void MemcardExit(unsigned int msg);

inline void MemoryCardSetup::Clear()
{
    mOp=0;
    mMemScreen=0;
    mToScreen=0;
    mFromScreen=0;
    mTermFunc=0;
    mTermFuncParam=0;
    mLastMessage=0;
    mSuccessMsg=0;
    mFailedMsg=0;
    mInBootFlow=false;
    mPreviousCommand=0;
    mPreviousPrompt=0;
}

inline void MemoryCardSetup::SendTermMessage(unsigned int message)
{
    if(mOp&MCE_SendTermMessage) cFEng::Get()->SendPackageNotification(message,mToScreen,0);
    if(mOp&MCE_SendCustomizedMessage) cFEng::Get()->SendGameNotification(message==FE_MSG_MEMORY_CARD_UPDATE ? mSuccessMsg : mFailedMsg,mToScreen,FE_MSG_ALL_PLAYERS);
}

inline void MemoryCardSetup::Complete(unsigned int message)
{
    if(mTermFunc) mTermFunc(mTermFuncParam);
    Clear();
    mLastMessage=message;
}

inline unsigned int MemoryCardSetup::GetCommand()
{
    return mOp&FE_CARD_COMMAND_MASK;
}

inline unsigned int MemoryCardSetup::GetPrompt()
{
    return mOp&FE_CARD_PROMPT_MASK;
}

inline void MemoryCardSetup::SetPrompt(int prompt)
{
    mOp|=static_cast<unsigned int>(prompt)&FE_CARD_PROMPT_MASK;
}

inline void MemoryCardSetup::ClearPrompt()
{
    mPreviousPrompt=GetPrompt();
    mOp&=FE_CARD_CLEAR_PROMPT_MASK;
}

unsigned int MemcardGetCurrentUIOperation();
