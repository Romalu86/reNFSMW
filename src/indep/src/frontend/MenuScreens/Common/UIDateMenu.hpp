#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"

class UIDateMenu : public MenuScreen {
public:
    UIDateMenu(ScreenConstructorData* sd);
    ~UIDateMenu() ;
    void NotificationMessage(unsigned int message,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    static UIDateMenu* GetInstance();
    void GenerateDateString(char* dateBuffer); void GenerateDateString(FEString* feString);
    int GetDay(); int GetMonth(); int GetYear();
protected:
    static UIDateMenu* pCurrentDate;
    FEString* pWidgets[3];
    FEString* pDay; FEString* pMonth; FEString* pYear;
    FEDateWidget* pWidget;
    int Index,Day,Month;
    unsigned short Year,m_MaxYear;
    FEObject* pBlinkies[6];
    void UpdateDate(int ArrowIndex);
private:
    void ScrollHorizontal(eScrollDir dir); void ScrollVertical(eScrollDir dir);

    void UpdateMouseSelectionPC();
};

inline UIDateMenu::~UIDateMenu() { pCurrentDate=0; }

inline int UIDateMenu::GetDay() { return Day; }

inline int UIDateMenu::GetMonth() { return Month; }

inline int UIDateMenu::GetYear() { return Year; }
