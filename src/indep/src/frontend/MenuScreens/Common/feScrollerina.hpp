#include "../../../Identifiers/MenuObjects.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#pragma once
#include "../Common/feWidget.hpp"
#include "../../../../bware/inc/bList.hpp"
#include "../../../../bware/inc/bware.hpp"
class ScrollerDatumNode : public bTNode<ScrollerDatumNode> {
public:
    ScrollerDatumNode(const char* label, unsigned int hash);
    virtual ~ScrollerDatumNode();
    char String[128]; unsigned int LanguageHash;
};
class ScrollerDatum : public bTNode<ScrollerDatum> {
public:
    ScrollerDatum(); ScrollerDatum(const char* label, unsigned int hash);
    virtual ~ScrollerDatum();
    void AddData(const char* text, unsigned int hash);
    char* GetTopDatumModeString();
    ScrollerDatumNode* Find(const char* name); ScrollerDatumNode* Find(unsigned int hash);
    void Printf(); void Enable(); void Disable(); bool IsEnabled();
    bTList<ScrollerDatumNode> Strings;
private: bool bEnabled;
};
class ScrollerSlotNode : public bTNode<ScrollerSlotNode> {
public:
    ScrollerSlotNode(FEObject* feObject); virtual ~ScrollerSlotNode();
    FEObject* String;
};
class ScrollerSlot : public bTNode<ScrollerSlot> {
public:
    ScrollerSlot(); ScrollerSlot(FEObject* feObject); virtual ~ScrollerSlot();
    void AddData(FEObject* text); void SetBacking(FEObject* backing);
    void Hide(); void Show(); void Highlight(); void UnHighlight();
    void Enable(); void Disable(); void SetScript(unsigned int script_hash);
    void FindSize(); void GetSize(bVector2& size); void GetTopLeft(bVector2& top_left);
    bool IsEnabled(); bool Find(FEObject* obj);
    bTList<ScrollerSlotNode> FEStrings;
    FEObject* pBacking; bVector2 vTopLeft, vSize; bool bEnabled;
};




class Scrollerina {
public:
    Scrollerina(const char* parent_pkg, const char* backing, const char* scrollbar, bool vert, bool resize, bool wrapped, bool alwaysShowBacking);
    virtual ~Scrollerina();
    ScrollerSlot* AddSlot(const char* string_name, const char* backing); void AddSlot(ScrollerSlot* slot);
    ScrollerDatum* AddData(const char* text); ScrollerDatum* AddData(unsigned int textHash);
    void AddData(ScrollerDatum* datum); ScrollerDatum* FindDatum(const char* to_find);
    ScrollerSlot* GetSelectedSlot(); ScrollerDatum* GetSelectedDatum();
    void SetSelected(ScrollerSlot* slot); void ScrollNext(); void ScrollPrev();
    void ScrollViewNext(); void ScrollViewPrev(); void PageUp(); void PageDown();
    void MoveNext(); void MovePrev(); bool Reset(bool update); void Update(bool print);
    void UnHighlightSelected(); void HighlightSelected();
    void Enable(ScrollerDatum* datum); void Disable(ScrollerDatum* datum); void DeleteScrollerData();
    ScrollerDatum* RemoveDatum(ScrollerDatum* scrollerDatum); ScrollerDatum* RemoveDatum(const char* datumIndex);
    ScrollerDatum* RemoveDatum(int datumIndex); bool IsAtHead(); bool IsAtTail(); bool IsWrapped();
    void SetWrapped(bool wrapped); bool HasActiveSelection(); const char* GetActiveSelection();
    unsigned int GetSelectedNodeIndex();
    inline unsigned int GetSelectedDatumIndex() { return GetNodeIndex(GetSelectedDatum()); }
    unsigned int GetSelectedSlotIndex();
    void SetSelectedDatum(unsigned int index); void SetSelectedDatum(ScrollerDatum* datum);
    unsigned int GetNumSlots(); unsigned int GetNumData();
    ScrollerDatum* GetFirstDatum(); ScrollerDatum* GetLastDatum(); ScrollerDatum* GetTopDatum();
    ScrollerSlot* GetFirstSlot(); ScrollerSlot* GetLastSlot(); ScrollerSlot* GetSlot(int ordinal_number);
    ScrollerDatum* FindDatumInSlot(ScrollerSlot* to_find);
    FEScrollBar* GetScrollBarPointer(); void SetMouseDownMsg(unsigned int msg);
    void SetClickToSelectMode(bool flag);
    void SetScrollRegionPC(FEObject* region);
    void UpdateMousePC();
protected:
    virtual void Print(); void DrawScrollBar(); bool Scroll(eScrollDir dir);
    bool ScrollWrapped(eScrollDir dir); bool ScrollView(int dir); bool MoveSelected(eScrollDir dir, bool bprint);
    bool ScrollSelection(eScrollDir dir); void SyncViewToSelection(); void SetDisabledScripts();
    void UpdateSlotVisibility(); void CountListIndices(); void OrganizeForDataRemoval(ScrollerDatum* to_remove);
    unsigned int GetNodeIndex(ScrollerDatum* target); unsigned int GetNodeIndex(ScrollerSlot* target);
    void FindSize(); ScrollerSlot* FindSlot(FEObject* to_find); ScrollerSlot* FindSlotWithDatum(ScrollerDatum* to_find);
    const char* pParentPkg;
    bTList<ScrollerSlot> Slots; bTList<ScrollerDatum> Data;
    unsigned int iNumSlots, iNumData, iViewHeadDataIndex;
    ScrollerDatum *SelectedDatum, *TopDatum; ScrollerSlot* SelectedSlot;
    FEImage* pBacking; FEScrollBar ScrollBar;
    bVector2 vTopLeft, vSize;
    bool bHasScrollBar, bViewNeedsSync, bWrapped, bAlwaysShowBacking, bVertical;
    unsigned int mouseDownMsg; bool bInClickToSelectMode; FEObject* pScrollRegion;
};


