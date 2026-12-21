#include "../../../feng/FEList.h"
#include "../../../feng/FEString.h"
#include "../../../feng/FEPackage.h"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "feArrayScrollerMenu.hpp"

// PC 00573980 | PS2 __12ArrayScripts
ArrayScripts::ArrayScripts()
{
    normHash=FEHashUpper("INIT"); greyHash=FEHashUpper("GREY");
    highHash=FEHashUpper("HIGHLIGHT"); unHighHash=FEHashUpper("UNHIGHLIGHT");
}

// PC 00588100 | PS2 __9ArraySlotP8FEObject
ArraySlot::ArraySlot(FEObject* obj)
: FEngObject(obj), scripts(0) {}

// PC 00588120 | PS2 __14ImageArraySlotP7FEImage
ImageArraySlot::ImageArraySlot(FEImage* img)
: ArraySlot(img) {}

// PC 005881C0 | PS2 __10ArrayDatumUiUi
ArrayDatum::ArrayDatum(unsigned int hash, unsigned int desc)
: hash(hash), desc(desc), enabled(true), greyedOut(false), locked(false), checked(false) {}

// PC 005739D0 | PS2 Update__9ArraySlotP10ArrayDatumb
void ArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    if (!datum) { FEngSetInvisible(FEngObject); return; }
    FEngSetVisible(FEngObject);
    if (datum->IsGreyedOut() || !datum->IsEnabled()) {
        if (!FEngIsScriptSet(FEngObject,scripts->GetGreyHash()))
            FEngSetScript(FEngObject,scripts->GetGreyHash(),true);
    } else if (isSelected) {
        if (!FEngIsScriptSet(FEngObject,scripts->GetHighlightHash()))
            FEngSetScript(FEngObject,scripts->GetHighlightHash(),true);
    } else if (FEngIsScriptSet(FEngObject,scripts->GetHighlightHash())) {
        FEngSetScript(FEngObject,scripts->GetUnHighlightHash(),true);
    } else if (!FEngIsScriptSet(FEngObject,scripts->GetNormalHash())) {
        FEngSetScript(FEngObject,scripts->GetNormalHash(),true);
    }
}

// PC 00573AE0 | PS2 SetTexture__14ImageArraySlotUi
void ImageArraySlot::SetTexture(unsigned int tex_hash)
{ FEngSetTextureHash(static_cast<FEImage*>(GetFEngObject()),tex_hash); }

// PC 00573B00 | PS2 Update__14ImageArraySlotP10ArrayDatumb
void ImageArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (datum) FEngSetTextureHash(static_cast<FEImage*>(GetFEngObject()),datum->GetHash());
}

// PC 005881F0 | PS2 AddSlot__13ArrayScrollerP9ArraySlot
void ArrayScroller::AddSlot(ArraySlot* slot)
{ slot->SetScripts(&scripts); slots.AddTail(slot); }

// PC 00588220 | PS2 GetSlotAt__13ArrayScrolleri
ArraySlot* ArrayScroller::GetSlotAt(int index)
{
    if (index<slots.TraversebList(0)) return static_cast<ArraySlot*>(slots.GetNode(index));
    return 0;
}

// PC 00588250 | PS2 GetDatumAt__13ArrayScrolleri
ArrayDatum* ArrayScroller::GetDatumAt(int index)
{
    if (index<data.TraversebList(0)) return static_cast<ArrayDatum*>(data.GetNode(index));
    return 0;
}

// PC 00573BC0 | PS2 ForceSelectionOnScreen__13ArrayScrollerii
int ArrayScroller::ForceSelectionOnScreen(int new_datum, int start)
{
    const int w=width;
    const int h=height;
    int ret=start;
    if (new_datum<start) ret=(new_datum/w)*w;
    else if (new_datum>start+h*w) ret=(new_datum/w-h+1)*w;
    return ret;
}

// PC 005931B0 | PS2 RefreshHeader__13ArrayScroller
void ArrayScroller::RefreshHeader()
{
    for (int index=0; index<slots.TraversebList(0); ++index) {
        ArrayDatum* datum=GetDatumAt(startDatum+index);
        ArraySlot* slot=GetSlotAt(index);
        if (slot) slot->Update(datum,currentDatum==datum);
    }
    if (currentDatum) FEngSetLanguageHash(pkg_name,descLabel,currentDatum->GetDesc());
}

// PC 00593250 | PS2 SetSelection__13ArrayScrollerP10ArrayDatumi
void ArrayScroller::SetSelection(ArrayDatum* newDatum, int newStartDatum)
{
    if (newDatum->IsEnabled()) {
        startDatum=newStartDatum; currentDatum=newDatum;
        if (bSelectableArray) {
            int index=data.TraversebList(currentDatum)-1-startDatum;
            ArraySlot* slot=GetSlotAt(index);
            if (slot) FEngSetCurrentButton(pkg_name,slot->GetFEngObject()->NameHash);
        }
    }
}

