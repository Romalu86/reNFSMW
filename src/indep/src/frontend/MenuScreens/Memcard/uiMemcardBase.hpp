#pragma once
#include "../../menuscreens/common/FEMenuScreen.hpp"
#include "../../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../../../../bware/inc/bList.hpp"
#include "../../menuscreens/common/feScrollerina.hpp"
class FEString;
class MemoryCardMessage;
class FEMemWidget;
// Native complete240-byte list: MenuScreen44 +Scrollerina180; original
// tail m_Initialized+E0,m_ListOp+E4,m_LastMsg+E8,m_pCreateNew+EC.
// Native constructor leaves LastMsg/CreateNew untouched; no padding added.
class UIMemcardList : public MenuScreen {
public:
    enum ListOp { MCLO_Load=0, MCLO_Delete=1 };
    UIMemcardList(ScreenConstructorData*);~UIMemcardList() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    FEMemWidget* AddItem(const char*,const char*,int,int);
    const char* GetFileName(int);int GetSize();bool IsReady();void UpdateOperation();ListOp GetListOp();
    Scrollerina m_SaveGameList;
private:
    int m_Initialized,m_ListOp;unsigned int m_LastMsg;FEMemWidget* m_pCreateNew;
};
// Native named layout: MenuScreen0x2C + five pointers =0x40.
// Native virtual sequence is anchored by the PC tables in the R18 manifest.
class UIMemcardKeyboard : public MenuScreen
{
public:
    UIMemcardKeyboard(ScreenConstructorData*);
    ~UIMemcardKeyboard() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void ShowKeyboard();
    virtual void Setup();
    virtual void Abort();
protected:
    FEString *m_pTitleMaster,*m_pDisplayMsg,*m_pDisplayMsgShadow,*m_pOK,*m_pCancel;
};
// Native size0x88: original bools are byte-sized, with child+78/list+7C.
class UIMemcardBase : public UIMemcardKeyboard
{
    friend class UIMemcardList;
    friend MenuScreen* CreateMemcardListFiles(ScreenConstructorData*);
public:
    class Item : public bTNode<Item>
    {
    public:
        char m_Name[32],m_Data[32];
        MemCardFileFlag m_Flag;
        int m_Size;
    };
    char m_FileName[32];
    UIMemcardBase(ScreenConstructorData*);
    ~UIMemcardBase() ;
    void NotificationMessageGoThroughAll(unsigned int,FEObject*,unsigned int,unsigned int);
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    void TranslateButton(FEObject*);
    void SetStringCheckingCard();
    void SetMessage(short*);
    void SetButtonText(short*,short*,short*);
    void SetIcon(unsigned int);
    void AddJoySelect(FEObject*);
    void RemoveJoySelect(FEObject*);
    int BuildDeleteList(const char*,const char**);
    bool IsProfile(const char*);
    void ShowYesNo(unsigned int,unsigned int);
    void ShowOK(unsigned int,unsigned int);
    void SetScreenVisible(bool,int);
    virtual void ShowKeyboard();
    virtual void DoSelect(const char*);
    void InitCompleteDoList();
    void InitComplete();
    void ExitComplete();
    void Setup() ;
    void Abort() ;
    void HandleAutoSaveError();
    void HandleAutoSaveOverwriteMessage();
    void HandleButtonPressed(unsigned int,FEObject*,unsigned int,unsigned int,bool);
    void DoSaveFlow(int);
    bool IsExpectingInput();
    void ShowMessage(MemoryCardMessage*);
    void ShowMessage(const wchar_t*,unsigned int,const wchar_t*,const wchar_t*,const wchar_t*);
    bool IsInButtonAnimation();
    void ActivateChild();
    void PopChild();
    bool AddItem(const char*,const char*,int,int);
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
    void ShowButton(int,bool,short*);
    Item* FindItem(const char*);
private:
    bool m_SimPausedForMemcard;
    void SetMessageBlurbText(short*);
    void SetMessageBlurbText(char*);
    void SetMessageBlurbText(unsigned int);
    void FindScreenSize(const wchar_t*);
    unsigned int GetAutoSaveWarning();
    unsigned int GetAutoSaveWarning2();
};

// PC 00517BD0; explicit own original definition.
inline void UIMemcardKeyboard::Abort() {}

// PC 0054F7C0; explicit own original definition.
inline void UIMemcardBase::DoSelect(const char*) {}

// R18 continuation accessors.
// PC 00517BC0.
inline UIMemcardKeyboard::~UIMemcardKeyboard() {  }
// PC 00517C00.
inline bool UIMemcardBase::IsExpectingInput() { return m_ExpectingInput; }
// PC 00517C10.
inline bool UIMemcardBase::IsInButtonAnimation() { return m_bInButtonAnimation; }


inline UIMemcardList::ListOp UIMemcardList::GetListOp() { return static_cast<ListOp>(m_ListOp); }

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(UIMemcardKeyboard)==0x40,"Native complete keyboard prefix");
static_assert(sizeof(UIMemcardBase)==0x88,"Native complete memcard base allocation");
static_assert(sizeof(UIMemcardList)==0xF0,"Native complete memcard list allocation");
#endif