inline void ScrollerSlot::Highlight()
{ SetScript(FE_KEY_HIGHLIGHT); }


inline void ScrollerSlot::UnHighlight()
{ SetScript(FE_KEY_UNHIGHLIGHT); }


inline ScrollerSlot* Scrollerina::GetSelectedSlot()
{ return SelectedSlot; }


inline ScrollerDatum* Scrollerina::GetSelectedDatum()
{ return SelectedDatum; }


inline void Scrollerina::MoveNext()
{ MoveSelected(eSD_NEXT,true); }


inline void Scrollerina::MovePrev()
{ MoveSelected(eSD_PREV,true); }


inline void Scrollerina::UnHighlightSelected()
{ if (SelectedSlot) SelectedSlot->UnHighlight(); }


inline void Scrollerina::HighlightSelected()
{ if (SelectedSlot) SelectedSlot->Highlight(); }


inline unsigned int Scrollerina::GetSelectedNodeIndex()
{ return GetNodeIndex(SelectedDatum); }


inline unsigned int Scrollerina::GetSelectedSlotIndex()
{ return GetNodeIndex(SelectedSlot); }


inline bool Scrollerina::IsAtHead()
{ return SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Next); }


inline bool Scrollerina::IsAtTail()
{ return SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Prev); }


inline ScrollerDatum* Scrollerina::GetFirstDatum()
{ return static_cast<ScrollerDatum*>(Data.HeadNode.Next); }


inline ScrollerDatum* Scrollerina::GetLastDatum()
{ return static_cast<ScrollerDatum*>(Data.HeadNode.Prev); }


inline ScrollerSlot* Scrollerina::GetFirstSlot()
{ return static_cast<ScrollerSlot*>(Slots.HeadNode.Next); }


inline ScrollerDatumNode::~ScrollerDatumNode()
{}


inline Scrollerina::~Scrollerina()
{}


inline void ScrollerDatum::Enable()
{ bEnabled=true; }


inline bool ScrollerDatum::IsEnabled()
{ return bEnabled; }


inline void ScrollerSlot::Enable()
{ bEnabled=true; }


inline void ScrollerSlot::Disable()
{ bEnabled=false; }


inline bool ScrollerSlot::IsEnabled()
{ return bEnabled; }


inline void ScrollerSlot::GetTopLeft(bVector2& top_left)
{ top_left.x=vTopLeft.x; top_left.y=vTopLeft.y; }


inline void ScrollerSlot::GetSize(bVector2& size)
{ size.x=vSize.x; size.y=vSize.y; }


inline void Scrollerina::ScrollViewNext()
{ ScrollView(1); }


inline void Scrollerina::ScrollViewPrev()
{ ScrollView(-1); }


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


inline void ScrollerDatum::AddData(const char* string,unsigned int hash )
{ Strings.AddTail(::new ("feScrollerina.hpp",__LINE__) ScrollerDatumNode(string,0)); }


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
