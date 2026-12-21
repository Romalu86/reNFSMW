#include "../../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../../bware/inc/bware.hpp"
#include "../../../misc/Timer.hpp"
#include "../../../feng/FEList.h"
#include "../../../feng/FEString.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FEIconScrollerMenu.hpp"
#include "../../FEPackageData.hpp"

// Original file-static symbols 00F9C0F8/00F9C104; PC pointers 008F50FC/008F5100.
#pragma data_seg(push, ".data$531")
static const char* gTUTORIAL_MOVIE_DRAG="drag_tutorial";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$532")
static const char* gTUTORIAL_MOVIE_SPEEDTRAP="speedtrap_tutorial";
#pragma data_seg(pop)

// PC 00586FA0 | PS2 __10IconOptionUiUiUi
IconOption::IconOption(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash)
:
    Item(tex_hash), FEngObject(0), XPos(0.0f), YPos(0.0f), IsGreyOut(false), IsFlashable(true),
    NameHash(name_hash), DescHash(desc_hash), fScaleToPcnt(1.0f), fScaleStartSecs(1.0f),
    fScaleDurSecs(1.0f), fScaleAtStart(1.0f), bAnimComplete(true), bReactImmediately(false),
    bIsTutorialAvailable(false), pTutorialMovieName(0)
{
    if (tex_hash==0xAAAB31E9u) SetTutorialMovieName(gTUTORIAL_MOVIE_DRAG);
    else if (tex_hash==0x66C9A7B6u) SetTutorialMovieName(gTUTORIAL_MOVIE_SPEEDTRAP);
}

// PC 00573270 | PS2 SetFEngObject__10IconOptionP8FEObject
void IconOption::SetFEngObject(FEObject* obj)
{
    if (obj) {
        FEngObject=obj; FEngGetSize(obj,OrigWidth,OrigHeight);
        OriginalColor=static_cast<unsigned int>(FEngGetObjectColor(obj));
    }
}

// PC 005732B0 | PS2 StartScale__10IconOptionff
void IconOption::StartScale(float scale_to, float duration)
{
    fScaleToPcnt=scale_to; fScaleDurSecs=duration;
    fScaleStartSecs=RealTimer.GetSeconds();
    bAnimComplete=false;
}

// PC 00592AE0 | PS2 __9IconPanelPCcT1T1T1b
IconPanel::IconPanel(const char* pkg_name, const char* master, const char* fe_button, const char* scroll_region, bool wrap)
:
    Options(),pCurrentNode(0),pMaster(0),pPackageName(pkg_name),pButtonName(fe_button),
    fIconSpacing(10.0f),iIndexToAdd(1),bWrap(wrap),bHorizontal(true),bJustScrolled(true),bReactToInput(true)
{
    pMaster=FEngFindObject(pPackageName,FEHash(master));
    pScrollRegion=FEngFindObject(pPackageName,FEHash(scroll_region));
}

// PC 00587030 | PS2 AddOption__9IconPanelP10IconOption
FEImage* IconPanel::AddOption(IconOption* option)
{
    char sztemp2[32],sztemp[32];
    bStrCat(sztemp2,pButtonName,"%d"); FEngSNPrintf(sztemp,32,sztemp2,iIndexToAdd);
    const char* pkg_name=pPackageName;
    FEImage* obj=FEngFindImage(pkg_name,FEHashUpper(sztemp));
    if (!obj) return 0;
    ++iIndexToAdd; if (!option) return 0;
    option->SetFEngObject(obj); Options.AddTail(option);
    if (!pCurrentNode) {
        pCurrentNode=Options.GetHead(); FEngSetCurrentButton(pPackageName,pCurrentNode->FEngObject->NameHash);
    }
    return obj;
}

// PC 005732F0 | PS2 Act__9IconPanelUiP8FEObjectUiUi
void IconPanel::Act(unsigned int data, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (pCurrentNode && obj==pCurrentNode->FEngObject) pCurrentNode->React(pPackageName,data,obj,param1,param2);
}

