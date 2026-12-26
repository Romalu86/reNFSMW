#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuObjects.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <OnlineFEObjects.hpp>
#include "../../../../online/BuddyCore.hpp"
#include "../../../../feng/FEString.h"
#include "../../../../../bware/inc/bware.hpp"
struct BuddyApiUserT { char name[17],domain[5],product[17]; };
extern "C" BuddyApiUserT* HLBApiUserFound(HLBApiRefT* api,int index);
extern const char* gNewBuddyName;
class UIOnlineSearchResult : public MenuScreen
{
public:
    UIOnlineSearchResult(ScreenConstructorData* sd);
    ~UIOnlineSearchResult() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    class ResultScrollerData : public ScrollerDatum {
    public:
        ResultScrollerData();
        ~ResultScrollerData() ;
        char m_name[32];
        int m_count;
    };
    void Setup();
    void PopulateList();
    const char* GetBuddysFound(int index);
    int GetBuddysNumFound();
    bool m_exitToParent;
    Scrollerina m_resultScroller;
    int m_listStart,m_usedCount;
};
#if defined(_MSC_VER) && defined(_M_IX86)


#endif

UIOnlineSearchResult::UIOnlineSearchResult(ScreenConstructorData* sd)
    : MenuScreen(sd),m_exitToParent(false),
      m_resultScroller(GetPackageName(),"Scrollbar","Scrollbar",true,true,false,true),
      m_listStart(0),m_usedCount(0)
{
    gNewBuddyName=0;
    Setup();
    PopulateList();
    m_resultScroller.SetClickToSelectMode(true);
}

UIOnlineSearchResult::~UIOnlineSearchResult()
{
}

const char* UIOnlineSearchResult::GetBuddysFound(int index)
{


    return reinterpret_cast<const char*>(HLBApiUserFound(BuddyCore::instance()->getApiRef(),index));
}

__forceinline int UIOnlineSearchResult::GetBuddysNumFound()
{
    int numBuddies=0;
    const char* name;
    do {
        name=GetBuddysFound(numBuddies);
        if (name) ++numBuddies;
    } while (name);
    return numBuddies;
}

void UIOnlineSearchResult::Setup()
{
    char sztemp[32];
    int numBuddies=GetBuddysNumFound();
    int numSlots=numBuddies<8?numBuddies:8;
    for (int i=0;i<numSlots;++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
        FEngSNPrintf(sztemp,32,"option_%d",i+1);
        const char* currentPackageName=GetPackageName();
        FEString* feString=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(feString);
        FEngSNPrintf(sztemp,32,"option_mouse_%d",i+1);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_resultScroller.AddSlot(slot);
    }
}

void UIOnlineSearchResult::PopulateList()
{
    m_resultScroller.DeleteScrollerData();
    m_usedCount=0;
    int BuddyIter=0;
    int numBuddies=GetBuddysNumFound();
    bool bFinished=false;
    char sztemp[32];
    while (m_usedCount<numBuddies && !bFinished) {
        const char* pName=GetBuddysFound(m_listStart+BuddyIter);
        if (pName) {
            if (bStrCmp(pName,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
                ResultScrollerData* datum=::new (__FILE__,__LINE__) ResultScrollerData;
                FEngSNPrintf(sztemp,32,"option_%d",m_usedCount+1);
                const char* currentPackageName=GetPackageName();
                FEPrintf(currentPackageName,static_cast<int>(FEHashUpper(sztemp)),"%s",pName);
                datum->AddData(pName,0);
                datum->m_count=m_usedCount;
                bStrCpy(datum->m_name,pName);
                m_resultScroller.AddData(datum);
                m_resultScroller.Enable(datum);
                ++m_usedCount;
            }
            ++BuddyIter;
        } else bFinished=true;
    }
    for (int i=m_usedCount;i<8;++i) {
        FEngSNPrintf(sztemp,32,"OPTION_%d",i+1);
        const char* currentPackageName=GetPackageName();
        FEngHideObject(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
    }
    if (m_usedCount) {
        m_resultScroller.Reset(true);
        m_resultScroller.HighlightSelected();
    }
    m_resultScroller.Update(true);
}

MenuScreen* CreateUIOnlineSearchResult(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineSearchResult", 0) UIOnlineSearchResult(sd);
}


void UIOnlineSearchResult::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    switch (msg)
    {
    case FE_KEY_PAD_UP: m_resultScroller.ScrollPrev(); break;
    case FE_KEY_PAD_DOWN: m_resultScroller.ScrollNext(); break;
    case FE_MSG_PAD_ACCEPT:
        if (m_usedCount)
            gNewBuddyName=static_cast<ResultScrollerData*>(m_resultScroller.GetSelectedDatum())->m_name;
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),MsgTarget_PackageAndContents);
        break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),MsgTarget_PackageAndContents);
        break;
    case FE_KEY_INIT_COMPLETE:
        m_resultScroller.HighlightSelected();
        break;
    case FE_KEY_EXIT_COMPLETE:
        cFEng::Get()->QueuePackagePop(1);
        if (gNewBuddyName)
            cFEng::Get()->SendGameNotification(100,"OL_EAMessenger.fng",255);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        BuddyCore::instance()->UpdatePC();
        if (m_exitToParent)
        {
            cFEng::Get()->QueuePackagePop(1);
            m_exitToParent=false;
        }
        m_resultScroller.UpdateMousePC();
        break;
    }
}



UIOnlineSearchResult::ResultScrollerData::ResultScrollerData()
    : ScrollerDatum(),m_count(0) {}



UIOnlineSearchResult::ResultScrollerData::~ResultScrollerData() {}