// PC 00593410 | PS2 UpdateScrollbar__13ArrayScroller
void ArrayScroller::UpdateScrollbar()
{
    int rows=height;
    int rowWidth=width;
    int numRows=(data.TraversebList(0)-1)/rowWidth+1;
    int currentWidth=width;
    int startRow=startDatum/currentWidth+1;
    int selectedRow=(data.TraversebList(currentDatum)-1)/currentWidth+1;
    ScrollBar.Update(rows,numRows,startRow,selectedRow);
}

// PC 00593560 | PS2 SetInitialPosition__13ArrayScrolleri
void ArrayScroller::SetInitialPosition(int index)
{
    if (data.TraversebList(0)==0) UpdateScrollbar();
    if (index<data.TraversebList(0)) {
        int visible=height*width;
        int start=0;
        if (index>visible-1) {
            start=((index/width*width-visible+1)/width+1)*width;
            if (width==1) --start;
        }
        SetSelection(GetDatumAt(index),start); UpdateScrollbar();
    }
}

// PC 00593880 | PS2 ClearData__13ArrayScroller
void ArrayScroller::ClearData()
{ data.DeleteAllElements(); currentDatum=0; startDatum=0; }

// PC 0059BD30 | PS2 AddDatum__13ArrayScrollerP10ArrayDatum
void ArrayScroller::AddDatum(ArrayDatum* datum)
{
    data.AddTail(datum); if (!currentDatum) SetSelection(datum,0);
}

// PC 005938A0 | PS2 __17ArrayScrollerMenuP21ScreenConstructorDataiib
ArrayScrollerMenu::ArrayScrollerMenu(ScreenConstructorData* sd, int w, int h, bool selectable)
: MenuScreen(sd), ArrayScroller(sd->PackageFilename,w,h,selectable) {}

// PC 00593910 | PS2 RefreshHeader__17ArrayScrollerMenu
void ArrayScrollerMenu::RefreshHeader()
{ ArrayScroller::RefreshHeader(); }

// PC 005A5810 | PS2 NotificationMessage__13ArrayScrollerUiP8FEObjectUiUi
void ArrayScroller::NotificationMessage(unsigned int msg, FEObject* pObj, unsigned int param1, unsigned int param2)
{
    if (GetCurrentDatum()) GetCurrentDatum()->NotificationMessage(msg,pObj,param1,param2);
    switch (msg) {
    case 0x9120409Eu: ScrollHor(eSD_PREV); break;
    case 0xB5971BF1u: ScrollHor(eSD_NEXT); break;
    case 0x72619778u: ScrollVer(eSD_PREV); break;
    case 0x911C0A4Bu: ScrollVer(eSD_NEXT); break;
    case 0x9803F6E2u: UpdateMouse(); break;
    }
}

// PC 005A58B0 | PS2 NotificationMessage__17ArrayScrollerMenuUiP8FEObjectUiUi
void ArrayScrollerMenu::NotificationMessage(unsigned int msg, FEObject* object, unsigned int param1, unsigned int param2)
{ ArrayScroller::NotificationMessage(msg,object,param1,param2); }


ArrayScroller::ArrayScroller(const char* pkg_name,int w,int h,bool selectable)
: pcSelectionChanged(false), currentDatum(0), startDatum(0), pkg_name(pkg_name),
  ScrollBar(pkg_name,"scrollbar",true,true,false), bSelectableArray(selectable)
{
    bInClickToSelectMode=false; mouseDownMsg=0x0C407210u;
    width=w; height=h; descLabel=0;
    pScrollRegion=FEngFindObject(pkg_name,FEHashUpper("ARRAY_SCROLL_REGION"));
    pkg=cFEng::Get()->FindPackage(this->pkg_name);
}


#pragma optimize("s", on)
void ArrayScroller::ScrollHor(eScrollDir dir)
{
    if (data.CountElements()==0) return;
    ArrayDatum* new_datum=currentDatum;
    int current_num=GetCurrentDatumNum();
    int new_index=current_num;
    if (dir==eSD_PREV) {
        --new_index;
        if ((new_index+1)%width==0) new_index+=width;
        if (new_index>=data.CountElements()) new_index=data.CountElements()-1;
    } else if (dir==eSD_NEXT) {
        ++new_index;
        if (new_index%width==0) new_index-=width;
        if (new_index>=data.CountElements()) new_index-=new_index%width;
    }
    if (current_num<new_index && new_index<data.CountElements()) {
        for (int i=0;i<new_index-current_num;++i) new_datum=new_datum->GetNext();
    } else if (current_num>new_index && new_index>=0) {
        for (int i=0;i<current_num-new_index;++i) new_datum=static_cast<ArrayDatum*>(new_datum->Prev);
    }
    if (new_datum!=currentDatum) {
        SetSelection(new_datum,ForceSelectionOnScreen(new_index,startDatum));
        pcSelectionChanged=true;
    }
    RefreshHeader();
}
#pragma optimize("", on)


