#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../misc/Point.hpp"
#include "../../../../bware/inc/bList.hpp"
enum eScrollerAlignment { eSA_TOP=0,eSA_MIDDLE=1,eSA_BOTTOM=2,eSA_LEFT=0,eSA_RIGHT=2 };

class IconOption : public bTNode<IconOption> {
public:
    IconOption(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); virtual ~IconOption();
    virtual void React(const char* packageName,unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)=0;
    unsigned int GetName(); unsigned int GetDesc(); void StartScale(float scale_to,float duration);
    float GetScaleToPcnt(); float GetScaleStartSecs(); float GetScaleDurSecs(); float GetScaleAtStart();
    void SetScaleAtStart(float scale); bool IsAnimComplete(); void SetAnimComplete(bool value);
    bool ReactsImmediately(); bool IsLocked(); void SetLocked(bool locked) { Locked=locked; } void SetReactImmediately(bool react);
    bool IsTutorialAvailable(); const char* GetTutorialMovieName(); void SetTutorialMovieName(const char* name);
    void SetFEngObject(FEObject* obj);
    unsigned int Item; FEObject* FEngObject; float XPos,YPos; unsigned int OriginalColor;
    bool IsGreyOut,IsFlashable,Locked; float OrigWidth,OrigHeight;
private:
    unsigned int NameHash,DescHash; float fScaleToPcnt,fScaleStartSecs,fScaleDurSecs,fScaleAtStart;
    bool bAnimComplete,bReactImmediately,bIsTutorialAvailable; const char* pTutorialMovieName;
};
class FEScrollyBookEnd : public IconOption {
public:
    FEScrollyBookEnd(unsigned int tex_hash); ~FEScrollyBookEnd() ;
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};

class IconPanel {
public:
    IconPanel(const char* pkg_name,const char* master,const char* fe_button,const char* scroll_region,bool wrap); virtual ~IconPanel();
    virtual void Update(); virtual FEImage* AddOption(IconOption* option); IconOption* RemoveOption(IconOption* iconOption);
    virtual void RemoveAll(); virtual void Act(unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2);
    virtual IconOption* GetHead(); IconOption* GetCurrentOption(); FEObject* GetMaster();
    IconOption* GetOption(int to_find); bool AtHead(); bool AtTail();
    virtual bool IsHead(IconOption* option); virtual bool IsTail(IconOption* option); virtual bool IsEndOfList(IconOption* opt);
    unsigned int GetCurrentDesc(); unsigned int GetCurrentName(); bool CurrentReactsImmediately();
    int GetIndexToAdd(); int GetCurrentIndex(); virtual int GetOptionIndex(IconOption* to_find);
    void ScrollNext(); void ScrollPrev(); virtual bool SetSelection(IconOption* option); bool JustScrolled();
    virtual bool PcUpdateMouse();
    virtual void SetInitialPos(); void SetWrap(bool wrap); void SetReactToInput(bool react);
    bool IsHorizontal(); bool ReactsToInput();
protected: virtual void Scroll(eScrollDir dir); virtual void ScrollWrapped(eScrollDir dir);
private: void AnimateList(); void AnimateSelected(float& list_width,float& list_height); void ResizeList(float list_width,float list_height);
protected:
    bTList<IconOption> Options; IconOption* pCurrentNode; FEObject *pMaster,*pScrollRegion;
    const char *pPackageName,*pButtonName; float fIconSpacing; int iIndexToAdd;
    bool bWrap,bHorizontal,bJustScrolled,bReactToInput;
};

class IconScroller : public IconPanel {
public:
    IconScroller(const char* pkg_name,const char* master,const char* fe_button,const char* scroll_region,float width); ~IconScroller() ;
    void Update() ; virtual void AddInitialBookEnds(); FEImage* AddOption(IconOption* option) ;
    virtual void SetInitialPos(int index); bool SetSelection(IconOption* option) ; void RemoveAll() ;
    bool PcUpdateMouse() ;
    void DelayUpdate(); void SetAllowFade(bool allow); void StartFadeIn(); void StartFadeOut();
    void SetIdleColor(unsigned int color); void SetFadeColor(unsigned int color); FEScrollBar* GetScrollBar();
    IconOption* GetHead() ; bool IsHead(IconOption* option) ; bool IsTail(IconOption* option) ;
    bool IsEndOfList(IconOption* opt) ; bool IsInitialized(); void SetInitialized();
    int GetOptionIndex(IconOption* to_find) ; int CountElements(); bool IsEmpty();
protected:
    void Scroll(eScrollDir dir) ; void ScrollWrapped(eScrollDir dir) ;
    void ClipEdges(IconOption* option,float pos); float Scale(float x,float center,float scroll_size,float thumb_size);
    void PositionOption(IconOption* option); void UpdateFade(IconOption* option,float scale); void UpdateArrows(); void PulseSelected();
    IconOption *HeadBookEnd,*TailBookEnd; FEScrollBar ScrollBar; tCubic1D AnimateCubic;
    eScrollerAlignment AlignmentToSelected; int iNumBookEnds,iNumVisible,iCurSelectedIndex;
    float fWidth,fHeight,fXCenter,fYCenter,fPulseState,fCurrentAddPos,fCurFadeTime,fMaxFadeTime;
    bool bAllowColorAnim,bFadingIn,bFadingOut,bInitialized,bDelayUpdate;
    unsigned int IdleColor,FadeColor;
};
class IconScrollerMenu : public MenuScreen {
public:
    IconScrollerMenu(ScreenConstructorData* sd); ~IconScrollerMenu() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
    void DelayFadeIn(); void SetInitialOption(int index); void StartInput(); void StopInput();
    void StorePrevNotification(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2);
protected:
    virtual void RefreshHeader(); virtual void Setup() = 0; void AddOption(IconOption* option);
    IconScroller Options; bool bWasLeftMouseDown,bFadeInIconsImmediately;
    FEString *pOptionName,*pOptionNameShadow,*pOptionDesc;
    unsigned int PrevButtonMessage; FEObject* PrevButtonObj; unsigned int PrevParam1,PrevParam2;
};