// PC 005870F0 | PS2 GetOption__9IconPaneli
IconOption* IconPanel::GetOption(int to_find)
{
    if (to_find<1) return 0;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (to_find==index) return option;
    return 0;
}

// PC 00587140 | PS2 GetOptionIndex__9IconPanelP10IconOption
int IconPanel::GetOptionIndex(IconOption* to_find)
{
    if (!to_find) return -1;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (option==to_find) return index;
    return -1;
}

// PC 00573330 | PS2 SetSelection__9IconPanelP10IconOption
bool IconPanel::SetSelection(IconOption* option)
{
    if (!option->IsGreyOut) {
        pCurrentNode->StartScale(0.614f,0.2f); pCurrentNode=option;
        FEngSetCurrentButton(pPackageName,pCurrentNode->FEngObject->NameHash);
        pCurrentNode->StartScale(0.95f,0.2f); return true;
    }
    return false;
}

// PC 00592B90 | PS2 AnimateList__9IconPanel
void IconPanel::AnimateList()
{ float width=0.0f,height=0.0f; AnimateSelected(width,height); }

// PC 0059B870 | PS2 Update__9IconPanel
void IconPanel::Update()
{ float width=0.0f,height=0.0f; AnimateSelected(width,height); }

// PC 00587980 | PS2 GetOptionIndex__12IconScrollerP10IconOption
int IconScroller::GetOptionIndex(IconOption* to_find)
{
    if (!to_find) return -1;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (option==to_find) return index-iNumBookEnds/2;
    return -1;
}

// PC 005878C0 | PS2 SetSelection__12IconScrollerP10IconOption
bool IconScroller::SetSelection(IconOption* option)
{
    int index=GetOptionIndex(option);
    if (index<0 || index>=iIndexToAdd) return false;
    for (IconOption* node=Options.GetHead(); node!=Options.EndOfList(); node=node->GetNext())
        FEngSetButtonState(pPackageName,node->FEngObject->NameHash,false);
    if (option->IsGreyOut) return false;
    pCurrentNode=option; FEngSetButtonState(pPackageName,pCurrentNode->FEngObject->NameHash,true);
    FEngSetCurrentButton(pPackageName,pCurrentNode->FEngObject->NameHash);
    iCurSelectedIndex=GetOptionIndex(option); return true;
}

// PC 00592E70 | PS2 RemoveAll__12IconScroller
void IconScroller::RemoveAll()
{
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        FEngSetSize(option->FEngObject,option->OrigWidth,option->OrigHeight);
        FEngSetTopLeft(option->FEngObject,696969.0f,696969.0f);
    }
    Options.DeleteAllElements(); iIndexToAdd=1; fCurrentAddPos=0.0f;
}

// PC 00587390 | PS2 Scroll__9IconPanel10eScrollDir
void IconPanel::Scroll(eScrollDir dir)
{
    if (Options.TraversebList(0)==0) return;
    IconOption* option=pCurrentNode;
    if (dir==eSD_PREV) {
        IconOption* first=Options.GetHead();
        if (option!=first) do { option=static_cast<IconOption*>(option->Prev); } while (option->IsGreyOut && option!=first);
    } else if (dir==eSD_NEXT) {
        IconOption* last=static_cast<IconOption*>(Options.HeadNode.Prev);
        if (option!=last) do { option=option->GetNext(); } while (option->IsGreyOut && option!=last);
    }
    if (!option->IsGreyOut && option!=pCurrentNode) { SetSelection(option); bJustScrolled=true; }
}

