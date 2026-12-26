#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../../bware/inc/bList.hpp"
class ArrayScripts {
public:
    ArrayScripts(); virtual ~ArrayScripts();
    void SetGreyHash(unsigned int value); unsigned int GetGreyHash();
    void SetNormalHash(unsigned int value); unsigned int GetNormalHash();
    void SetHighlightHash(unsigned int value); unsigned int GetHighlightHash();
    void SetUnHighlightHash(unsigned int value); unsigned int GetUnHighlightHash();
private: unsigned int greyHash, normHash, highHash, unHighHash;
};
class ArrayDatum : public bTNode<ArrayDatum> {
public:
    ArrayDatum(unsigned int hash, unsigned int desc); virtual ~ArrayDatum();
    virtual void NotificationMessage(unsigned int msg, FEObject* pObj, unsigned int param1, unsigned int param2);
    void SetHash(unsigned int hash); void SetDesc(unsigned int desc);
    unsigned int GetHash(); unsigned int GetDesc();
    bool IsEnabled(); void SetEnabled(bool enabled); bool IsLocked(); void SetLocked(bool value);
    bool IsGreyedOut(); void SetGreyedOut(bool greyedOut); bool IsChecked(); void SetChecked(bool value);
private:
    unsigned int hash, desc; bool enabled, greyedOut, locked, checked;
};
class ArraySlot : public bTNode<ArraySlot> {
public:
    ArraySlot(FEObject* obj); virtual ~ArraySlot();
    virtual void Update(ArrayDatum* datum, bool isSelected);
    FEObject* GetFEngObject(); void SetScripts(ArrayScripts* theScripts);
private: FEObject* FEngObject; ArrayScripts* scripts;
};
class ImageArraySlot : public ArraySlot {
public:
    ImageArraySlot(FEImage* img); ~ImageArraySlot() ;
    void Update(ArrayDatum* datum,bool isSelected) ; void SetTexture(unsigned int tex_hash);
};
class StringArraySlot : public ArraySlot {
public:
    StringArraySlot(FEString* str); ~StringArraySlot() ;
    void Update(ArrayDatum* datum,bool isSelected) ; void SetNameHash(unsigned int name_hash);
};

class ArrayScroller {
public:
    ArrayScroller(const char* pkg_name,int w,int h,bool selectable); virtual ~ArrayScroller();
    virtual void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2);
    virtual void RefreshHeader();
    void AddSlot(ArraySlot* slot); void AddDatum(ArrayDatum* datum);
    void SetDescLabel(unsigned int hash); void SetDimensions(int w,int h);
    int GetWidth(); int GetHeight(); void ScrollLeft(); void ScrollRight(); void ScrollUp(); void ScrollDown();
    void UpdateMouse(); void SetMouseDownMsg(unsigned int msg); void SetClickToSelectMode(bool flag);
    int GetNumSlots(); ArraySlot* GetSlotAt(int index); int GetStartDatumNum(); int GetCurrentDatumNum();
    int GetNumDatum(); ArrayDatum* GetDatumAt(int index); ArrayDatum* GetCurrentDatum();
    void SetInitialPosition(int index); const char* GetPkgName(); FEPackage* GetPkg();
    void ClearData(); bool IsSelectableArray(); void SetScrollRegion(FEObject* region); ArrayScripts* GetScripts();
private:
    void SetSelection(ArrayDatum* newDatum,int newStartDatum); void SetSelectionAsOffScreen(); int ForceSelectionOnScreen(int new_datum,int start);
    void ScrollHor(eScrollDir dir); void ScrollVer(eScrollDir dir); void UpdateScrollbar();
    friend class ArrayScrollerMenu;
    bool pcSelectionChanged;
    bTList<ArraySlot> slots; bTList<ArrayDatum> data; ArrayDatum* currentDatum;
    int startDatum,width,height; unsigned int descLabel; const char* pkg_name; FEPackage* pkg;
    FEScrollBar ScrollBar; FEObject* pScrollRegion; bool bSelectableArray;
    ArrayScripts scripts; unsigned int mouseDownMsg; bool bInClickToSelectMode;
};
class ArrayScrollerMenu : public MenuScreen, public ArrayScroller {
public:
    ArrayScrollerMenu(ScreenConstructorData* sd,int w,int h,bool selectable); ~ArrayScrollerMenu() ;
    void NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2) ;

    eMenuSoundTriggers NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe) ;
    void RefreshHeader() ;
};

