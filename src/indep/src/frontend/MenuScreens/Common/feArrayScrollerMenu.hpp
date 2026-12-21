#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
#include "../../../../bware/inc/bList.hpp"
class ArrayScripts {
public:
    ArrayScripts(); virtual ~ArrayScripts();
    void SetGreyHash(unsigned int); unsigned int GetGreyHash();
    void SetNormalHash(unsigned int); unsigned int GetNormalHash();
    void SetHighlightHash(unsigned int); unsigned int GetHighlightHash();
    void SetUnHighlightHash(unsigned int); unsigned int GetUnHighlightHash();
private: unsigned int greyHash, normHash, highHash, unHighHash;
};
class ArrayDatum : public bTNode<ArrayDatum> {
public:
    ArrayDatum(unsigned int, unsigned int); virtual ~ArrayDatum();
    virtual void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int);
    void SetHash(unsigned int); void SetDesc(unsigned int);
    unsigned int GetHash(); unsigned int GetDesc();
    bool IsEnabled(); void SetEnabled(bool); bool IsLocked(); void SetLocked(bool);
    bool IsGreyedOut(); void SetGreyedOut(bool); bool IsChecked(); void SetChecked(bool);
private:
    unsigned int hash, desc; bool enabled, greyedOut, locked, checked;
};
class ArraySlot : public bTNode<ArraySlot> {
public:
    ArraySlot(FEObject*); virtual ~ArraySlot();
    virtual void Update(ArrayDatum*, bool);
    FEObject* GetFEngObject(); void SetScripts(ArrayScripts*);
private: FEObject* FEngObject; ArrayScripts* scripts;
};
class ImageArraySlot : public ArraySlot {
public:
    ImageArraySlot(FEImage*); ~ImageArraySlot() ;
    void Update(ArrayDatum*,bool) ; void SetTexture(unsigned int);
};
class StringArraySlot : public ArraySlot {
public:
    StringArraySlot(FEString*); ~StringArraySlot() ;
    void Update(ArrayDatum*,bool) ; void SetNameHash(unsigned int);
};
// Native PC sizeB4: the real byte+4 and FEScrollBar word+58 have R23
// temporary names recorded in the database. Slots+8, data+10, ScrollBar+34,
// region+90, selectable+94, scripts+98, mouseDownMsg+AC, clickMode+B0.
class ArrayScroller {
public:
    ArrayScroller(const char*,int,int,bool); virtual ~ArrayScroller();
    virtual void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int);
    virtual void RefreshHeader();
    void AddSlot(ArraySlot*); void AddDatum(ArrayDatum*);
    void SetDescLabel(unsigned int); void SetDimensions(int,int);
    int GetWidth(); int GetHeight(); void ScrollLeft(); void ScrollRight(); void ScrollUp(); void ScrollDown();
    void UpdateMouse(); void SetMouseDownMsg(unsigned int); void SetClickToSelectMode(bool);
    int GetNumSlots(); ArraySlot* GetSlotAt(int); int GetStartDatumNum(); int GetCurrentDatumNum();
    int GetNumDatum(); ArrayDatum* GetDatumAt(int); ArrayDatum* GetCurrentDatum();
    void SetInitialPosition(int); const char* GetPkgName(); FEPackage* GetPkg();
    void ClearData(); bool IsSelectableArray(); void SetScrollRegion(FEObject*); ArrayScripts* GetScripts();
private:
    void SetSelection(ArrayDatum*,int); void SetSelectionAsOffScreen(); int ForceSelectionOnScreen(int,int);
    void ScrollHor(eScrollDir); void ScrollVer(eScrollDir); void UpdateScrollbar();
    friend class ArrayScrollerMenu;
    bool pcSelectionChanged;
    bTList<ArraySlot> slots; bTList<ArrayDatum> data; ArrayDatum* currentDatum;
    int startDatum,width,height; unsigned int descLabel; const char* pkg_name; FEPackage* pkg;
    FEScrollBar ScrollBar; FEObject* pScrollRegion; bool bSelectableArray;
    ArrayScripts scripts; unsigned int mouseDownMsg; bool bInClickToSelectMode;
};
class ArrayScrollerMenu : public MenuScreen, public ArrayScroller {
public:
    ArrayScrollerMenu(ScreenConstructorData*,int,int,bool); ~ArrayScrollerMenu() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    // PC-only override of the existing MenuScreen sound slot; no new slot.
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    void RefreshHeader() ;
};

// PC 0051D290 | PS2 _$_10ArrayDatum
inline ArrayDatum::~ArrayDatum()
{}

// PC 0051D2D0 | PS2 _$_9ArraySlot
inline ArraySlot::~ArraySlot()
{}

// PC 00588160 | PS2 _$_14ImageArraySlot
inline ImageArraySlot::~ImageArraySlot()
{}