// PC 00587450 | PS2 ScrollWrapped__9IconPanel10eScrollDir
void IconPanel::ScrollWrapped(eScrollDir dir)
{
    if (Options.TraversebList(0)==0) return;
    IconOption* option=pCurrentNode;
    if (dir==eSD_PREV) {
        IconOption* first=Options.GetHead();
        do { option=option==first ? static_cast<IconOption*>(Options.HeadNode.Prev) : static_cast<IconOption*>(option->Prev); } while (option->IsGreyOut);
    } else if (dir==eSD_NEXT) {
        IconOption* last=static_cast<IconOption*>(Options.HeadNode.Prev);
        do { option=option==last ? Options.GetHead() : option->GetNext(); } while (option->IsGreyOut);
    }
    if (!option->IsGreyOut && option!=pCurrentNode) { SetSelection(option); bJustScrolled=true; }
}

// PC 005879F0 | PS2 Scroll__12IconScroller10eScrollDir
void IconScroller::Scroll(eScrollDir dir)
{
    if (Options.TraversebList(0)-iNumBookEnds<1) return;
    IconOption* option=pCurrentNode;
    if (dir==eSD_PREV) {
        IconOption* first=HeadBookEnd->GetNext();
        if (option!=first) do { option=static_cast<IconOption*>(option->Prev); } while (option->IsGreyOut && option!=first);
    } else if (dir==eSD_NEXT) {
        IconOption* last=static_cast<IconOption*>(TailBookEnd->Prev);
        if (option!=last) do { option=option->GetNext(); } while (option->IsGreyOut && option!=last);
    }
    if (!option->IsGreyOut && option!=pCurrentNode) { SetSelection(option); bJustScrolled=true; }
}

// PC 00587AB0 | PS2 ScrollWrapped__12IconScroller10eScrollDir
void IconScroller::ScrollWrapped(eScrollDir dir)
{
    if (Options.TraversebList(0)-iNumBookEnds<1) return;
    IconOption* option=pCurrentNode;
    if (dir==eSD_PREV) {
        IconOption* first=HeadBookEnd->GetNext();
        do { option=option==first ? static_cast<IconOption*>(TailBookEnd->Prev) : static_cast<IconOption*>(option->Prev); } while (option->IsGreyOut);
    } else if (dir==eSD_NEXT) {
        IconOption* last=static_cast<IconOption*>(TailBookEnd->Prev);
        do { option=option==last ? HeadBookEnd->GetNext() : option->GetNext(); } while (option->IsGreyOut);
    }
    if (!option->IsGreyOut && option!=pCurrentNode) { SetSelection(option); bJustScrolled=true; }
}

// PC 0059B8A0 | PS2 __12IconScrollerPCcT1T1T1f
IconScroller::IconScroller(const char* pkg_name, const char* master, const char* fe_button, const char* scroll_region, float width)
:
    IconPanel(pkg_name,master,fe_button,scroll_region,false),HeadBookEnd(0),TailBookEnd(0),
    ScrollBar(pkg_name,"ScrollBar",false,false,true),AnimateCubic(1,1.0f),AlignmentToSelected(eSA_MIDDLE),
    iNumBookEnds(4),iCurSelectedIndex(1),fWidth(width),fHeight(0.0f),fXCenter(0.0f),fYCenter(0.0f),
    fCurrentAddPos(0.0f),fCurFadeTime(0.0f),fMaxFadeTime(9.0f),bAllowColorAnim(true),bFadingIn(false),
    bFadingOut(false),bInitialized(false),bDelayUpdate(false),IdleColor(0xFFFFFFFFu),FadeColor(0x00FFFFFFu)
{
    fIconSpacing=-5.0f;
    FEObject* object=FEngFindObject(pkg_name,FEHashUpper(master));
    if (object) { FEngGetCenter(object,fXCenter,fYCenter); FEngSetInvisible(object); }
    AddInitialBookEnds(); AnimateCubic.SetFlags(0); AnimateCubic.SetDuration(0.2f);
}

