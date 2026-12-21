#include "../../fenginterfaces/FEngInterface.hpp"
#pragma once
#include "../Common/feWidget.hpp"
#include "../../../../bware/inc/bList.hpp"
#include "../../../../bware/inc/bware.hpp"
// Original PS2 declarations; named PC payloads use the PC leading vptr.
class ScrollerDatumNode : public bTNode<ScrollerDatumNode> {
public:
    ScrollerDatumNode(const char*, unsigned int);
    virtual ~ScrollerDatumNode();
    char String[128]; unsigned int LanguageHash;
};
class ScrollerDatum : public bTNode<ScrollerDatum> {
public:
    ScrollerDatum(); ScrollerDatum(const char*, unsigned int);
    virtual ~ScrollerDatum();
    void AddData(const char*, unsigned int);
    char* GetTopDatumModeString();
    ScrollerDatumNode* Find(const char*); ScrollerDatumNode* Find(unsigned int);
    void Printf(); void Enable(); void Disable(); bool IsEnabled();
    bTList<ScrollerDatumNode> Strings;
private: bool bEnabled;
};
class ScrollerSlotNode : public bTNode<ScrollerSlotNode> {
public:
    ScrollerSlotNode(FEObject*); virtual ~ScrollerSlotNode();
    FEObject* String;
};
class ScrollerSlot : public bTNode<ScrollerSlot> {
public:
    ScrollerSlot(); ScrollerSlot(FEObject*); virtual ~ScrollerSlot();
    void AddData(FEObject*); void SetBacking(FEObject*);
    void Hide(); void Show(); void Highlight(); void UnHighlight();
    void Enable(); void Disable(); void SetScript(unsigned int);
    void FindSize(); void GetSize(bVector2&); void GetTopLeft(bVector2&);
    bool IsEnabled(); bool Find(FEObject*);
    bTList<ScrollerSlotNode> FEStrings;
    FEObject* pBacking; bVector2 vTopLeft, vSize; bool bEnabled;
};
// Native FEScrollBar size5C includes its real R23 temporary mouse word.
// Named PC fields following ScrollBar:
// vTopLeft +0x90, vSize +0x98, flags +0xA0..A4, mouseDownMsg +0xA8,
// bInClickToSelectMode +0xAC, pScrollRegion +0xB0.
class Scrollerina {
public:
    Scrollerina(const char*, const char*, const char*, bool, bool, bool, bool);
    virtual ~Scrollerina();
    ScrollerSlot* AddSlot(const char*, const char*); void AddSlot(ScrollerSlot*);
    ScrollerDatum* AddData(const char*); ScrollerDatum* AddData(unsigned int);
    void AddData(ScrollerDatum*); ScrollerDatum* FindDatum(const char*);
    ScrollerSlot* GetSelectedSlot(); ScrollerDatum* GetSelectedDatum();
    void SetSelected(ScrollerSlot*); void ScrollNext(); void ScrollPrev();
    void ScrollViewNext(); void ScrollViewPrev(); void PageUp(); void PageDown();
    void MoveNext(); void MovePrev(); bool Reset(bool); void Update(bool);
    void UnHighlightSelected(); void HighlightSelected();
    void Enable(ScrollerDatum*); void Disable(ScrollerDatum*); void DeleteScrollerData();
    ScrollerDatum* RemoveDatum(ScrollerDatum*); ScrollerDatum* RemoveDatum(const char*);
    ScrollerDatum* RemoveDatum(int); bool IsAtHead(); bool IsAtTail(); bool IsWrapped();
    void SetWrapped(bool); bool HasActiveSelection(); const char* GetActiveSelection();
    unsigned int GetSelectedNodeIndex();
    inline unsigned int GetSelectedDatumIndex() { return GetNodeIndex(GetSelectedDatum()); }
    unsigned int GetSelectedSlotIndex();
    void SetSelectedDatum(unsigned int); void SetSelectedDatum(ScrollerDatum*);
    unsigned int GetNumSlots(); unsigned int GetNumData();
    ScrollerDatum* GetFirstDatum(); ScrollerDatum* GetLastDatum(); ScrollerDatum* GetTopDatum();
    ScrollerSlot* GetFirstSlot(); ScrollerSlot* GetLastSlot(); ScrollerSlot* GetSlot(int);
    ScrollerDatum* FindDatumInSlot(ScrollerSlot*);
    FEScrollBar* GetScrollBarPointer(); void SetMouseDownMsg(unsigned int);
    void SetClickToSelectMode(bool);
    void SetScrollRegionPC(FEObject*);
    void UpdateMousePC(); // R25 provisional name for complete native005A5540.
protected:
    virtual void Print(); void DrawScrollBar(); bool Scroll(eScrollDir);
    bool ScrollWrapped(eScrollDir); bool ScrollView(int); bool MoveSelected(eScrollDir, bool);
    bool ScrollSelection(eScrollDir); void SyncViewToSelection(); void SetDisabledScripts();
    void UpdateSlotVisibility(); void CountListIndices(); void OrganizeForDataRemoval(ScrollerDatum*);
    unsigned int GetNodeIndex(ScrollerDatum*); unsigned int GetNodeIndex(ScrollerSlot*);
    void FindSize(); ScrollerSlot* FindSlot(FEObject*); ScrollerSlot* FindSlotWithDatum(ScrollerDatum*);
    const char* pParentPkg;
    bTList<ScrollerSlot> Slots; bTList<ScrollerDatum> Data;
    unsigned int iNumSlots, iNumData, iViewHeadDataIndex;
    ScrollerDatum *SelectedDatum, *TopDatum; ScrollerSlot* SelectedSlot;
    FEImage* pBacking; FEScrollBar ScrollBar;
    bVector2 vTopLeft, vSize;
    bool bHasScrollBar, bViewNeedsSync, bWrapped, bAlwaysShowBacking, bVertical;
    unsigned int mouseDownMsg; bool bInClickToSelectMode; FEObject* pScrollRegion;
};