inline IconOption::~IconOption()
{}

inline IconPanel::~IconPanel()
{}

inline IconScroller::~IconScroller()
{}

inline IconScrollerMenu::~IconScrollerMenu()
{}

inline FEScrollyBookEnd::~FEScrollyBookEnd()
{}

inline void FEScrollyBookEnd::React(const char* pkg_name , unsigned int data , FEObject* obj , unsigned int param1 , unsigned int param2 )
{}

inline FEScrollyBookEnd::FEScrollyBookEnd(unsigned int tex_hash)
: IconOption(tex_hash,0,0) {}

inline IconOption* IconPanel::GetHead()
{ return Options.GetHead(); }

inline bool IconPanel::IsHead(IconOption* option)
{ return option==static_cast<IconOption*>(Options.HeadNode.Next); }

inline bool IconPanel::IsTail(IconOption* option)
{ return option==static_cast<IconOption*>(Options.HeadNode.Prev); }

inline bool IconPanel::IsEndOfList(IconOption* opt)
{ return opt==Options.EndOfList(); }

inline void IconPanel::RemoveAll()
{ Options.DeleteAllElements(); iIndexToAdd=1; }

inline IconOption* IconPanel::GetCurrentOption()
{ return pCurrentNode; }

inline int IconPanel::GetCurrentIndex()
{ return pCurrentNode ? GetOptionIndex(pCurrentNode) : 0; }

inline void IconPanel::SetReactToInput(bool react)
{ bReactToInput=react; }

inline void IconPanel::ScrollNext()
{ if (bWrap) ScrollWrapped(eSD_NEXT); else Scroll(eSD_NEXT); }

inline void IconPanel::ScrollPrev()
{ if (bWrap) ScrollWrapped(eSD_PREV); else Scroll(eSD_PREV); }

inline void IconScroller::StartFadeIn()
{ bDelayUpdate=false; bFadingIn=true; bFadingOut=false; fCurFadeTime=0.0f; }

inline void IconScroller::SetIdleColor(unsigned int color)
{ IdleColor=color; }

inline void IconScroller::SetFadeColor(unsigned int color)
{ FadeColor=color; }

inline void IconScrollerMenu::SetInitialOption(int index)
{ if (bFadeInIconsImmediately) Options.StartFadeIn(); Options.SetInitialPos(index); }

inline bool IconScroller::IsEndOfList(IconOption* opt)
{ return opt==TailBookEnd || opt==HeadBookEnd; }

inline IconOption* IconScroller::GetHead()
{ return HeadBookEnd->GetNext(); }

inline bool IconScroller::IsHead(IconOption* option)
{ return option==HeadBookEnd->GetNext(); }

inline bool IconScroller::IsTail(IconOption* option)
{ return option==static_cast<IconOption*>(TailBookEnd->Prev); }

inline void IconOption::SetTutorialMovieName(const char* name)
{ bIsTutorialAvailable=true; pTutorialMovieName=name; }

inline bool IconOption::IsTutorialAvailable()
{ return bIsTutorialAvailable; }

inline unsigned int IconOption::GetName()
{ return NameHash; }

inline unsigned int IconOption::GetDesc()
{ return DescHash; }

inline unsigned int IconPanel::GetCurrentName()
{ return pCurrentNode ? pCurrentNode->GetName() : 0; }

inline unsigned int IconPanel::GetCurrentDesc()
{ return pCurrentNode ? pCurrentNode->GetDesc() : 0; }

inline bool IconPanel::AtHead()
{ return IsHead(pCurrentNode); }

inline bool IconPanel::AtTail()
{ return IsTail(pCurrentNode); }

inline bool IconPanel::JustScrolled()
{ return bJustScrolled; }

inline float IconOption::GetScaleToPcnt()
{ return fScaleToPcnt; }

inline float IconOption::GetScaleStartSecs()
{ return fScaleStartSecs; }

inline float IconOption::GetScaleDurSecs()
{ return fScaleDurSecs; }

inline float IconOption::GetScaleAtStart()
{ return fScaleAtStart; }

inline bool IconOption::IsAnimComplete()
{ return bAnimComplete; }

inline void IconOption::SetScaleAtStart(float scale)
{ fScaleAtStart=scale; }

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