void ArrayScroller::ScrollVer(eScrollDir dir)
{
    if (data.CountElements()==0) return;
    ArrayDatum* new_datum=currentDatum;
    int new_index=GetCurrentDatumNum();
    int new_start=startDatum;
    if (dir==eSD_PREV) {
        new_index-=width;
        if (!bSelectableArray) {
            if (new_index>=(height-1)*width && new_index<height*width)
                new_index-=(height-1)*width;
            new_start-=width;
        } else if (new_index<new_start) new_start-=width;
        if (new_index>=0) {
            for (int i=0;i<GetCurrentDatumNum()-new_index;++i)
                new_datum=static_cast<ArrayDatum*>(new_datum->Prev);
        }
    } else if (dir==eSD_NEXT) {
        new_index+=width;
        if (!bSelectableArray) {
            if (new_index>=width && new_index<width*2) new_index+=(height-1)*width;
            new_start+=width;
        } else {
            if (new_index>=data.CountElements()) {
                int row_width=width, visible_height=height;
                int total=((data.CountElements()-1)/row_width+1)*visible_height;
                int current=(GetCurrentDatumNum()/row_width+1)*visible_height;
                if (total>current) new_index=data.CountElements()-1;
            }
            if (new_index>=slots.CountElements()+new_start) new_start+=width;
        }
        if (new_index<data.CountElements()) {
            for (int i=0;i<new_index-GetCurrentDatumNum();++i) new_datum=new_datum->GetNext();
        }
    }
    if (new_datum!=currentDatum) {
        SetSelection(new_datum,ForceSelectionOnScreen(new_index,new_start));
        UpdateScrollbar(); pcSelectionChanged=true;
    }
    RefreshHeader();
}

void ArrayScroller::UpdateMouse()
{
    float mouseX,mouseY;
    FEngGetMousePositionPC(mouseX,mouseY);
    for(int index=0;index<slots.CountElements();++index)
    {
        ArraySlot* slot=GetSlotAt(index);
        ArrayDatum* datum=GetDatumAt(startDatum+index);
        if(!datum) continue;
        FEObjectMouseState* state=pkg->GetMouseObjectState(slot->GetFEngObject());
        if(!state || !state->GetBit(1)) continue;
        if(!bInClickToSelectMode)
        {
            if(currentDatum!=datum) SetSelection(datum,startDatum);
            if(mouseDownMsg && pcFrontendMouse.GetPrimaryPressed())
                cFEng::Get()->QueueGameMessage(mouseDownMsg,pkg_name,255);
        }
        else if(pcFrontendMouse.GetPrimaryPressed())
        {
            if(currentDatum!=datum) SetSelection(datum,startDatum);
            else if(mouseDownMsg) cFEng::Get()->QueueGameMessage(mouseDownMsg,pkg_name,255);
        }
    }
    if(pScrollRegion)
    {
        FEngGetMousePositionPC(mouseX,mouseY);
        if(FEngTestForIntersection(mouseX,mouseY,pScrollRegion))
        {
            float wheel;
            FEngGetMouseWheelPC(wheel);
            if(wheel>0.0f)
            {
                ScrollVer(eSD_PREV);
                cFEng::Get()->QueuePackageMessage(0x00000704u,pkg_name,0);
            }
            else if(wheel<0.0f)
            {
                ScrollVer(eSD_NEXT);
                cFEng::Get()->QueuePackageMessage(0x00148CD7u,pkg_name,0);
            }
        }
    }
    ScrollBar.UpdateMouse();
    int direction=ScrollBar.pcScrollDirection;
    if(direction!=eSD_NONE)
    {
        if(direction==10000) direction=height;
        else if(direction==-10000) direction=-height;
        const eScrollDir step=direction>=0 ? eSD_NEXT:eSD_PREV;
        const int count=direction>=0 ? direction:-direction;
        for(int index=0;index<count;++index) ScrollVer(step);
    }
    UpdateScrollbar();
    RefreshHeader();
}


// PC-only override of the existing inherited sound slot, original00573C00.
eMenuSoundTriggers ArrayScrollerMenu::NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe)
{
    switch(message) {
    case 0x9120409Eu: case 0xB5971BF1u: case 0x911C0A4Bu: case 0x72619778u:
    case 0x480DF13Fu: case 0xB205316Cu: case 0x48122792u: case 0x4AC5E165u: {
        const bool changed=pcSelectionChanged;
        pcSelectionChanged=false;
        return changed ? maybe : static_cast<eMenuSoundTriggers>(-1);
    }
    default: return maybe;
    }
}
