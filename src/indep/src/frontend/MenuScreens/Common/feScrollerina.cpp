#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include <cmath>
#include "../../../feng/FEList.h"
#include "../../../feng/FEString.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "feScrollerina.hpp"

void ScrollerSlot::SetScript(unsigned int script_hash)
{
    for (ScrollerSlotNode* node=FEStrings.GetHead(); node!=FEStrings.EndOfList(); node=node->GetNext())
        if (node && node->String) FEngSetScript(node->String, script_hash, true);
    if (pBacking) FEngSetScript(pBacking, script_hash, true);
}

void ScrollerSlot::Show()
{
    if (!FEStrings.IsEmpty()) {
        for (ScrollerSlotNode* node=FEStrings.GetHead(); node!=FEStrings.EndOfList(); node=node->GetNext())
            FEngSetVisible(node->String);
        FEngSetVisible(pBacking);
    }
}

void ScrollerSlot::Hide()
{
    if (!FEStrings.IsEmpty()) {
        for (ScrollerSlotNode* node=FEStrings.GetHead(); node!=FEStrings.EndOfList(); node=node->GetNext())
            FEngSetInvisible(node->String);
        FEngSetInvisible(pBacking);
    }
}

void ScrollerSlot::FindSize()
{
    float top=0.0f, left=0.0f, right=0.0f, bottom=0.0f;
    if (pBacking) {
        { float y,x; FEngGetTopLeft(pBacking,x,y); top=y; }
        { float y,x; FEngGetTopLeft(pBacking,x,y); left=x; }
        { float x,y; FEngGetSize(pBacking,x,y); right=left+x; }
        { float x,y; FEngGetSize(pBacking,x,y); bottom=top+y; }
    }
    vTopLeft.x=left; vTopLeft.y=top;
    vSize.x=std::fabs(left-right); vSize.y=std::fabs(top-bottom);
}

void Scrollerina::AddData(ScrollerDatum* datum)
{
    Data.AddTail(datum); ++iNumData;
    if (!TopDatum) { TopDatum=Data.GetHead(); iViewHeadDataIndex=1; }
    if (!SelectedDatum) SelectedDatum=Data.GetHead();
}

void Scrollerina::AddSlot(ScrollerSlot* slot)
{
    Slots.AddTail(slot); ++iNumSlots;
    slot->FindSize(); FindSize();
    if (!SelectedSlot) SelectedSlot=Slots.GetHead();
}

void Scrollerina::CountListIndices()
{
    bool found=false; iViewHeadDataIndex=1; iNumSlots=0; iNumData=0;
    for (ScrollerSlot* slot=static_cast<ScrollerSlot*>(Slots.HeadNode.Next); slot!=Slots.EndOfList(); slot=slot->GetNext()) ++iNumSlots;
    for (ScrollerDatum* datum=Data.GetHead(); datum!=Data.EndOfList(); datum=datum->GetNext()) {
        ++iNumData;
        if (!found && datum!=TopDatum) ++iViewHeadDataIndex;
        else found=true;
    }
}

unsigned int Scrollerina::GetNodeIndex(ScrollerDatum* target)
{
    unsigned int index=1;
    for (ScrollerDatum* node=Data.GetHead(); node!=Data.EndOfList(); ++index,node=node->GetNext())
        if (target==node) return index;
    return 0;
}

unsigned int Scrollerina::GetNodeIndex(ScrollerSlot* target)
{
    unsigned int index=1;
    for (ScrollerSlot* node=Slots.GetHead(); node!=Slots.EndOfList(); node=node->GetNext(),++index)
        if (target==node) return index;
    return 0;
}

ScrollerDatum* Scrollerina::FindDatumInSlot(ScrollerSlot* to_find)
{
    if (Slots.IsEmpty()) return 0;
    if (Data.IsEmpty()) return 0;
    if (!to_find) return 0;
    ScrollerDatum* datum=TopDatum;
    for (ScrollerSlot* slot=Slots.GetHead(); slot!=Slots.EndOfList(); slot=slot->GetNext()) {
        if (slot==to_find) return datum;
        if (datum==Data.EndOfList()) break;
        datum=datum->GetNext();
    }
    return 0;
}

