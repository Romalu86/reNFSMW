#pragma once
#include "../../common/FEIconScrollerMenu.hpp"

class UIQRModeSelect : public IconScrollerMenu
{
public:
    UIQRModeSelect(ScreenConstructorData* sd);
    ~UIQRModeSelect() ;
    void NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2) ;
    void RefreshHeader() ;
private:
    void Setup() ;
};

inline UIQRModeSelect::~UIQRModeSelect() {}