// PC 0059BC40 | PS2 __16IconScrollerMenuP21ScreenConstructorData
IconScrollerMenu::IconScrollerMenu(ScreenConstructorData* sd)
:
    MenuScreen(sd),Options(GetPackageName(),"OPTION_MASTER","option_","ICON_SCROLL_REGION",350.0f),
    bWasLeftMouseDown(false),bFadeInIconsImmediately(true),pOptionName(0),pOptionNameShadow(0),
    pOptionDesc(0),PrevButtonMessage(0),PrevButtonObj(0),PrevParam1(0),PrevParam2(0)
{
    pOptionName=FEngFindString(GetPackageName(),0x5E7B09C9u);
    pOptionNameShadow=FEngFindString(GetPackageName(),0x0DFB7A2Eu);
    pOptionDesc=FEngFindString(GetPackageName(),0);
    mPlaySound=false;
}

// PC 00573810 | PS2 NotifySoundMessage__16IconScrollerMenuUi18eMenuSoundTriggers
eMenuSoundTriggers IconScrollerMenu::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    if ((msg==0x48122792u || msg==0x4AC5E165u) && !Options.JustScrolled()) return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

// PC 00573840 | PS2 StorePrevNotification__16IconScrollerMenuUiP8FEObjectUiUi
void IconScrollerMenu::StorePrevNotification(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{ PrevButtonMessage=msg; PrevButtonObj=obj; PrevParam1=param1; PrevParam2=param2; }

// PC 00573870 | PS2 RefreshHeader__16IconScrollerMenu
void IconScrollerMenu::RefreshHeader()
{
    FEngSetLanguageHash(pOptionName,Options.GetCurrentName());
    FEngSetLanguageHash(pOptionNameShadow,Options.GetCurrentName());
    FEngSetLanguageHash(pOptionDesc,Options.GetCurrentDesc());
    if (Options.AtHead()) cFEng::Get()->QueuePackageMessage(0xD7118934u,GetPackageName(),0);
    if (Options.AtTail()) cFEng::Get()->QueuePackageMessage(0xB9B17747u,GetPackageName(),0);
    if (Options.GetCurrentOption()->IsTutorialAvailable())
        FEngSetScript(GetPackageName(),0x9C7D33FFu,0x001CA7C0u,true);
    else
        FEngSetScript(GetPackageName(),0x9C7D33FFu,0x0016A259u,true);
}

// PC 00573960 | PS2 AddOption__16IconScrollerMenuP10IconOption
void IconScrollerMenu::AddOption(IconOption* option)
{
    FEImage* image=Options.AddOption(option); FEngSetTextureHash(image,option->Item);
}

// PC 00587500 | PS2 AnimateSelected__9IconPanelRfT1
void IconPanel::AnimateSelected(float& list_width, float& list_height)
{
    bJustScrolled=false; list_width=0.0f; list_height=0.0f;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        float scale=1.0f;
        if (!option->IsAnimComplete()) {
            float delta=option->GetScaleToPcnt()-option->GetScaleAtStart();
            scale=(RealTimer.GetSeconds()-option->GetScaleStartSecs())/option->GetScaleDurSecs()*delta+option->GetScaleAtStart();
            if ((delta>=0.0f && scale<option->GetScaleToPcnt()) || (delta<0.0f && scale>option->GetScaleToPcnt())) {
                FEngSetSize(option->FEngObject,scale*option->OrigWidth,scale*option->OrigHeight);
                bJustScrolled=true;
            } else {
                FEngSetSize(option->FEngObject,option->OrigWidth*option->GetScaleToPcnt(),option->OrigHeight*option->GetScaleToPcnt());
                option->SetScaleAtStart(scale); option->SetAnimComplete(true);
            }
        }
        list_width+=scale*option->OrigWidth; list_height+=scale*option->OrigHeight;
        if (option!=static_cast<IconOption*>(Options.HeadNode.Prev)) { list_width+=static_cast<const volatile float&>(fIconSpacing); list_height+=static_cast<const volatile float&>(fIconSpacing); }
    }
}