ScrollerSlot* Scrollerina::FindSlotWithDatum(ScrollerDatum* to_find)
{
    if (Slots.IsEmpty() || Data.IsEmpty() || !to_find) return 0;
    ScrollerDatum* datum=TopDatum;
    for (ScrollerSlot* slot=Slots.GetHead(); slot!=Slots.EndOfList(); slot=slot->GetNext()) {
        if (datum==to_find) return slot;
        if (datum==Data.EndOfList()) break;
        datum=datum->GetNext();
    }
    return 0;
}

void Scrollerina::SetDisabledScripts()
{
    ScrollerSlot* slot=Slots.GetHead();
    ScrollerDatum* datum=FindDatumInSlot(slot);
    for (; slot!=Slots.EndOfList(); slot=slot->GetNext(),datum=datum->GetNext()) {
        if (datum->IsEnabled()) { if (datum!=SelectedDatum) slot->Enable(); }
        else slot->Disable();
    }
}

void Scrollerina::Update(bool print)
{
    if (print) Print();
    if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
}

void Scrollerina::Enable(ScrollerDatum* datum)
{
    if (datum && !Slots.IsEmpty() && !Data.IsEmpty()) {
        datum->Enable();
        ScrollerSlot* slot=FindSlotWithDatum(datum);
        if (slot && slot!=SelectedSlot) slot->Enable();
    }
}

void Scrollerina::SetSelected(ScrollerSlot* slot)
{
    if (slot && slot->IsEnabled()) {
        ScrollerDatum* datum=FindDatumInSlot(slot);
        if (datum) {
            if (SelectedSlot) SelectedSlot->UnHighlight();
            SelectedSlot=slot; SelectedDatum=datum; slot->Highlight();
            Print();
            if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
            bViewNeedsSync=false;
        }
    }
}

Scrollerina::Scrollerina(const char* parent_pkg, const char* backing, const char* scrollbar, bool vert, bool resize, bool wrapped, bool alwaysShowBacking)
:
    pParentPkg(parent_pkg), Slots(), Data(), iNumSlots(0), iNumData(0), iViewHeadDataIndex(0),
    SelectedDatum(0), TopDatum(0), SelectedSlot(0), pBacking(0),
    ScrollBar(parent_pkg,scrollbar,vert,resize,false),
    vTopLeft(0.0f,0.0f), vSize(0.0f,0.0f),
    bHasScrollBar(true), bViewNeedsSync(false), bWrapped(wrapped),
    bAlwaysShowBacking(alwaysShowBacking), bVertical(vert), mouseDownMsg(FE_MSG_PAD_ACCEPT),
    bInClickToSelectMode(false), pScrollRegion(0)
{
    if (backing) {
        pBacking=FEngFindImage(parent_pkg,FEHashUpper(backing));
        FEngGetTopLeft(pBacking,vTopLeft.x,vTopLeft.y);
        FEngGetSize(pBacking,vSize.x,vSize.y);
    } else bHasScrollBar=false;
}

void Scrollerina::Print()
{
    ScrollerDatum* datum=TopDatum;
    for (ScrollerSlot* slot=Slots.GetHead(); slot!=Slots.EndOfList(); slot=slot->GetNext()) {
        if (datum && datum!=Data.EndOfList()) {
            ScrollerDatumNode* text=datum->Strings.GetHead();
            slot->Show();
            for (ScrollerSlotNode* object=slot->FEStrings.GetHead(); object!=slot->FEStrings.EndOfList(); object=object->GetNext()) {
                if (text->LanguageHash) FEngSetLanguageHash(static_cast<FEString*>(object->String),text->LanguageHash);
                else FEPrintf(static_cast<FEString*>(object->String),"%s",text->String);
                text=text->GetNext();
                if (text==datum->Strings.EndOfList() && object->GetNext()!=slot->FEStrings.EndOfList()) break;
            }
            datum=datum->GetNext();
        } else slot->Hide();
    }
}