inline ArrayDatum::~ArrayDatum()
{}

inline ArraySlot::~ArraySlot()
{}

inline ImageArraySlot::~ImageArraySlot()
{}

inline ArrayScroller::~ArrayScroller()
{}

inline ArrayScrollerMenu::~ArrayScrollerMenu()
{}

inline void ArrayDatum::NotificationMessage(unsigned int msg , FEObject* object , unsigned int param1 , unsigned int param2 )
{}

inline int ArrayScroller::GetWidth()
{ return width; }

inline int ArrayScroller::GetHeight()
{ return height; }

inline int ArrayScroller::GetStartDatumNum()
{ return startDatum; }

inline ArrayDatum* ArrayScroller::GetCurrentDatum()
{ return currentDatum; }

inline void ArrayScroller::SetDescLabel(unsigned int hash)
{ descLabel=hash; }

inline void ArrayScroller::SetMouseDownMsg(unsigned int value)
{ mouseDownMsg=value; }

inline void ArrayScroller::SetClickToSelectMode(bool flag)
{ bInClickToSelectMode=flag; }

inline int ArrayScroller::GetNumSlots()
{ return slots.TraversebList(0); }

inline int ArrayScroller::GetNumDatum()
{ return data.TraversebList(0); }

inline int ArrayScroller::GetCurrentDatumNum()
{ return data.TraversebList(currentDatum)-1; }

inline void ArrayScroller::ScrollDown()
{ ScrollVer(eSD_NEXT); }

inline void ArraySlot::SetScripts(ArrayScripts* theScripts)
{ scripts=theScripts; }

inline FEObject* ArraySlot::GetFEngObject()
{ return FEngObject; }

inline unsigned int ArrayDatum::GetHash()
{ return hash; }

inline unsigned int ArrayDatum::GetDesc()
{ return desc; }

inline bool ArrayDatum::IsEnabled()
{ return enabled; }

inline bool ArrayDatum::IsGreyedOut()
{ return greyedOut; }

inline unsigned int ArrayScripts::GetGreyHash()
{ return greyHash; }

inline unsigned int ArrayScripts::GetNormalHash()
{ return normHash; }

inline unsigned int ArrayScripts::GetHighlightHash()
{ return highHash; }

inline unsigned int ArrayScripts::GetUnHighlightHash()
{ return unHighHash; }

inline void ArrayScroller::ScrollLeft()
{ ScrollHor(eSD_PREV); }

inline void ArrayScroller::ScrollRight()
{ ScrollHor(eSD_NEXT); }

inline void ArrayScripts::SetGreyHash(unsigned int value)
{ greyHash=value; }

inline void ArrayScripts::SetNormalHash(unsigned int value)
{ normHash=value; }

inline void ArrayScripts::SetHighlightHash(unsigned int value)
{ highHash=value; }

inline void ArrayScripts::SetUnHighlightHash(unsigned int value)
{ unHighHash=value; }

inline ArrayScripts::~ArrayScripts()
{}

inline bool ArrayDatum::IsLocked() { return locked; }

inline bool ArrayDatum::IsChecked() { return checked; }

inline void ArrayDatum::SetLocked(bool value) { locked=value; }

inline void ArrayDatum::SetChecked(bool value) { checked=value; }

inline void ArrayScroller::SetDimensions(int w,int h) { width=w; height=h; }

inline ArrayScripts* ArrayScroller::GetScripts() { return &scripts; }

inline bool ArrayScroller::IsSelectableArray() { return bSelectableArray; }

inline FEPackage* ArrayScroller::GetPkg() { return pkg; }

inline const char* ArrayScroller::GetPkgName() { return pkg_name; }

inline void ArrayScroller::SetScrollRegion(FEObject* region) { pScrollRegion=region; }

inline void ArrayScroller::ScrollUp() { ScrollVer(eSD_PREV); }
