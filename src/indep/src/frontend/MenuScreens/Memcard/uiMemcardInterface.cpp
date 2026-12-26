#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/FrontEnd.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../menuscreens/Memcard/uiMemcardInterface.hpp"
MemoryCardSetup gMemcardSetup;
#include "../../MemoryCard/MemoryCard.hpp"
#include "../../../misc/GameFlow.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"

void MemcardEnter(const char* from,const char* to,unsigned int op,void (*pTermFunc)(void*),void* pTermFuncParam,unsigned int msgSuccess,unsigned int msgFailed)
{
    gMemcardSetup.mFromScreen=from;gMemcardSetup.mToScreen=to;gMemcardSetup.mTermFunc=pTermFunc;gMemcardSetup.mTermFuncParam=pTermFuncParam;
    MemoryCard* card=MemoryCard::GetInstance();
    gMemcardSetup.mOp=op;gMemcardSetup.mMemScreen=0;gMemcardSetup.mSuccessMsg=msgSuccess;gMemcardSetup.mFailedMsg=msgFailed;
    card->ShowMessages(true);
    MemoryCard::GetInstance()->SetPlayerNum((op>>17)&1);
    const char* screen=TheGameFlowManager.IsInFrontend()?"MC_Main.fng":"InGame_MC_Main.fng";
    unsigned int method=gMemcardSetup.mOp&FE_CARD_METHOD_MASK_INT;gMemcardSetup.mMemScreen=screen;
    switch(method) {
    case 1:case 3:cFEng::Get()->QueuePackagePush(screen,0,0,false);break;
    case 2:cFEng::Get()->QueuePackageSwitch(screen,0,0,false);break;
    default:break;
    }
    MemoryCard::GetInstance()->SetMemcardScreenShowing(true);
}

void MemcardExit(unsigned int msg)
{
    MemoryCard* card=MemoryCard::GetInstance();cFEng* interface=cFEng::Get();gMemcardSetup.mLastMessage=msg;
    bool initialized=card->IsMemcardScreenInitialized();const char* screen=gMemcardSetup.mMemScreen;
    if(!initialized) interface->SendGameNotification(FEHashUpper("EXIT_COMPLETE"),screen,FE_MSG_ALL_PLAYERS);
    else interface->SendPackageNotification(FEHashUpper("LEAVE_SCREEN"),screen,0);
    MemoryCard::GetInstance()->SetMemcardScreenInitialized(false);
}

unsigned int MemcardGetCurrentUIOperation() { return gMemcardSetup.GetCommand(); }