#pragma optimize("s", on)
void Scrollerina::FindSize()
{
    if (pBacking) return;
    ScrollerSlot* slot=Slots.GetHead();
    bVector2 position,size;
    slot->GetTopLeft(position); slot->GetSize(size);
    float top=position.y, bottom=position.y+vSize.y;
    float left=position.x, right=position.x+vSize.x;
    for (; slot!=Slots.EndOfList(); slot=slot->GetNext()) {
        slot->GetTopLeft(position); slot->GetSize(size);
        top=top<position.y ? top : position.y;
        bottom=bottom>position.y+size.y ? bottom : position.y+size.y;
        left=left<position.x ? left : position.x;
        right=right>position.x+size.x ? right : position.x+size.x;
    }
    if (pScrollRegion) {
        FEngGetTopLeft(pScrollRegion,position.x,position.y);
        FEngGetSize(pScrollRegion,size.x,size.y);
        top=top<position.y ? top : position.y;
        bottom=bottom>position.y+size.y ? bottom : position.y+size.y;
        left=left<position.x ? left : position.x;
        right=right>position.x+size.x ? right : position.x+size.x;
    }
    vTopLeft.x=left; vTopLeft.y=top;
    vSize.x=std::fabs(right-left); vSize.y=std::fabs(bottom-top);
}
#pragma optimize("", on)

bool Scrollerina::Reset(bool update)
{
    if (!Slots.IsEmpty()) {
        SelectedSlot=Slots.GetHead(); SelectedDatum=Data.GetHead(); TopDatum=SelectedDatum;
        if (update) {
            Print();
            if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
        }
        return true;
    }
    return false;
}

void Scrollerina::PageUp()
{
    for (ScrollerSlot* slot=Slots.GetHead(); slot!=Slots.EndOfList(); slot=slot->GetNext()) ScrollView(-1);
}

void Scrollerina::PageDown()
{
    for (ScrollerSlot* slot=Slots.GetHead(); slot!=Slots.EndOfList(); slot=slot->GetNext()) ScrollView(1);
}

void Scrollerina::SyncViewToSelection()
{
    if (Data.IsEmpty() || Slots.IsEmpty() || iNumData<=iNumSlots) return;
    unsigned int last_top=iNumData-iNumSlots;
    if (GetNodeIndex(SelectedDatum)<=last_top+1) {
        TopDatum=SelectedDatum; SelectedSlot=Slots.GetHead();
    } else {
        TopDatum=static_cast<ScrollerDatum*>(Data.GetNode(last_top));
        SelectedSlot=FindSlotWithDatum(SelectedDatum);
    }
    bViewNeedsSync=false; SetDisabledScripts();
    if (SelectedSlot) SelectedSlot->Highlight();
    CountListIndices();
}

bool Scrollerina::ScrollSelection(eScrollDir dir)
{
    ScrollerSlot* slot=SelectedSlot;
    if (dir==eSD_NEXT) {
        ScrollerSlot* last=static_cast<ScrollerSlot*>(Slots.HeadNode.Prev);
        if (slot==last) return false;
        ScrollerDatum* datum=FindDatumInSlot(slot);
        do { slot=slot->GetNext(); datum=datum->GetNext(); }
        while (slot && slot!=last && !datum->IsEnabled());
    } else if (dir==eSD_PREV) {
        ScrollerSlot* first=Slots.GetHead();
        if (slot==first) return false;
        ScrollerDatum* datum=FindDatumInSlot(slot);
        do { slot=static_cast<ScrollerSlot*>(slot->Prev); datum=static_cast<ScrollerDatum*>(datum->Prev); }
        while (slot && slot!=first && !datum->IsEnabled());
    }
    if (slot==SelectedSlot) return false;
    SelectedSlot->UnHighlight(); SelectedSlot=slot; slot->Highlight();
    return true;
}