// PC 00587210 | PS2 SetInitialPos__9IconPanel
void IconPanel::SetInitialPos()
{
    float count=static_cast<float>(Options.TraversebList(0));
    float width=reinterpret_cast<FEObjData*>(Options.GetHead()->FEngObject->pData)->Size.x;
    float height=reinterpret_cast<FEObjData*>(Options.GetHead()->FEngObject->pData)->Size.y;
    float x=0.0f,y=0.0f; FEngGetCenter(pMaster,x,y);
    float spacing=(count-1.0f)*fIconSpacing;
    float left=x-(width*count+spacing)*0.5f;
    float top=y-(height*count+spacing)*0.5f;
    float index=0.0f;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext(),index+=1.0f) {
        if (bHorizontal) FEngSetTopLeft(option->FEngObject,(width+fIconSpacing)*index+left,y-height*0.5f);
        else FEngSetTopLeft(option->FEngObject,x-height*0.5f,(height+fIconSpacing)*index+top);
    }
    SetSelection(pCurrentNode);
}

// PC 00587660 | PS2 ResizeList__9IconPanelff
void IconPanel::ResizeList(float list_width, float list_height)
{
    if (!bJustScrolled) return;
    float x=0.0f,y=0.0f; FEngGetCenter(pMaster,x,y);
    float left=x-list_width*0.5f,top=y-list_height*0.5f;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        FEObject* object=option->FEngObject;
        float old_x,old_y,width,height;
        float otherX,otherY,otherWidth,otherHeight;
        if (bHorizontal) {
            FEngGetTopLeft(object,old_x,old_y); FEngSetTopLeft(object,left,old_y);
            FEngGetSize(option->FEngObject,width,height); left=width+fIconSpacing+left;
        } else {
            FEngGetTopLeft(object,otherX,otherY); FEngSetTopLeft(object,otherX,top);
            FEngGetSize(option->FEngObject,otherWidth,otherHeight); top=otherHeight+fIconSpacing+top;
        }
    }
}


void IconScroller::ClipEdges(IconOption* option,float pos)
{
    float half=static_cast<float>(fWidth)*0.5f;
    if(static_cast<float>(fXCenter)-half>pos||half+fXCenter<pos)FEngSetInvisible(option->FEngObject);
    else FEngSetVisible(option->FEngObject);
}


float IconScroller::Scale(float x,float center,float scroll_size,float thumb_size )
{
    float half=static_cast<float>(scroll_size)*0.5f;
    scroll_size=static_cast<float>(half);
    float pos_far_clip=static_cast<float>(half+center);
    float neg_far_clip=center-scroll_size;
    if(x<neg_far_clip||x>pos_far_clip)return 0.0f;
    if(x>=neg_far_clip&&static_cast<float>(center)-1.5f>x)return static_cast<float>((static_cast<float>(x)-neg_far_clip)/scroll_size);
    if(x<=pos_far_clip&&static_cast<float>(center)+1.5f<x)return static_cast<float>((static_cast<float>(pos_far_clip)-x)/scroll_size);
    return 1.0f;
}


FEImage* IconScroller::AddOption(IconOption* option)
{
    char sztemp[32];
    FEngSNPrintf(sztemp,32,"%s%d",pButtonName,iIndexToAdd);
    const char* pkg_name=pPackageName;
    FEImage* obj=FEngFindImage(pkg_name,FEHashUpper(sztemp));
    if(!obj){if(option)delete option;return 0;}
    if(!option)return 0;
    ++iIndexToAdd;
    option->SetFEngObject(obj);
    option->XPos=fCurrentAddPos;
    option->OriginalColor=IdleColor;
    FEngGetSize(option->FEngObject,option->OrigWidth,option->OrigHeight);
    {
        float x,y;
        FEngGetSize(option->FEngObject,x,y);
        fCurrentAddPos=static_cast<float>((static_cast<float>(fIconSpacing)+fCurrentAddPos)+x);
    }
    Options.AddTail(option);
    if(!pCurrentNode&&iIndexToAdd>iNumBookEnds+1)
    {
        pCurrentNode=HeadBookEnd->GetNext();
        FEngSetCurrentButton(pPackageName,pCurrentNode->FEngObject->NameHash);
    }
    return obj;
}


