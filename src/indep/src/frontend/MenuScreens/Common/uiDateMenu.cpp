#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "UIDateMenu.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <new>
#pragma bss_seg(".bss$246")
UIDateMenu* UIDateMenu::pCurrentDate;
#pragma bss_seg(MW_ZERO_SECTION)

MenuScreen* CreateUIDateMenu(ScreenConstructorData* data)
{

    return ::new ("UIDateMenu",0) UIDateMenu(data);
}

void UIDateMenu::NotificationMessage(unsigned int message,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    switch(message)
    {
    case FE_KEY_INIT_COMPLETE:
        FEngSetScript(pWidgets[Index],FE_KEY_HIGHLIGHT,true);
        break;
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        if(pWidget && pWidget->mPkgName)
        {
            pWidget->SetDate(Day,Month,Year);
            cFEng::Get()->QueueGameMessage(FE_MSG_DATE_FIELD_SELECTED,pWidget->mPkgName,FE_MSG_ALL_PLAYERS);
        }
        cFEng::Get()->QueuePackagePop(1);
        break;
    case FE_KEY_PAD_BACK:
        if(pWidget && pWidget->mPkgName)
            cFEng::Get()->QueueGameMessage(FE_MSG_DATE_FIELD_RELEASED,pWidget->mPkgName,FE_MSG_ALL_PLAYERS);
        cFEng::Get()->QueuePackagePop(1);
        break;
    case FE_KEY_PAD_UP: ScrollVertical(eSD_NEXT); break;
    case FE_KEY_PAD_DOWN: ScrollVertical(eSD_PREV); break;
    case FE_MSG_PAD_LEFT: ScrollHorizontal(eSD_PREV); break;
    case FE_MSG_PAD_RIGHT: ScrollHorizontal(eSD_NEXT); break;
    case FE_KEY_UPDATE_MOUSE_SELECTION: UpdateMouseSelectionPC(); break;
    default: break;
    }
}

void UIDateMenu::UpdateMouseSelectionPC()
{
    float x,y;
    FEngGetMousePositionPC(x,y);
    for(int widget=0;widget<3;++widget)
    {
        if(FEngTestForIntersection(x,y,pWidgets[widget]))
        {
            FEngSetScript(pWidgets[Index],FE_KEY_UNHIGHLIGHT,true);
            Index=widget;
            FEngSetScript(pWidgets[Index],FE_KEY_HIGHLIGHT,true);
            break;
        }
    }
    for(int arrow=0;arrow<6;++arrow)
    {
        if(!FEngIsPrimaryPressedOverObjectPC(pBlinkies[arrow])) continue;
        int widget=arrow/2;
        if(Index!=widget)
        {
            FEngSetScript(pWidgets[Index],FE_KEY_UNHIGHLIGHT,true);
            Index=widget;
            FEngSetScript(pWidgets[Index],FE_KEY_HIGHLIGHT,true);
        }
        if (arrow&1)
            ScrollVertical(eSD_PREV);
        else
            ScrollVertical(eSD_NEXT);
        break;
    }
}

UIDateMenu::UIDateMenu(ScreenConstructorData* sd) : MenuScreen(sd)
{
    pDay=0; pMonth=0; pYear=0;
    Day=31; Month=12; Year=1980; m_MaxYear=2015;
    pWidgets[0]=static_cast<FEString*>(FEngFindObject(GetPackageName(),FEHashUpper("DATA_1")));
    pWidgets[1]=static_cast<FEString*>(FEngFindObject(GetPackageName(),FEHashUpper("DATA_2")));
    pWidgets[2]=static_cast<FEString*>(FEngFindObject(GetPackageName(),FEHashUpper("DATA_3")));
    Index=0; pMonth=pWidgets[0]; pDay=pWidgets[1]; pYear=pWidgets[2];
    pWidget=sd?reinterpret_cast<FEDateWidget*>(sd->Arg):0;
    if (pWidget) {
        int year;
        pWidget->GetDate(&Day,&Month,&year); Year=static_cast<unsigned short>(year);
        m_MaxYear=static_cast<unsigned short>(pWidget->GetMaxYear());
        FEString* title=static_cast<FEString*>(FEngFindObject(GetPackageName(),FE_KEY_HEADER_TEXT));
        FEPrintf(title,pWidget->GetHeaderText());
    }
    char ButtonName[64];
    for (int i=0;i<6;++i) {
        bSPrintf(ButtonName,"ScrollBar_Arrow_%d",i+1);
        pBlinkies[i]=FEngFindObject(GetPackageName(),FEHashUpper(ButtonName));
    }
    UpdateDate(-1); pCurrentDate=this;
}

#pragma optimize("y", off)
void UIDateMenu::UpdateDate(int ArrowIndex)
{
    switch (Month) {
    case 4: case 6: case 9: case 11:
        if (Day>30) Day=30;
        break;
    case 2:
        if (Day>28) Day=(Year%4==0 && (Year%100!=0 || Year%400==0))?29:28;
        break;
    }
    FEPrintf(pDay,"%d",Day); FEPrintf(pMonth,"%d",Month); FEPrintf(pYear,"%d",static_cast<int>(Year));

    if (ArrowIndex>=0 && ArrowIndex<=6) FEngSetScript(pBlinkies[ArrowIndex],FE_KEY_BLINK,true);
}
#pragma optimize("", on)

void UIDateMenu::ScrollHorizontal(eScrollDir dir)
{
    if (dir==eSD_NEXT) {
        FEngSetScript(pWidgets[Index],FE_KEY_UNHIGHLIGHT,true);
        ++Index; if (Index>2) Index=0;
        FEngSetScript(pWidgets[Index],FE_KEY_HIGHLIGHT,true);
    } else if (dir==eSD_PREV) {
        FEngSetScript(pWidgets[Index],FE_KEY_UNHIGHLIGHT,true);
        --Index; if (Index<0) Index=2;
        FEngSetScript(pWidgets[Index],FE_KEY_HIGHLIGHT,true);
    }
}

void UIDateMenu::ScrollVertical(eScrollDir dir)
{
    if (dir==eSD_NEXT) {
        if (pWidgets[Index]==pMonth) {
            ++Month; if (Month>12) Month=1;
        } else if (pWidgets[Index]==pDay) {
            ++Day;
            switch (Month) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                if (Day>31) Day=1;
                break;
            case 4: case 6: case 9: case 11:
                if (Day>30) Day=1;
                break;
            case 2:
                if (Day==29) {
                    if (Year%4!=0 || (Year%100==0 && Year%400!=0)) Day=1;
                } else if (Day>29) Day=1;
                break;
            }
        } else {
            ++Year; if (Year>m_MaxYear) Year=1900;
        }
        UpdateDate(Index*2);
    } else if (dir==eSD_PREV) {
        if (pWidgets[Index]==pMonth) {
            --Month; if (Month<1) Month=12;
        } else if (pWidgets[Index]==pDay) {
            --Day;
            if (Day<1) switch (Month) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                Day=31; break;
            case 4: case 6: case 9: case 11:
                Day=30; break;
            case 2:
                Day=(Year%4==0 && (Year%100!=0 || Year%400==0))?29:28;
                break;
            }
        } else {
            --Year; if (Year<1900) Year=m_MaxYear;
        }
        UpdateDate(Index*2+1);
    }
}
