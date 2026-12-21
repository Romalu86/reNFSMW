#pragma once
#include "../../fenginterfaces/FEngInterface.hpp"
// Original MemcardEnter declaration; the implementation remains a named boundary.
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
    void SetExtraOption(int); void SetPrompt(int); void SetMethod(int); void SetCommand(int);
    void ClearPrompt(); void ClearMethod(); void ClearCommand();
    bool IsSaving(); void SendTermMessage(unsigned int); void Complete(unsigned int);
};
extern MemoryCardSetup gMemcardSetup;

enum MemCardFileFlag { MCFF_OK=0, MCFF_DeleteOnly=1, MCFF_Corrupted=2 };

void MemcardExit(unsigned int);

// R18 PC 0051AB90.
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

// R18 PC 0051ABC0.
inline void MemoryCardSetup::SendTermMessage(unsigned int message)
{
    if(mOp&0x100) cFEng::Get()->SendPackageNotification(message,mToScreen,0);
    if(mOp&0x400) cFEng::Get()->SendGameNotification(message==0x461A18EE ? mSuccessMsg : mFailedMsg,mToScreen,0xFF);
}

// R18 complete native inline operations.
inline void MemoryCardSetup::Complete(unsigned int message)
{
    if(mTermFunc) mTermFunc(mTermFuncParam);
    Clear();
    mLastMessage=message;
}

// R18 complete native inline operations.
inline unsigned int MemoryCardSetup::GetCommand()
{
    return mOp&0xF0;
}

// R18 complete native inline operations.
inline unsigned int MemoryCardSetup::GetPrompt()
{
    return mOp&0x0F000000;
}

// R18 complete native inline operations.
inline void MemoryCardSetup::SetPrompt(int prompt)
{
    mOp|=static_cast<unsigned int>(prompt)&0x0F000000;
}

// R18 complete native inline operations.
inline void MemoryCardSetup::ClearPrompt()
{
    mPreviousPrompt=GetPrompt();
    mOp&=0xF0FFFFFF;
}

unsigned int MemcardGetCurrentUIOperation();
