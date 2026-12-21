#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../misc/Point.hpp"
#include "../../../../bware/inc/bList.hpp"
enum eScrollerAlignment { eSA_TOP=0,eSA_MIDDLE=1,eSA_BOTTOM=2,eSA_LEFT=0,eSA_RIGHT=2 };
// Original named PC payload, 0x4C bytes including the leading virtual pointer.
class IconOption : public bTNode<IconOption> {
public:
    IconOption(unsigned int,unsigned int,unsigned int); virtual ~IconOption();
    virtual void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int)=0;
    unsigned int GetName(); unsigned int GetDesc(); void StartScale(float,float);
    float GetScaleToPcnt(); float GetScaleStartSecs(); float GetScaleDurSecs(); float GetScaleAtStart();
    void SetScaleAtStart(float); bool IsAnimComplete(); void SetAnimComplete(bool);
    bool ReactsImmediately(); bool IsLocked(); void SetLocked(bool locked) { Locked=locked; } void SetReactImmediately(bool);
    bool IsTutorialAvailable(); const char* GetTutorialMovieName(); void SetTutorialMovieName(const char*);
    void SetFEngObject(FEObject*);
    unsigned int Item; FEObject* FEngObject; float XPos,YPos; unsigned int OriginalColor;
    bool IsGreyOut,IsFlashable,Locked; float OrigWidth,OrigHeight;