bool Scrollerina::Scroll(eScrollDir dir)
{
    bool changed=false;
    if (Slots.IsEmpty() || Data.IsEmpty()) return false;
    if (bViewNeedsSync) SyncViewToSelection();
    else {
        unsigned int index=iViewHeadDataIndex;
        ScrollerDatum* selected=SelectedDatum; ScrollerDatum* top=TopDatum;
        if (dir==eSD_NEXT) {
            ScrollerDatum* last=static_cast<ScrollerDatum*>(Data.HeadNode.Prev);
            do {
                if (selected==last) return false;
                selected=selected->GetNext();
                if (GetNodeIndex(selected)>=iNumSlots+index) { ++index; top=top->GetNext(); }
            } while (!selected->IsEnabled());
        } else if (dir==eSD_PREV) {
            ScrollerDatum* first=Data.GetHead();
            do {
                if (selected==first) return false;
                selected=static_cast<ScrollerDatum*>(selected->Prev);
                if (selected==static_cast<ScrollerDatum*>(top->Prev)) { --index; top=selected; }
            } while (!selected->IsEnabled());
        }
        if (selected!=SelectedDatum) {
            iViewHeadDataIndex=index; SelectedDatum=selected; TopDatum=top;
            ScrollSelection(dir); SetDisabledScripts(); changed=true;
        }
    }
    Print();
    if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
    return changed;
}

bool Scrollerina::ScrollWrapped(eScrollDir dir)
{
    bool changed=false;
    if (Slots.IsEmpty() || Data.IsEmpty()) return false;
    if (bViewNeedsSync) SyncViewToSelection();
    else {
        ScrollerDatum* selected=SelectedDatum; ScrollerDatum* top=TopDatum;
        unsigned int index=iViewHeadDataIndex;
        if (dir==eSD_NEXT) {
            do {
                if (selected==static_cast<ScrollerDatum*>(Data.HeadNode.Prev)) {
                    selected=Data.GetHead(); index=1; top=selected;
                } else {
                    selected=selected->GetNext();
                    if (GetNodeIndex(selected)>=iNumSlots+index) { ++index; top=top->GetNext(); }
                }
            } while (!selected->IsEnabled());
        } else if (dir==eSD_PREV) {
            do {
                if (selected==Data.GetHead()) {
                    selected=static_cast<ScrollerDatum*>(Data.HeadNode.Prev);
                    index=iNumData-iNumSlots+1; top=selected;
                } else {
                    selected=static_cast<ScrollerDatum*>(selected->Prev);
                    if (selected==static_cast<ScrollerDatum*>(top->Prev)) { --index; top=selected; }
                }
            } while (!selected->IsEnabled());
        }
        if (selected!=SelectedDatum) {
            SelectedDatum=selected; iViewHeadDataIndex=index; TopDatum=top;
            ScrollSelection(dir); SetDisabledScripts(); changed=true;
        }
    }
    Print();
    if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
    return changed;
}

bool Scrollerina::ScrollView(int dir)
{
    if (Slots.IsEmpty() || Data.IsEmpty() || iNumData<=iNumSlots) return false;
    ScrollerDatum* old_top=TopDatum; ScrollerSlot* selected=SelectedSlot;
    if (dir>=1) {
        const unsigned int maximum=iNumData-iNumSlots;
        while (dir>=1 && iViewHeadDataIndex<=maximum) {
            if (selected) selected=selected!=Slots.GetHead() ? static_cast<ScrollerSlot*>(selected->Prev) : 0;
            TopDatum=TopDatum->GetNext(); ++iViewHeadDataIndex; --dir;
        }
    }
    while (dir<=-1 && TopDatum!=Data.GetHead()) {
        if (selected) {
            SelectedSlot->UnHighlight();
            selected=selected!=static_cast<ScrollerSlot*>(Slots.HeadNode.Prev) ? selected->GetNext() : 0;
        }
        TopDatum=static_cast<ScrollerDatum*>(TopDatum->Prev); --iViewHeadDataIndex; ++dir;
    }
    if (selected!=SelectedSlot) {
        SelectedSlot->UnHighlight(); SelectedSlot=selected;
        if (selected) selected->Highlight();
    }
    if (old_top==TopDatum) return false;
    unsigned int index=GetNodeIndex(SelectedDatum);
    if (index>=iViewHeadDataIndex && index<iViewHeadDataIndex+iNumSlots) {
        bViewNeedsSync=false;
        if (!SelectedSlot) { SelectedSlot=FindSlotWithDatum(SelectedDatum); HighlightSelected(); }
    } else {
        bViewNeedsSync=true;
        FEngSetScript(pParentPkg,FE_KEY_SCROLLER_PARENT_ITEM,FE_KEY_HIDE,true);
    }
    SetDisabledScripts(); Print();
    if (bHasScrollBar) ScrollBar.Update(iNumSlots,iNumData,iViewHeadDataIndex,GetNodeIndex(SelectedDatum));
    return true;
}