// PC 00511040 | PS2 Highlight__12ScrollerSlot
inline void ScrollerSlot::Highlight()
{ SetScript(0x249DB7B7u); }

// PC 00511050 | PS2 UnHighlight__12ScrollerSlot
inline void ScrollerSlot::UnHighlight()
{ SetScript(0x7AB5521Au); }

// PC 00511070 | PS2 GetSelectedSlot__11Scrollerina
inline ScrollerSlot* Scrollerina::GetSelectedSlot()
{ return SelectedSlot; }

// PC 00511080 | PS2 GetSelectedDatum__11Scrollerina
inline ScrollerDatum* Scrollerina::GetSelectedDatum()
{ return SelectedDatum; }

// PC 00511090 | PS2 MoveNext__11Scrollerina
inline void Scrollerina::MoveNext()
{ MoveSelected(eSD_NEXT,true); }

// PC 005110A0 | PS2 MovePrev__11Scrollerina
inline void Scrollerina::MovePrev()
{ MoveSelected(eSD_PREV,true); }

// PC 005110B0 | PS2 UnHighlightSelected__11Scrollerina
inline void Scrollerina::UnHighlightSelected()
{ if (SelectedSlot) SelectedSlot->UnHighlight(); }

// PC 005110D0 | PS2 HighlightSelected__11Scrollerina
inline void Scrollerina::HighlightSelected()
{ if (SelectedSlot) SelectedSlot->Highlight(); }

// PC 005110F0 | PS2 GetSelectedNodeIndex__11Scrollerina
inline unsigned int Scrollerina::GetSelectedNodeIndex()
{ return GetNodeIndex(SelectedDatum); }

// PC 00511100 | PS2 GetSelectedSlotIndex__11Scrollerina
inline unsigned int Scrollerina::GetSelectedSlotIndex()
{ return GetNodeIndex(SelectedSlot); }

// PC 0051DE40 | PS2 IsAtHead__11Scrollerina
inline bool Scrollerina::IsAtHead()
{ return SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Next); }

// PC 0051DE70 | PS2 IsAtTail__11Scrollerina
inline bool Scrollerina::IsAtTail()
{ return SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Prev); }

// PC 0051DEA0 | PS2 GetFirstDatum__11Scrollerina
inline ScrollerDatum* Scrollerina::GetFirstDatum()
{ return static_cast<ScrollerDatum*>(Data.HeadNode.Next); }

// PC 0051DEB0 | PS2 GetLastDatum__11Scrollerina
inline ScrollerDatum* Scrollerina::GetLastDatum()
{ return static_cast<ScrollerDatum*>(Data.HeadNode.Prev); }

// PC 0051DEC0 | PS2 GetFirstSlot__11Scrollerina
inline ScrollerSlot* Scrollerina::GetFirstSlot()
{ return static_cast<ScrollerSlot*>(Slots.HeadNode.Next); }

// PC 0051DDE0 | PS2 _$_17ScrollerDatumNode
inline ScrollerDatumNode::~ScrollerDatumNode()
{}

