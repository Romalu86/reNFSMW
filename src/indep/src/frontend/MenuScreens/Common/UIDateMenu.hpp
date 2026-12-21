#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
// Original named fields and native70 layout. The year and limit are 16-bit.
class UIDateMenu : public MenuScreen {
public:
    UIDateMenu(ScreenConstructorData*);
    ~UIDateMenu() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static UIDateMenu* GetInstance();
    void GenerateDateString(char*); void GenerateDateString(FEString*);
    int GetDay(); int GetMonth(); int GetYear();
protected:
    static UIDateMenu* pCurrentDate;
    FEString* pWidgets[3];
    FEString* pDay; FEString* pMonth; FEString* pYear;
    FEDateWidget* pWidget;
    int Index,Day,Month;
    unsigned short Year,m_MaxYear;
    FEObject* pBlinkies[6];
    void UpdateDate(int);
private:
    void ScrollHorizontal(eScrollDir); void ScrollVertical(eScrollDir);
    // Native00588F60..0058904E; original PC method spelling is unconfirmed.
    void UpdateMouseSelectionPC();
};


inline UIDateMenu::~UIDateMenu() { pCurrentDate=0; }


inline int UIDateMenu::GetDay() { return Day; }


inline int UIDateMenu::GetMonth() { return Month; }


inline int UIDateMenu::GetYear() { return Year; }
