#pragma once
#include "../../menuscreens/common/FEMenuScreen.hpp"
#include "../../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../../../../bware/inc/bList.hpp"
#include "../../menuscreens/common/feScrollerina.hpp"
class FEString;
class MemoryCardMessage;
class FEMemWidget;

class UIMemcardList : public MenuScreen {
public:
    enum ListOp { MCLO_Load=0, MCLO_Delete=1 };
    UIMemcardList(ScreenConstructorData* sd);~UIMemcardList() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int parameter,unsigned int param2) ;
    FEMemWidget* AddItem(const char* pName,const char* pDate,int size,int flag);
    const char* GetFileName(int find);int GetSize();bool IsReady();void UpdateOperation();ListOp GetListOp();
    Scrollerina m_SaveGameList;
private:
    int m_Initialized,m_ListOp;unsigned int m_LastMsg;FEMemWidget* m_pCreateNew;
};

class UIMemcardKeyboard : public MenuScreen
{
public:
    UIMemcardKeyboard(ScreenConstructorData* sd);
    ~UIMemcardKeyboard() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    void ShowKeyboard();
    virtual void Setup();
    virtual void Abort();
protected:
    FEString *m_pTitleMaster,*m_pDisplayMsg,*m_pDisplayMsgShadow,*m_pOK,*m_pCancel;
};

class UIMemcardBase : public UIMemcardKeyboard
{
    friend class UIMemcardList;
    friend MenuScreen* CreateMemcardListFiles(ScreenConstructorData* sd);
public:
    class Item : public bTNode<Item>
    {
    public:
        char m_Name[32],m_Data[32];
        MemCardFileFlag m_Flag;
        int m_Size;
    };
    char m_FileName[32];
    UIMemcardBase(ScreenConstructorData* sd);
    ~UIMemcardBase() ;
    void NotificationMessageGoThroughAll(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2);
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int parameter,unsigned int control) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
    void TranslateButton(FEObject* obj);
    void SetStringCheckingCard();
    void SetMessage(short* pMsg);
    void SetButtonText(short* first,short* second,short* third);
    void SetIcon(unsigned int icon);
    void AddJoySelect(FEObject* obj);
    void RemoveJoySelect(FEObject* obj);
    int BuildDeleteList(const char* pName,const char** pList);
    bool IsProfile(const char* pName);
    void ShowYesNo(unsigned int language_main,unsigned int flag);
    void ShowOK(unsigned int language_main,unsigned int flag);
    void SetScreenVisible(bool visible,int nButtons);
    virtual void ShowKeyboard();
    virtual void DoSelect(const char* pFileName);
    void InitCompleteDoList();
    void InitComplete();
    void ExitComplete();
    void Setup() ;
    void Abort() ;
    void HandleAutoSaveError();
    void HandleAutoSaveOverwriteMessage();
    void HandleButtonPressed(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2,bool bPadBack);
    void DoSaveFlow(int flow);
    bool IsExpectingInput();
    void ShowMessage(MemoryCardMessage* msg);
    void ShowMessage(const wchar_t* message,unsigned int nOptions,const wchar_t* option1,const wchar_t* option2,const wchar_t* option3);
    bool IsInButtonAnimation();
    void ActivateChild();
    void PopChild();
    bool AddItem(const char* pName,const char* pDate,int size,int flag);
    void EmptyFileList();
protected:
    int mIndex,m_Flow;
    bool m_ExpectingInput;
    int m_LoadedNetConfig,m_nMsgOptions;
    bool m_bVisible,m_bDelayedFailed,m_bInButtonAnimation,m_bAnyButtonVisible;
    UIMemcardList* m_pChild;
    bTList<Item> m_Items;
    void SetupPromptCreate();
    void SetupPromptNoProfileFound();
    void SetupPromptContinueAutoSave();
    void SetupPromptSaveConfirm();
    void SetupPromptForSave();
    void SetupPromptBootloadOK();
    void SetupAutoSaveOverwritePrompt();
    void SetupAutoSaveConfirmPrompt();
    void SetupPromptAutoSaveEnableFailedNoCard();
    void SetupPromptCorruptProfile();
    void SetupPromptSaveStable();
    void HideAllButtons();
    void ShowButton(int index,bool bShow,short* pText);
    Item* FindItem(const char* pName);
private:
    bool m_SimPausedForMemcard;
    void SetMessageBlurbText(short* text);
    void SetMessageBlurbText(char* text);
    void SetMessageBlurbText(unsigned int hash);
    void FindScreenSize(const wchar_t* message);
    unsigned int GetAutoSaveWarning();
    unsigned int GetAutoSaveWarning2();
};

inline void UIMemcardKeyboard::Abort() {}

inline void UIMemcardBase::DoSelect(const char* pFileName) {}

inline UIMemcardKeyboard::~UIMemcardKeyboard() {  }

inline bool UIMemcardBase::IsExpectingInput() { return m_ExpectingInput; }

inline bool UIMemcardBase::IsInButtonAnimation() { return m_bInButtonAnimation; }

inline UIMemcardList::ListOp UIMemcardList::GetListOp() { return static_cast<ListOp>(m_ListOp); }
