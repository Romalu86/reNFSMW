#include "../../../Identifiers/InterfaceValues.hpp"
#include "../../../Identifiers/Menus.hpp"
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
#pragma data_seg(push, ".data$531")
static const char* gTUTORIAL_MOVIE_DRAG="drag_tutorial";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$532")
static const char* gTUTORIAL_MOVIE_SPEEDTRAP="speedtrap_tutorial";
#pragma data_seg(pop)


IconOption::IconOption(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash)
:
    Item(tex_hash), FEngObject(0), XPos(0.0f), YPos(0.0f), IsGreyOut(false), IsFlashable(true),
    NameHash(name_hash), DescHash(desc_hash), fScaleToPcnt(1.0f), fScaleStartSecs(1.0f),
    fScaleDurSecs(1.0f), fScaleAtStart(1.0f), bAnimComplete(true), bReactImmediately(false),
    bIsTutorialAvailable(false), pTutorialMovieName(0)
{
    if (tex_hash==FE_ICON_DRAG) SetTutorialMovieName(gTUTORIAL_MOVIE_DRAG);
    else if (tex_hash==FE_ICON_SPEED_TRAP) SetTutorialMovieName(gTUTORIAL_MOVIE_SPEEDTRAP);
}


void IconOption::SetFEngObject(FEObject* obj)
{
    if (obj) {
        FEngObject=obj; FEngGetSize(obj,OrigWidth,OrigHeight);
        OriginalColor=static_cast<unsigned int>(FEngGetObjectColor(obj));
    }
}


void IconOption::StartScale(float scale_to, float duration)
{
    fScaleToPcnt=scale_to; fScaleDurSecs=duration;
    fScaleStartSecs=RealTimer.GetSeconds();
    bAnimComplete=false;
}


IconPanel::IconPanel(const char* pkg_name, const char* master, const char* fe_button, const char* scroll_region, bool wrap)
:
    Options(),pCurrentNode(0),pMaster(0),pPackageName(pkg_name),pButtonName(fe_button),
    fIconSpacing(10.0f),iIndexToAdd(1),bWrap(wrap),bHorizontal(true),bJustScrolled(true),bReactToInput(true)
{
    pMaster=FEngFindObject(pPackageName,FEHash(master));
    pScrollRegion=FEngFindObject(pPackageName,FEHash(scroll_region));
}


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


void IconPanel::Act(unsigned int data, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (pCurrentNode && obj==pCurrentNode->FEngObject) pCurrentNode->React(pPackageName,data,obj,param1,param2);
}


IconOption* IconPanel::GetOption(int to_find)
{
    if (to_find<1) return 0;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (to_find==index) return option;
    return 0;
}


int IconPanel::GetOptionIndex(IconOption* to_find)
{
    if (!to_find) return -1;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (option==to_find) return index;
    return -1;
}


bool IconPanel::SetSelection(IconOption* option)
{
    if (!option->IsGreyOut) {
        pCurrentNode->StartScale(0.614f,0.2f); pCurrentNode=option;
        FEngSetCurrentButton(pPackageName,pCurrentNode->FEngObject->NameHash);
        pCurrentNode->StartScale(0.95f,0.2f); return true;
    }
    return false;
}


void IconPanel::AnimateList()
{ float width=0.0f,height=0.0f; AnimateSelected(width,height); }


void IconPanel::Update()
{ float width=0.0f,height=0.0f; AnimateSelected(width,height); }


int IconScroller::GetOptionIndex(IconOption* to_find)
{
    if (!to_find) return -1;
    int index=1;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); ++index,option=option->GetNext())
        if (option==to_find) return index-iNumBookEnds/2;
    return -1;
}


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


void IconScroller::RemoveAll()
{
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        FEngSetSize(option->FEngObject,option->OrigWidth,option->OrigHeight);
        FEngSetTopLeft(option->FEngObject,696969.0f,696969.0f);
    }
    Options.DeleteAllElements(); iIndexToAdd=1; fCurrentAddPos=0.0f;
}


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


IconScroller::IconScroller(const char* pkg_name, const char* master, const char* fe_button, const char* scroll_region, float width)
:
    IconPanel(pkg_name,master,fe_button,scroll_region,false),HeadBookEnd(0),TailBookEnd(0),
    ScrollBar(pkg_name,"ScrollBar",false,false,true),AnimateCubic(1,1.0f),AlignmentToSelected(eSA_MIDDLE),
    iNumBookEnds(4),iCurSelectedIndex(1),fWidth(width),fHeight(0.0f),fXCenter(0.0f),fYCenter(0.0f),
    fCurrentAddPos(0.0f),fCurFadeTime(0.0f),fMaxFadeTime(9.0f),bAllowColorAnim(true),bFadingIn(false),
    bFadingOut(false),bInitialized(false),bDelayUpdate(false),IdleColor(FE_OPTIONS_WHITE_IDLE_COLOR),FadeColor(FE_OPTIONS_WHITE_FADE_COLOR)
{
    fIconSpacing=-5.0f;
    FEObject* feObject=FEngFindObject(pkg_name,FEHashUpper(master));
    if (feObject) { FEngGetCenter(feObject,fXCenter,fYCenter); FEngSetInvisible(feObject); }
    AddInitialBookEnds(); AnimateCubic.SetFlags(0); AnimateCubic.SetDuration(0.2f);
}


