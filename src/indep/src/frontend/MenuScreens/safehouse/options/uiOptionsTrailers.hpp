#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class UIOptionsTrailers : public IconScrollerMenu
{
public:
    UIOptionsTrailers(ScreenConstructorData* sd);~UIOptionsTrailers() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void Setup() ;
};

inline UIOptionsTrailers::~UIOptionsTrailers() {}
