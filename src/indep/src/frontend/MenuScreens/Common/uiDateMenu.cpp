#include "UIDateMenu.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <new>
#pragma bss_seg(".bss$246")
UIDateMenu* UIDateMenu::pCurrentDate;
#pragma bss_seg(MW_ZERO_SECTION)

// Complete PC00589050..005890AB; own PS2 procedure00FB7DD0.
MenuScreen* CreateUIDateMenu(ScreenConstructorData* data)
{
    static_assert(sizeof(UIDateMenu)==0x70,"Native complete allocation extent");
    return ::new ("UIDateMenu",0) UIDateMenu(data);
}

// Complete PC00593BA0..00593D4E; original own PS2 procedure00FB7548.
void UIDateMenu::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch(message)
    {
    case 0x35F8620Bu:
        FEngSetScript(pWidgets[Index],0x249DB7B7u,true);
        break;
    case 0x0C407210u:
    case 0x406415E3u:
        if(pWidget && pWidget->mPkgName)
        {
            pWidget->SetDate(Day,Month,Year);
            cFEng::Get()->QueueGameMessage(0xDA52AF6Bu,pWidget->mPkgName,0xFF);
        }
        cFEng::Get()->QueuePackagePop(1);
        break;
    case 0x911AB364u:
        if(pWidget && pWidget->mPkgName)
            cFEng::Get()->QueueGameMessage(0xAADD0187u,pWidget->mPkgName,0xFF);
        cFEng::Get()->QueuePackagePop(1);
        break;
    case 0x72619778u: ScrollVertical(eSD_NEXT); break;
    case 0x911C0A4Bu: ScrollVertical(eSD_PREV); break;
    case 0x9120409Eu: ScrollHorizontal(eSD_PREV); break;
    case 0xB5971BF1u: ScrollHorizontal(eSD_NEXT); break;
    case 0x9803F6E2u: UpdateMouseSelectionPC(); break;
    default: break;
    }
}

// Complete PC00588F60..0058904E. No corresponding PS2 mouse method is asserted.
void UIDateMenu::UpdateMouseSelectionPC()
{
    float x,y;
    FEngGetMousePositionPC(x,y);
    for(int widget=0;widget<3;++widget)
    {
        if(FEngTestForIntersection(x,y,pWidgets[widget]))
        {
            FEngSetScript(pWidgets[Index],0x7AB5521Au,true);
            Index=widget;
            FEngSetScript(pWidgets[Index],0x249DB7B7u,true);
            break;
        }
    }
    for(int arrow=0;arrow<6;++arrow)
    {
        if(!FEngIsPrimaryPressedOverObjectPC(pBlinkies[arrow])) continue;
        int widget=arrow/2;
        if(Index!=widget)
        {
            FEngSetScript(pWidgets[Index],0x7AB5521Au,true);
            Index=widget;
            FEngSetScript(pWidgets[Index],0x249DB7B7u,true);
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
        FEString* title=static_cast<FEString*>(FEngFindObject(GetPackageName(),0x42ADB44Cu));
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
    // The original PC upper comparison is inclusive6, although pBlinkies has6 elements.
    if (ArrowIndex>=0 && ArrowIndex<=6) FEngSetScript(pBlinkies[ArrowIndex],0x0280164Fu,true);
}
#pragma optimize("", on)


void UIDateMenu::ScrollHorizontal(eScrollDir dir)
{
    if (dir==eSD_NEXT) {
        FEngSetScript(pWidgets[Index],0x7AB5521Au,true);
        ++Index; if (Index>2) Index=0;
        FEngSetScript(pWidgets[Index],0x249DB7B7u,true);
    } else if (dir==eSD_PREV) {
        FEngSetScript(pWidgets[Index],0x7AB5521Au,true);
        --Index; if (Index<0) Index=2;
        FEngSetScript(pWidgets[Index],0x249DB7B7u,true);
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