// PC 0052A600 | PS2 _$_13ArrayScroller
inline ArrayScroller::~ArrayScroller()
{}

// PC 0052A680 | PS2 _$_17ArrayScrollerMenu
inline ArrayScrollerMenu::~ArrayScrollerMenu()
{}

// PC 0051D2A0 | PS2 NotificationMessage__10ArrayDatumUiP8FEObjectUiUi
inline void ArrayDatum::NotificationMessage(unsigned int msg , FEObject* object , unsigned int param1 , unsigned int param2 )
{}

// PC 00510610 | PS2 GetWidth__13ArrayScroller
inline int ArrayScroller::GetWidth()
{ return width; }

// PC 00510620 | PS2 GetHeight__13ArrayScroller
inline int ArrayScroller::GetHeight()
{ return height; }

// PC 00510670 | PS2 GetStartDatumNum__13ArrayScroller
inline int ArrayScroller::GetStartDatumNum()
{ return startDatum; }

// PC 005106C0 | PS2 GetCurrentDatum__13ArrayScroller
inline ArrayDatum* ArrayScroller::GetCurrentDatum()
{ return currentDatum; }

// PC 00510600 | PS2 SetDescLabel__13ArrayScrollerUi
inline void ArrayScroller::SetDescLabel(unsigned int value)
{ descLabel=value; }

// PC 00510640 | PS2 SetMouseDownMsg__13ArrayScrollerUi
inline void ArrayScroller::SetMouseDownMsg(unsigned int value)
{ mouseDownMsg=value; }

// PC 00510650 | PS2 SetClickToSelectMode__13ArrayScrollerb
inline void ArrayScroller::SetClickToSelectMode(bool value)
{ bInClickToSelectMode=value; }

// PC 00510660 | PS2 GetNumSlots__13ArrayScroller
inline int ArrayScroller::GetNumSlots()
{ return slots.TraversebList(0); }

// PC 005106B0 | PS2 GetNumDatum__13ArrayScroller
inline int ArrayScroller::GetNumDatum()
{ return data.TraversebList(0); }

// PC 00510680 | PS2 GetCurrentDatumNum__13ArrayScroller
inline int ArrayScroller::GetCurrentDatumNum()
{ return data.TraversebList(currentDatum)-1; }

// PC 00510630 | PS2 ScrollDown__13ArrayScroller
inline void ArrayScroller::ScrollDown()
{ ScrollVer(eSD_NEXT); }

// PC 005881FA | PS2 SetScripts__9ArraySlotP12ArrayScripts
inline void ArraySlot::SetScripts(ArrayScripts* theScripts)
{ scripts=theScripts; }

// PC 00573AE4 | PS2 GetFEngObject__9ArraySlot
inline FEObject* ArraySlot::GetFEngObject()
{ return FEngObject; }

// PC 0x00573B17 | own original PS2 header scope
inline unsigned int ArrayDatum::GetHash()
{ return hash; }

// PC 0x00593233 | own original PS2 header scope
inline unsigned int ArrayDatum::GetDesc()
{ return desc; }

// PC 0x00573A04 | own original PS2 header scope
inline bool ArrayDatum::IsEnabled()
{ return enabled; }

// PC 0x005739F6 | own original PS2 header scope
inline bool ArrayDatum::IsGreyedOut()
{ return greyedOut; }

// PC 0x00573AAE | own original PS2 header scope
inline unsigned int ArrayScripts::GetGreyHash()
{ return greyHash; }

// PC 0x00573A7D | own original PS2 header scope
inline unsigned int ArrayScripts::GetNormalHash()
{ return normHash; }

// PC 0x00573A1A | own original PS2 header scope
inline unsigned int ArrayScripts::GetHighlightHash()
{ return highHash; }

// PC 0x00573A66 | own original PS2 header scope
inline unsigned int ArrayScripts::GetUnHighlightHash()
{ return unHighHash; }

// PC 00594A60 | PS2 ScrollLeft__13ArrayScroller
inline void ArrayScroller::ScrollLeft()
{ ScrollHor(eSD_PREV); }

// PC 00594A70 | PS2 ScrollRight__13ArrayScroller
inline void ArrayScroller::ScrollRight()
{ ScrollHor(eSD_NEXT); }

// PC 0x005739A5 | own original PS2 header scope
inline void ArrayScripts::SetGreyHash(unsigned int value)
{ greyHash=value; }

// PC 0x00573998 | own original PS2 header scope
inline void ArrayScripts::SetNormalHash(unsigned int value)
{ normHash=value; }

// PC 0x005739B2 | own original PS2 header scope
inline void ArrayScripts::SetHighlightHash(unsigned int value)
{ highHash=value; }

// PC 0x005739BA | own original PS2 header scope
inline void ArrayScripts::SetUnHighlightHash(unsigned int value)
{ unHighHash=value; }

// PC 005105E8 | PS2 _$_12ArrayScripts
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
