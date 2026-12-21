#pragma once
#include "STATEMGR_CarState.hpp"
// Original named declaration subset. Derived allocation ABI remains partial.
class CSTATEMGR_CopCar : public CSTATEMGR_CarState {
public:
    CSTATEMGR_CopCar();
    ~CSTATEMGR_CopCar() ;
    void UpdateParams(float t) ;
    void EnterWorld(eSndGameMode esgm) ;
    int GetNumCloseCops();
private:
    int mNumCopsInProximity;
};