IconScrollerMenu::IconScrollerMenu(ScreenConstructorData* sd)
:
    MenuScreen(sd),Options(GetPackageName(),"OPTION_MASTER","option_","ICON_SCROLL_REGION",350.0f),
    bWasLeftMouseDown(false),bFadeInIconsImmediately(true),pOptionName(0),pOptionNameShadow(0),
    pOptionDesc(0),PrevButtonMessage(0),PrevButtonObj(0),PrevParam1(0),PrevParam2(0)
{
    pOptionName=FEngFindString(GetPackageName(),FE_KEY_ICON_TITLE);
    pOptionNameShadow=FEngFindString(GetPackageName(),FE_KEY_OPTION_NAME_SHADOW);
    pOptionDesc=FEngFindString(GetPackageName(),0);
    mPlaySound=false;
}


eMenuSoundTriggers IconScrollerMenu::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    if ((msg==FE_SOUND_LEFT || msg==FE_SOUND_RIGHT) && !Options.JustScrolled()) return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}


void IconScrollerMenu::StorePrevNotification(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{ PrevButtonMessage=msg; PrevButtonObj=obj; PrevParam1=param1; PrevParam2=param2; }


void IconScrollerMenu::RefreshHeader()
{
    FEngSetLanguageHash(pOptionName,Options.GetCurrentName());
    FEngSetLanguageHash(pOptionNameShadow,Options.GetCurrentName());
    FEngSetLanguageHash(pOptionDesc,Options.GetCurrentDesc());
    if (Options.AtHead()) cFEng::Get()->QueuePackageMessage(FE_MSG_SCROLLER_AT_HEAD,GetPackageName(),0);
    if (Options.AtTail()) cFEng::Get()->QueuePackageMessage(FE_MSG_SCROLLER_AT_TAIL,GetPackageName(),0);
    if (Options.GetCurrentOption()->IsTutorialAvailable())
        FEngSetScript(GetPackageName(),FE_KEY_SCROLLER_DECORATION,FE_KEY_SHOW,true);
    else
        FEngSetScript(GetPackageName(),FE_KEY_SCROLLER_DECORATION,FE_KEY_HIDE,true);
}


void IconScrollerMenu::AddOption(IconOption* option)
{
    FEImage* image=Options.AddOption(option); FEngSetTextureHash(image,option->Item);
}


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


void IconPanel::ResizeList(float list_width, float list_height)
{
    if (!bJustScrolled) return;
    float x=0.0f,y=0.0f; FEngGetCenter(pMaster,x,y);
    float left=x-list_width*0.5f,top=y-list_height*0.5f;
    for (IconOption* option=Options.GetHead(); option!=Options.EndOfList(); option=option->GetNext()) {
        FEObject* feObject=option->FEngObject;
        float old_x,old_y,width,height;
        float otherX,otherY,otherWidth,otherHeight;
        if (bHorizontal) {
            FEngGetTopLeft(feObject,old_x,old_y); FEngSetTopLeft(feObject,left,old_y);
            FEngGetSize(option->FEngObject,width,height); left=width+fIconSpacing+left;
        } else {
            FEngGetTopLeft(feObject,otherX,otherY); FEngSetTopLeft(feObject,otherX,top);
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
            cFEng::Get()->QueuePackageMessage(FE_KEY_RIGHT,pPackageName,0);
            if (bWrap) ScrollWrapped(eSD_NEXT); else Scroll(eSD_NEXT);
        } else if (delta>0.0f) {
            cFEng::Get()->QueuePackageMessage(FE_KEY_LEFT,pPackageName,0);
            if (bWrap) ScrollWrapped(eSD_PREV); else Scroll(eSD_PREV);
        }
        return true;
    }
    return false;
}

void IconScroller::AddInitialBookEnds()
{
    for (int i=0; i<iNumBookEnds/2; ++i) {
        FEScrollyBookEnd* option=::new (__FILE__,__LINE__) FEScrollyBookEnd(FE_KEY_SCROLLER_BOOK_END);
        FEImage* img=AddOption(option);
        if (img) FEngSetTextureHash(img,option->Item);
    }
    HeadBookEnd=Options.GetTail();
}

void IconScroller::SetInitialPos(int index)
{
    TailBookEnd=Options.GetTail();
    for (int i=0; i<iNumBookEnds/2; ++i) {
        FEScrollyBookEnd* option=::new (__FILE__,__LINE__) FEScrollyBookEnd(FE_KEY_SCROLLER_BOOK_END);
        FEImage* img=AddOption(option);
        if (img) FEngSetTextureHash(img,option->Item);
    }
    TailBookEnd=TailBookEnd->GetNext();
    if (index>0) index+=iNumBookEnds/2;
    IconOption* option=static_cast<IconOption*>(Options.GetNode(index-1));
    if (index==0 || !option) option=HeadBookEnd->GetNext();
    else if (option->Item==FE_KEY_SCROLLER_BOOK_END) option=static_cast<IconOption*>(TailBookEnd->Prev);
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

#include "../../SubTitle.hpp"
#include "FEAnyTutorialScreen.hpp"


#pragma optimize("s",on)
void IconScrollerMenu::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch (msg) {
    case FE_KEY_INIT_COMPLETE: Options.SetAllowFade(true); return;
    case FE_KEY_BUTTON_PRESSED:
        if (Options.ReactsToInput() && !Options.GetCurrentOption()->IsGreyOut && pobj==Options.GetCurrentOption()->FEngObject) {
            IconPanel& panel = Options;
            const char* package = GetPackageName();
            FEngSetLastButton(package,static_cast<unsigned char>(panel.GetCurrentIndex()));
            IconOption* selected=panel.GetCurrentOption();
            if (selected && selected->ReactsImmediately()) panel.Act(msg,pobj,param1,param2);
            else {
                StorePrevNotification(msg,pobj,param1,param2);
                StopInput();
                cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
            }
        }
        return;
    case FE_MSG_START_OPTIONS_FADE: Options.StartFadeOut(); return;
    case FE_KEY_PAD_BACK:
        StorePrevNotification(msg,pobj,param1,param2);
        StopInput();
        FEngSetLastButton(GetPackageName(),0);
        return;
    case FE_MSG_PAD_LEFT:
        if (Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollPrev(); RefreshHeader(); }
        return;
    case FE_MSG_PAD_RIGHT:
        if (Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollNext(); RefreshHeader(); }
        return;
    case FE_KEY_PAD_DOWN:
        if (!Options.IsHorizontal() && Options.ReactsToInput()) { Options.ScrollNext(); RefreshHeader(); }
        return;
    case FE_KEY_PAD_UP:
        if (!Options.IsHorizontal() && Options.ReactsToInput()) {
            if (!Options.AtHead()) Options.ScrollPrev();
            RefreshHeader();
        }
        return;
    case FE_KEY_MOVIE_PLAYBACK_FINISHED: FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_INIT,true); return;
    case FE_KEY_UPDATE_MOUSE_SELECTION: {
        float x,y;
        FEngGetMousePositionPC(x,y);
        if (FEngTestForIntersection(x,y,Options.GetMaster())) {
            if (pcFrontendMouse.GetPrimaryButton()) {
                cFEng::Get()->QueuePackageMessage(FE_KEY_BUTTON_PRESSED,GetPackageName(),Options.GetCurrentOption()->FEngObject);
                bWasLeftMouseDown=true;
            } else if (bWasLeftMouseDown) {
                cFEng::Get()->QueuePackageMessage(FE_KEY_BUTTON_RELEASED,GetPackageName(),Options.GetCurrentOption()->FEngObject);
            }
        }
        if (Options.PcUpdateMouse()) RefreshHeader();
        return;
    }
    case FE_MSG_PAD_BUTTON4: {
        IconOption* option=Options.GetCurrentOption();
        if (!option->IsTutorialAvailable()) return;
        FEngSetScript(GetPackageName(),FE_KEY_MOVIE_FINISHED_SCRIPT,FE_KEY_HIDE,true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(4));
        FEAnyTutorialScreen::LaunchMovie(option->GetTutorialMovieName(),GetPackageName());
        CareerSettings* career=FEDatabase->GetCareerSettings();
        switch (option->GetName()) {
        case FE_TEXT_SPEEDTRAP: career->SetHasDoneSpeedTrapTutorial(); break;
        case FE_TEXT_TOLLBOOTH: career->SetHasDoneTollBoothTutorial(); break;
        case FE_TEXT_DRAG: career->SetHasDoneDragTutorial(); break;
        }
        return;
    }
    case FE_KEY_EXIT_COMPLETE: Options.Act(PrevButtonMessage,PrevButtonObj,PrevParam1,PrevParam2); return;
    case FE_KEY_INPUT_NOTIFICATION: Options.Update(); return;
    default: return;
    }
}
#pragma optimize("",on)