// PC 0052C450 | PS2 _$_11Scrollerina
inline Scrollerina::~Scrollerina()
{}

// PC 0x00592732 | own original PS2 header scope
inline void ScrollerDatum::Enable()
{ bEnabled=true; }

// PC 0x0059263F | own original PS2 header scope
inline bool ScrollerDatum::IsEnabled()
{ return bEnabled; }

// PC 0x00592744 | own original PS2 header scope
inline void ScrollerSlot::Enable()
{ bEnabled=true; }

// PC 0x00592651 | own original PS2 header scope
inline void ScrollerSlot::Disable()
{ bEnabled=false; }

// PC 0x005929DC | own original PS2 header scope
inline bool ScrollerSlot::IsEnabled()
{ return bEnabled; }

// PC 0x00586E35 | own original PS2 header scope
inline void ScrollerSlot::GetTopLeft(bVector2& top_left)
{ top_left.x=vTopLeft.x; top_left.y=vTopLeft.y; }

// PC 0x00586E43 | own original PS2 header scope
inline void ScrollerSlot::GetSize(bVector2& size)
{ size.x=vSize.x; size.y=vSize.y; }

// PC 005A34C0 | PS2 ScrollViewNext__11Scrollerina
inline void Scrollerina::ScrollViewNext()
{ ScrollView(1); }

// PC 005A34D0 | PS2 ScrollViewPrev__11Scrollerina
inline void Scrollerina::ScrollViewPrev()
{ ScrollView(-1); }

// PC 0x005A57B5 | own original PS2 header scope
inline void ScrollerDatum::Disable()
{ bEnabled=false; }


inline unsigned int Scrollerina::GetNumSlots() { return iNumSlots; }


inline unsigned int Scrollerina::GetNumData() { return iNumData; }


inline ScrollerDatum* Scrollerina::GetTopDatum() { return TopDatum; }


inline ScrollerSlot* Scrollerina::GetLastSlot() { return static_cast<ScrollerSlot*>(Slots.HeadNode.Prev); }


inline FEScrollBar* Scrollerina::GetScrollBarPointer() { return &ScrollBar; }


inline bool Scrollerina::IsWrapped() { return bWrapped; }


inline void Scrollerina::SetSelectedDatum(ScrollerDatum* datum) { SetSelectedDatum(GetNodeIndex(datum)-1); }


inline void Scrollerina::SetMouseDownMsg(unsigned int msg) { mouseDownMsg=msg; }


inline void Scrollerina::SetClickToSelectMode(bool flag) { bInClickToSelectMode=flag; }


inline ScrollerSlot* Scrollerina::GetSlot(int ordinal_number) { return static_cast<ScrollerSlot*>(Slots.GetNode(ordinal_number)); }


inline ScrollerDatumNode::ScrollerDatumNode(const char* string,unsigned int hash) { FEngSNPrintf(String,128,string); LanguageHash=hash; }


inline ScrollerSlotNode::ScrollerSlotNode(FEObject* string) : String(string) {}


inline ScrollerDatum::ScrollerDatum() : Strings(),bEnabled(true) {}


inline ScrollerDatum::ScrollerDatum(const char* string,unsigned int hash) : Strings(),bEnabled(true) { AddData(string,hash); }


inline ScrollerSlot::ScrollerSlot() : FEStrings(),pBacking(0) { vSize.y=0.0f; vSize.x=0.0f; vTopLeft.y=0.0f; vTopLeft.x=0.0f; bEnabled=true; }


inline ScrollerDatum::~ScrollerDatum() {}


inline ScrollerSlot::~ScrollerSlot() {}


inline void ScrollerSlot::SetBacking(FEObject* backing) { pBacking=backing; }


inline ScrollerSlotNode::~ScrollerSlotNode() {}

// PC0051DCF0: original hash input is unused in this native body.
inline void ScrollerDatum::AddData(const char* string,unsigned int hash )
{ Strings.AddTail(::new ("feScrollerina.hpp",__LINE__) ScrollerDatumNode(string,0)); }

// Own original unallocated header definition; native full body0051DDF0.
inline void ScrollerSlot::AddData(FEObject* string)
{ FEStrings.AddTail(::new ("feScrollerina.hpp",__LINE__) ScrollerSlotNode(string)); }

inline char* ScrollerDatum::GetTopDatumModeString()
{
    return Strings.GetHead()->String;
}

inline void Scrollerina::DrawScrollBar()
{
    if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
}