void IconScroller::UpdateArrows()
{
    if(pCurrentNode==Options.GetHead())ScrollBar.SetArrow1Visibility(false);
    else if(pCurrentNode==static_cast<IconOption*>(Options.HeadNode.Prev))ScrollBar.SetArrow2Visibility(false);
    else{ScrollBar.SetArrow1Visibility(true);ScrollBar.SetArrow2Visibility(true);}
}


void IconScroller::UpdateFade(IconOption* option,float scale)
{
    if(!option||!option->FEngObject||!option->FEngObject->GetObjData())return;
    float r1=static_cast<float>((IdleColor>>16)&255u),g1=static_cast<float>((IdleColor>>8)&255u),b1=static_cast<float>(IdleColor&255u);
    float r2=static_cast<float>((FadeColor>>16)&255u),g2=static_cast<float>((FadeColor>>8)&255u),b2=static_cast<float>(FadeColor&255u);
    float inverse=1.0f-scale;
    unsigned char a=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(FadeColor>>24)*inverse+static_cast<float>(IdleColor>>24)*scale));
    if(option->IsGreyOut)a=150;
    unsigned char g=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(g2)*inverse+static_cast<float>(g1)*scale));
    unsigned char b=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(b2)*inverse+static_cast<float>(b1)*scale));
    unsigned char r=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(r2)*inverse+static_cast<float>(r1)*scale));
    unsigned int color=(((static_cast<unsigned int>(a)<<8)+r)<<8)+g;
    color=(color<<8)+b;
    FEngSetColor(option->FEngObject,color);
}


#pragma optimize("s", on)
void IconScroller::PositionOption(IconOption* option)
{
    if(!option)return;
    float xpos=static_cast<float>((static_cast<long double>(AnimateCubic.Val)+option->XPos)+fXCenter);
    FEngSetSize(option->FEngObject,option->OrigWidth,option->OrigHeight);
    float scale=Scale(xpos,fXCenter,fWidth,option->OrigWidth);
    long double inverse=1.0L-scale;
    long double offset=((inverse*inverse)*inverse)*option->OrigWidth;
    if(xpos<fXCenter)xpos=static_cast<float>(offset+xpos);
    else xpos=static_cast<float>(static_cast<long double>(xpos)-offset);
    ClipEdges(option,xpos);
    FEngSetCenter(option->FEngObject,xpos,fYCenter);
    if(bFadingIn||bFadingOut)scale=static_cast<float>((static_cast<long double>(fCurFadeTime)/fMaxFadeTime)*scale);
    float aligned_pos=0.0f,x,y;
    switch(AlignmentToSelected)
    {
    case eSA_TOP:FEngGetTopLeft(option->FEngObject,x,y);aligned_pos=y;break;
    case eSA_MIDDLE:
        FEngGetTopLeft(option->FEngObject,x,aligned_pos);
        aligned_pos=static_cast<float>((static_cast<long double>(option->OrigHeight)-static_cast<long double>(scale)*option->OrigHeight)*0.5f+aligned_pos);break;
    case eSA_BOTTOM:
        FEngGetTopLeft(option->FEngObject,x,aligned_pos);
        aligned_pos=static_cast<float>((static_cast<long double>(option->OrigHeight)-static_cast<long double>(scale)*option->OrigHeight)+aligned_pos);break;
    }
    FEngSetSize(option->FEngObject,scale*option->OrigWidth,scale*option->OrigHeight);
    FEngGetTopLeft(option->FEngObject,x,y);
    FEngSetTopLeft(option->FEngObject,x,aligned_pos);
    if(bAllowColorAnim)UpdateFade(option,scale);
}
#pragma optimize("", on)