private:
    unsigned int NameHash,DescHash; float fScaleToPcnt,fScaleStartSecs,fScaleDurSecs,fScaleAtStart;
    bool bAnimComplete,bReactImmediately,bIsTutorialAvailable; const char* pTutorialMovieName;
};
class FEScrollyBookEnd : public IconOption {
public:
    FEScrollyBookEnd(unsigned int); ~FEScrollyBookEnd() ;
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
// Named PC data layout is 0x2C bytes. The real PC mouse virtual at +0x2C
// is recovered in R26 under a temporary method name.
class IconPanel {
public:
    IconPanel(const char*,const char*,const char*,const char*,bool); virtual ~IconPanel();
    virtual void Update(); virtual FEImage* AddOption(IconOption*); IconOption* RemoveOption(IconOption*);
    virtual void RemoveAll(); virtual void Act(unsigned int,FEObject*,unsigned int,unsigned int);
    virtual IconOption* GetHead(); IconOption* GetCurrentOption(); FEObject* GetMaster();
    IconOption* GetOption(int); bool AtHead(); bool AtTail();
    virtual bool IsHead(IconOption*); virtual bool IsTail(IconOption*); virtual bool IsEndOfList(IconOption*);
    unsigned int GetCurrentDesc(); unsigned int GetCurrentName(); bool CurrentReactsImmediately();
    int GetIndexToAdd(); int GetCurrentIndex(); virtual int GetOptionIndex(IconOption*);
    void ScrollNext(); void ScrollPrev(); virtual bool SetSelection(IconOption*); bool JustScrolled();
    virtual bool PcUpdateMouse();
    virtual void SetInitialPos(); void SetWrap(bool); void SetReactToInput(bool);
    bool IsHorizontal(); bool ReactsToInput();
protected: virtual void Scroll(eScrollDir); virtual void ScrollWrapped(eScrollDir);
private: void AnimateList(); void AnimateSelected(float&,float&); void ResizeList(float,float);
protected:
    bTList<IconOption> Options; IconOption* pCurrentNode; FEObject *pMaster,*pScrollRegion;
    const char *pPackageName,*pButtonName; float fIconSpacing; int iIndexToAdd;
    bool bWrap,bHorizontal,bJustScrolled,bReactToInput;
};
// Native virtual order audited in R26; embedded FEScrollBar size5C
// includes its recorded R23 mouse word. AnimateCubic begins native+90.
class IconScroller : public IconPanel {
public:
    IconScroller(const char*,const char*,const char*,const char*,float); ~IconScroller() ;
    void Update() ; virtual void AddInitialBookEnds(); FEImage* AddOption(IconOption*) ;
    virtual void SetInitialPos(int); bool SetSelection(IconOption*) ; void RemoveAll() ;
    bool PcUpdateMouse() ;
    void DelayUpdate(); void SetAllowFade(bool); void StartFadeIn(); void StartFadeOut();
    void SetIdleColor(unsigned int); void SetFadeColor(unsigned int); FEScrollBar* GetScrollBar();
    IconOption* GetHead() ; bool IsHead(IconOption*) ; bool IsTail(IconOption*) ;
    bool IsEndOfList(IconOption*) ; bool IsInitialized(); void SetInitialized();
    int GetOptionIndex(IconOption*) ; int CountElements(); bool IsEmpty();
protected:
    void Scroll(eScrollDir) ; void ScrollWrapped(eScrollDir) ;
    void ClipEdges(IconOption*,float); float Scale(float,float,float,float);
    void PositionOption(IconOption*); void UpdateFade(IconOption*,float); void UpdateArrows(); void PulseSelected();
    IconOption *HeadBookEnd,*TailBookEnd; FEScrollBar ScrollBar; tCubic1D AnimateCubic;
    eScrollerAlignment AlignmentToSelected; int iNumBookEnds,iNumVisible,iCurSelectedIndex;
    float fWidth,fHeight,fXCenter,fYCenter,fPulseState,fCurrentAddPos,fCurFadeTime,fMaxFadeTime;
    bool bAllowColorAnim,bFadingIn,bFadingOut,bInitialized,bDelayUpdate;
    unsigned int IdleColor,FadeColor;
};
class IconScrollerMenu : public MenuScreen {
public:
    IconScrollerMenu(ScreenConstructorData*); ~IconScrollerMenu() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    void DelayFadeIn(); void SetInitialOption(int); void StartInput(); void StopInput();
    void StorePrevNotification(unsigned int,FEObject*,unsigned int,unsigned int);
protected:
    virtual void RefreshHeader(); virtual void Setup() = 0; void AddOption(IconOption*);
    IconScroller Options; bool bWasLeftMouseDown,bFadeInIconsImmediately;
    FEString *pOptionName,*pOptionNameShadow,*pOptionDesc;
    unsigned int PrevButtonMessage; FEObject* PrevButtonObj; unsigned int PrevParam1,PrevParam2;
};

// PC 0051A4F0 | PS2 _$_10IconOption
inline IconOption::~IconOption()
{}

// PC 00528000 | PS2 _$_9IconPanel
inline IconPanel::~IconPanel()
{}

// PC 00528120 | PS2 _$_12IconScroller
inline IconScroller::~IconScroller()
{}

// PC 00544DD0 | PS2 _$_16IconScrollerMenu
inline IconScrollerMenu::~IconScrollerMenu()
{}

// PC 0058BC80 | PS2 _$_16FEScrollyBookEnd
inline FEScrollyBookEnd::~FEScrollyBookEnd()
{}

// PC 0058BC50 | PS2 React__16FEScrollyBookEndPCcUiP8FEObjectUiUi
inline void FEScrollyBookEnd::React(const char* pkg_name , unsigned int data , FEObject* obj , unsigned int param1 , unsigned int param2 )
{}

inline FEScrollyBookEnd::FEScrollyBookEnd(unsigned int tex_hash)
: IconOption(tex_hash,0,0) {}

// PC 00528010 | PS2 GetHead__9IconPanel
inline IconOption* IconPanel::GetHead()
{ return Options.GetHead(); }

// PC 00528020 | PS2 IsHead__9IconPanelP10IconOption
inline bool IconPanel::IsHead(IconOption* option)
{ return option==static_cast<IconOption*>(Options.HeadNode.Next); }

// PC 00528050 | PS2 IsTail__9IconPanelP10IconOption
inline bool IconPanel::IsTail(IconOption* option)
{ return option==static_cast<IconOption*>(Options.HeadNode.Prev); }

// PC 00528080 | PS2 IsEndOfList__9IconPanelP10IconOption
inline bool IconPanel::IsEndOfList(IconOption* option)
{ return option==Options.EndOfList(); }

// PC 005280B0 | PS2 RemoveAll__9IconPanel
inline void IconPanel::RemoveAll()
{ Options.DeleteAllElements(); iIndexToAdd=1; }

// PC 0050E770 | PS2 GetCurrentOption__9IconPanel
inline IconOption* IconPanel::GetCurrentOption()
{ return pCurrentNode; }

// PC 0050E780 | PS2 GetCurrentIndex__9IconPanel
inline int IconPanel::GetCurrentIndex()
{ return pCurrentNode ? GetOptionIndex(pCurrentNode) : 0; }

// PC 0050E7A0 | PS2 SetReactToInput__9IconPanelb
inline void IconPanel::SetReactToInput(bool react)
{ bReactToInput=react; }

// PC 00566F10 | PS2 ScrollNext__9IconPanel
inline void IconPanel::ScrollNext()
{ if (bWrap) ScrollWrapped(eSD_NEXT); else Scroll(eSD_NEXT); }

// PC 00566F30 | PS2 ScrollPrev__9IconPanel
inline void IconPanel::ScrollPrev()
{ if (bWrap) ScrollWrapped(eSD_PREV); else Scroll(eSD_PREV); }

// PC 0050E7B0 | PS2 StartFadeIn__12IconScroller
inline void IconScroller::StartFadeIn()
{ bDelayUpdate=false; bFadingIn=true; bFadingOut=false; fCurFadeTime=0.0f; }

// PC 0050E7D0 | PS2 SetIdleColor__12IconScrollerUi
inline void IconScroller::SetIdleColor(unsigned int color)
{ IdleColor=color; }

// PC 0050E7E0 | PS2 SetFadeColor__12IconScrollerUi
inline void IconScroller::SetFadeColor(unsigned int color)
{ FadeColor=color; }

// PC 0050E7F0 | PS2 SetInitialOption__16IconScrollerMenui
inline void IconScrollerMenu::SetInitialOption(int index)
{ if (bFadeInIconsImmediately) Options.StartFadeIn(); Options.SetInitialPos(index); }

// PC 0059BA40 | PS2 IsEndOfList__12IconScrollerP10IconOption
inline bool IconScroller::IsEndOfList(IconOption* option)
{ return option==TailBookEnd || option==HeadBookEnd; }

// PC 0059BA60 | PS2 GetHead__12IconScroller
inline IconOption* IconScroller::GetHead()
{ return HeadBookEnd->GetNext(); }

// PC 0059BA80 | PS2 IsHead__12IconScrollerP10IconOption
inline bool IconScroller::IsHead(IconOption* option)
{ return option==HeadBookEnd->GetNext(); }

// PC 0059BAB0 | PS2 IsTail__12IconScrollerP10IconOption
inline bool IconScroller::IsTail(IconOption* option)
{ return option==static_cast<IconOption*>(TailBookEnd->Prev); }

// PC 0x00586FFE | own original PS2 header scope
inline void IconOption::SetTutorialMovieName(const char* name)
{ bIsTutorialAvailable=true; pTutorialMovieName=name; }

// PC 0x0057391E | own original PS2 header scope
inline bool IconOption::IsTutorialAvailable()
{ return bIsTutorialAvailable; }

// PC 0x0057387E | own original PS2 header scope
inline unsigned int IconOption::GetName()
{ return NameHash; }

// PC 0x005738BA | own original PS2 header scope
inline unsigned int IconOption::GetDesc()
{ return DescHash; }

// PC 00573874 | PS2 GetCurrentName__9IconPanel
inline unsigned int IconPanel::GetCurrentName()
{ return pCurrentNode ? pCurrentNode->GetName() : 0; }

// PC 005738B0 | PS2 GetCurrentDesc__9IconPanel
inline unsigned int IconPanel::GetCurrentDesc()
{ return pCurrentNode ? pCurrentNode->GetDesc() : 0; }

// PC 005738CE | PS2 AtHead__9IconPanel
inline bool IconPanel::AtHead()
{ return IsHead(pCurrentNode); }

// PC 005738F6 | PS2 AtTail__9IconPanel
inline bool IconPanel::AtTail()
{ return IsTail(pCurrentNode); }

// PC 00573822 | PS2 JustScrolled__9IconPanel
inline bool IconPanel::JustScrolled()
{ return bJustScrolled; }

// PC 0x00587559 | own original PS2 header scope
inline float IconOption::GetScaleToPcnt()
{ return fScaleToPcnt; }

// PC 0x0058756B | own original PS2 header scope
inline float IconOption::GetScaleStartSecs()
{ return fScaleStartSecs; }

// PC 0x0058756E | own original PS2 header scope
inline float IconOption::GetScaleDurSecs()
{ return fScaleDurSecs; }

// PC 0x0058755C | own original PS2 header scope
inline float IconOption::GetScaleAtStart()
{ return fScaleAtStart; }

// PC 0x00587546 | own original PS2 header scope
inline bool IconOption::IsAnimComplete()
{ return bAnimComplete; }

// PC 0x005875D3 | own original PS2 header scope
inline void IconOption::SetScaleAtStart(float scale)
{ fScaleAtStart=scale; }

// PC 0x005875D6 | own original PS2 header scope
inline void IconOption::SetAnimComplete(bool value)
{ bAnimComplete=value; }

inline void IconOption::SetReactImmediately(bool react)
{ bReactImmediately=react; }


inline FEObject* IconPanel::GetMaster() { return pMaster; }


inline int IconPanel::GetIndexToAdd() { return iIndexToAdd; }


inline bool IconPanel::IsHorizontal() { return bHorizontal; }


inline bool IconPanel::ReactsToInput() { return bReactToInput; }


inline bool IconPanel::CurrentReactsImmediately() { return pCurrentNode && pCurrentNode->ReactsImmediately(); }


inline bool IconOption::ReactsImmediately() { return bReactImmediately; }


inline const char* IconOption::GetTutorialMovieName() { return pTutorialMovieName; }


inline void IconScroller::SetInitialized() { bInitialized=true; }


inline void IconScroller::SetAllowFade(bool allow) { bAllowColorAnim=allow; }


inline void IconScroller::DelayUpdate() { bDelayUpdate=true; }


inline void IconScroller::StartFadeOut() { bFadingIn=false; bFadingOut=true; fCurFadeTime=fMaxFadeTime; }


inline FEScrollBar* IconScroller::GetScrollBar() { return &ScrollBar; }


inline int IconScroller::CountElements() { return Options.CountElements()-iNumBookEnds; }


inline bool IconScroller::IsEmpty() { return CountElements()==0; }


inline void IconScrollerMenu::DelayFadeIn() { Options.DelayUpdate(); bFadeInIconsImmediately=false; }


inline void IconScrollerMenu::StopInput() { Options.SetReactToInput(false); }

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(IconPanel)==44,"Native IconPanel constructor fields");
static_assert(sizeof(IconScroller)==252,"Native embedded scrollbar and cubic layout");
static_assert(sizeof(IconScrollerMenu)==328,"Native menu constructor and derived allocations");
#endif