void Scrollerina::Disable(ScrollerDatum* datum)
{
    if (!datum || Slots.IsEmpty() || Data.IsEmpty()) return;
    datum->Disable();
    ScrollerSlot* slot=FindSlotWithDatum(datum);
    if (!slot) return;
    if (datum==SelectedDatum) {
        if (Scroll(eSD_NEXT)) {
            if (slot==static_cast<ScrollerSlot*>(Slots.HeadNode.Prev)) return;
        } else if (Scroll(eSD_PREV)) {
            if (slot==Slots.GetHead()) return;
        } else return;
    }
    slot->Disable();
}

void Scrollerina::ScrollNext()
{
    if (bWrapped) {
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0)); ScrollWrapped(eSD_NEXT);
    } else {
        ScrollerDatum* current=SelectedDatum;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(current==static_cast<ScrollerDatum*>(Data.HeadNode.Prev) ? 7 : 0));
        Scroll(eSD_NEXT);
    }
}

void Scrollerina::ScrollPrev()
{
    if (bWrapped) {
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0)); ScrollWrapped(eSD_PREV);
    } else {
        ScrollerDatum* current=SelectedDatum;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(current==static_cast<ScrollerDatum*>(Data.HeadNode.Next) ? 7 : 0));
        Scroll(eSD_PREV);
    }
}

bool Scrollerina::MoveSelected(eScrollDir dir, bool bprint)
{
    if (Slots.IsEmpty() || Data.IsEmpty()) return false;
    if (bViewNeedsSync) { SyncViewToSelection(); Update(bprint); return false; }
    if (dir==eSD_NEXT) {
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Prev) ? 7 : 0));
        if (SelectedDatum==static_cast<ScrollerDatum*>(Data.HeadNode.Prev)) return false;
        ScrollerDatum* next=SelectedDatum->GetNext();
        SelectedDatum->Remove();
        bNode* listNode=SelectedDatum; bNode* previous=next; bNode* following=previous->Next;
        previous->Next=listNode; following->Prev=listNode; listNode->Prev=previous; listNode->Next=following;
        ScrollerDatum* top=TopDatum;
        if (top==SelectedDatum) TopDatum=static_cast<ScrollerDatum*>(SelectedDatum->Prev);
        else {
            unsigned int index=iViewHeadDataIndex;
            if (GetNodeIndex(SelectedDatum)>=iNumSlots+index) {
                iViewHeadDataIndex=index+1; TopDatum=top->GetNext();
            }
        }
    } else if (dir==eSD_PREV) {
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(SelectedDatum==Data.GetHead() ? 7 : 0));
        if (SelectedDatum==Data.GetHead()) return false;
        ScrollerDatum* previous=static_cast<ScrollerDatum*>(SelectedDatum->Prev);
        SelectedDatum->Remove(); SelectedDatum->AddBefore(previous);
        if (TopDatum==SelectedDatum) { --iViewHeadDataIndex; TopDatum=SelectedDatum; }
        else if (static_cast<ScrollerDatum*>(TopDatum->Prev)==SelectedDatum) TopDatum=SelectedDatum;
    }
    ScrollSelection(dir); Update(bprint); return true;
}