void IconScroller::Update()
{
    if(Options.HeadNode.Next==&Options.HeadNode||!pCurrentNode||bDelayUpdate)return;
    if(bJustScrolled)
    {
        bJustScrolled=false;
        ScrollBar.Update(1,iIndexToAdd-iNumBookEnds-1,iCurSelectedIndex-iNumBookEnds,iCurSelectedIndex-iNumBookEnds);
        AnimateCubic.SetValDesired(-pCurrentNode->XPos);
        UpdateArrows();
    }
    for(IconOption* opt=Options.GetHead();opt!=Options.EndOfList();opt=opt->GetNext())PositionOption(opt);
    if(bFadingIn)
    {
        float elapsed=static_cast<float>(fCurFadeTime)+1.0f;
        fCurFadeTime=static_cast<float>(elapsed);
        if(elapsed>=fMaxFadeTime){bFadingIn=false;fCurFadeTime=fMaxFadeTime;}
    }
    else if(bFadingOut)
    {
        float elapsed=static_cast<float>(fCurFadeTime)-1.0f;
        fCurFadeTime=static_cast<float>(elapsed);
        if(elapsed<=0.0f)fCurFadeTime=0.0f;
    }
    cPoint::SplineSeek(&AnimateCubic,RealTimeElapsed,0.0f,0.0f);
}


// R26: native virtual slot+0x2C, original method spelling unconfirmed.
bool IconPanel::PcUpdateMouse()
{
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        const float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        const float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,option->FEngObject)) {
            if (option==pCurrentNode) return false;
            SetSelection(option);
            bJustScrolled=true;
            return true;
        }
    }
    return false;
}

bool IconScroller::PcUpdateMouse()
{
    ScrollBar.UpdateMouse();
    if (!pScrollRegion) return false;
    float x,y;
    FEngGetMousePositionPC(x,y);
    if (FEngTestForIntersection(x,y,pScrollRegion)) {
        float delta;
        FEngGetMouseWheelPC(delta);
        if (delta<0.0f) {
            cFEng::Get()->QueuePackageMessage(0x039FEFFDu,pPackageName,0);
            if (bWrap) ScrollWrapped(eSD_NEXT); else Scroll(eSD_NEXT);
        } else if (delta>0.0f) {
            cFEng::Get()->QueuePackageMessage(0x0018C32Au,pPackageName,0);
            if (bWrap) ScrollWrapped(eSD_PREV); else Scroll(eSD_PREV);
        }
        return true;
    }
    return false;
}

void IconScroller::AddInitialBookEnds()
{
    for (int i=0; i<iNumBookEnds/2; ++i) {
        FEScrollyBookEnd* option=::new (__FILE__,__LINE__) FEScrollyBookEnd(0x43B6310Fu);
        FEImage* img=AddOption(option);
        if (img) FEngSetTextureHash(img,option->Item);
    }
    HeadBookEnd=Options.GetTail();
}

void IconScroller::SetInitialPos(int index)
{
    TailBookEnd=Options.GetTail();
    for (int i=0; i<iNumBookEnds/2; ++i) {
        FEScrollyBookEnd* option=::new (__FILE__,__LINE__) FEScrollyBookEnd(0x43B6310Fu);
        FEImage* img=AddOption(option);
        if (img) FEngSetTextureHash(img,option->Item);
    }
    TailBookEnd=TailBookEnd->GetNext();
    if (index>0) index+=iNumBookEnds/2;
    IconOption* option=static_cast<IconOption*>(Options.GetNode(index-1));
    if (index==0 || !option) option=HeadBookEnd->GetNext();
    else if (option->Item==0x43B6310Fu) option=static_cast<IconOption*>(TailBookEnd->Prev);
    SetSelection(option);
    AnimateCubic.SetValDesired(-(bHorizontal?pCurrentNode->XPos:pCurrentNode->YPos));
    AnimateCubic.Snap();
    if (!bDelayUpdate) {
        for (IconOption* opt=Options.GetHead(); opt!=Options.EndOfList(); opt=opt->GetNext())
            PositionOption(opt);
    }
    bInitialized=true;
}


