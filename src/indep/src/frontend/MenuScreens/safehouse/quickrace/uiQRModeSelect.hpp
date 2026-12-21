#pragma once
#include "../../common/FEIconScrollerMenu.hpp"

// Original class adds no fields to IconScrollerMenu. Its inherited ABI remains
// partial; these methods do not claim a complete allocating factory.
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

// PC 007BA520; own explicit original header destructor, not its deleting thunk.
inline UIQRModeSelect::~UIQRModeSelect() {}