void Scrollerina::SetSelectedDatum(unsigned int index)
{
    if (!Slots.IsEmpty()) {
        SelectedSlot=Slots.GetHead();
        SelectedDatum=Data.GetHead();
        TopDatum=SelectedDatum;
    }
    for (unsigned int i=0; i<index; ++i) {
        if (bWrapped) {
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0));
            ScrollWrapped(eSD_NEXT);
        } else {
            ScrollerDatum* current=SelectedDatum;
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(
                current==static_cast<ScrollerDatum*>(Data.HeadNode.Prev) ? 7 : 0));
            Scroll(eSD_NEXT);
        }
    }
}
void Scrollerina::UpdateMousePC()
{
    float mouse_x,mouse_y;
    FEngGetMousePositionPC(mouse_x,mouse_y);
    if (FEngTestForIntersection(mouse_x,mouse_y,vTopLeft,vSize))
    {
        float wheel;
        FEngGetMouseWheelPC(wheel);
        if (wheel>0.0f)
        {
            ScrollView(-1);
            cFEng::Get()->QueuePackageMessage(FE_KEY_UP,pParentPkg,0);
        }
        else if (wheel<0.0f)
        {
            ScrollView(1);
            cFEng::Get()->QueuePackageMessage(FE_KEY_DOWN,pParentPkg,0);
        }
        if (!Data.IsEmpty())
        {
            ScrollerDatum* datum=TopDatum;
            ScrollerSlot* selected=SelectedSlot;
            for (ScrollerSlot* slot=Slots.GetHead();
                 slot!=Slots.EndOfList() && datum!=Data.EndOfList();
                 datum=datum->GetNext(),slot=slot->GetNext())
            {
                if (!datum->IsEnabled()) continue;
                bVector2 top_left,size;
                slot->GetTopLeft(top_left);
                slot->GetSize(size);
                if (!FEngTestForIntersection(mouse_x,mouse_y,top_left,size)) continue;
                if (!bInClickToSelectMode)
                {
                    if (selected!=slot) SetSelected(slot);
                    unsigned int message=mouseDownMsg;
                    if (message && pcFrontendMouse.GetPrimaryPressed())
                        cFEng::Get()->QueueGameMessage(message,pParentPkg,255);
                }
                else if (pcFrontendMouse.GetPrimaryPressed())
                {
                    if (selected!=slot) SetSelected(slot);
                    else
                    {
                        unsigned int message=mouseDownMsg;
                        if (message) cFEng::Get()->QueueGameMessage(message,pParentPkg,255);
                    }
                }
                break;
            }
        }
    }
    ScrollBar.UpdateMouse();
    int direction=ScrollBar.pcScrollDirection;
    if (direction!=eSD_NONE)
    {
        if (direction==eSD_PAGE_NEXT) PageDown();
        else if (direction==eSD_PAGE_PREV) PageUp();
        else ScrollView(direction);
    }
    else DrawScrollBar();
}

void Scrollerina::SetScrollRegionPC(FEObject* region)
{
    pScrollRegion=region;
    FindSize();
}

void Scrollerina::DeleteScrollerData()
{
    while(!Data.IsEmpty()) {
        ScrollerDatum* datum=static_cast<ScrollerDatum*>(Data.RemoveHead());
        delete datum;
    }
    SelectedDatum=0;
    TopDatum=0;
    iNumData=0;
}

ScrollerDatumNode* ScrollerDatum::Find(const char* name)
{
    for (ScrollerDatumNode* node = Strings.GetHead(); node != Strings.EndOfList(); node = node->GetNext())
        if (!bStrICmp(node->String, name))
            return node;
    return 0;
}

ScrollerDatum* Scrollerina::FindDatum(const char* to_find)
{
    for (ScrollerDatum* datum = Data.GetHead(); datum != Data.EndOfList(); datum = datum->GetNext())
        if (datum->Find(to_find))
            return datum;
    return 0;
}

const char* Scrollerina::GetActiveSelection()
{
    if (Data.IsEmpty() || !SelectedDatum)
        return 0;
    return SelectedDatum->Strings.GetHead()->String;
}