#include "../../database/FEDatabase.hpp"
#include "../../../eaxsound/EAXSound.hpp"
// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../SubTitle.hpp"
#include "FEAnyTutorialScreen.hpp"


#pragma optimize("s",on)
void IconScrollerMenu::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (msg) {
    case 0x72619778u:
        if (!Options.IsHorizontal() && Options.ReactsToInput()) {
            if (!Options.AtHead()) Options.ScrollPrev();
            RefreshHeader();
        }
        return;
    case 0x35F8620Bu: Options.SetAllowFade(true); return;
    case 0x0C407210u:
        if (Options.ReactsToInput() && !Options.GetCurrentOption()->IsGreyOut && pobj==Options.GetCurrentOption()->FEngObject) {
            FEngSetLastButton(GetPackageName(),static_cast<unsigned char>(Options.GetCurrentIndex()));
            if (Options.CurrentReactsImmediately()) Options.Act(msg,pobj,param1,param2);
            else {
                StorePrevNotification(msg,pobj,param1,param2);
                StopInput();
                cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);
            }
        }
        return;
    case 0x84378BEFu: Options.StartFadeOut(); return;
    case 0x911AB364u:
        StorePrevNotification(msg,pobj,param1,param2);
        StopInput();
        FEngSetLastButton(GetPackageName(),0);
        return;
    case 0x911C0A4Bu:
        if (!Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollNext(); RefreshHeader(); }
        return;
    case 0x9120409Eu:
        if (Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollPrev(); RefreshHeader(); }
        return;
    case 0xB5971BF1u:
        if (Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollNext(); RefreshHeader(); }
        return;
    case 0xC3960EB9u: FEngSetScript(GetPackageName(),0x99344537u,0x001744B3u,true); return;
    case 0x9803F6E2u: {
        float x,y;
        FEngGetMousePositionPC(x,y);
        if (FEngTestForIntersection(x,y,Options.GetMaster())) {
            if (pcFrontendMouse.GetPrimaryButton()) {
                cFEng::Get()->QueuePackageMessage(0x0C407210u,GetPackageName(),Options.GetCurrentOption()->FEngObject);
                bWasLeftMouseDown=true;
            } else if (bWasLeftMouseDown) {
                cFEng::Get()->QueuePackageMessage(0x936A6A7Fu,GetPackageName(),Options.GetCurrentOption()->FEngObject);
            }
        }
        if (Options.PcUpdateMouse()) RefreshHeader();
        return;
    }
    case 0xC519BFC3u: {
        IconOption* option=Options.GetCurrentOption();
        if (!option->IsTutorialAvailable()) return;
        FEngSetScript(GetPackageName(),0x99344537u,0x0016A259u,true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(4));
        FEAnyTutorialScreen::LaunchMovie(option->GetTutorialMovieName(),GetPackageName());
        CareerSettings* career=FEDatabase->GetCareerSettings();
        const unsigned int name=option->GetName();
        if (name==0x6F547E4Cu) career->SetHasDoneDragTutorial();
        else if (name==0xA15E4505u) career->SetHasDoneTollBoothTutorial();
        else if (name==0xEE1EDC76u) career->SetHasDoneSpeedTrapTutorial();
        return;
    }
    case 0xE1FDE1D1u: Options.Act(PrevButtonMessage,PrevButtonObj,PrevParam1,PrevParam2); return;
    case 0xC98356BAu: Options.Update(); return;
    default: return;
    }
}
#pragma optimize("",on)
