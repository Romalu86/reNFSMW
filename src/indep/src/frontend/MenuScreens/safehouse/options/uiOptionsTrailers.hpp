#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class UIOptionsTrailers : public IconScrollerMenu
{
public:
    UIOptionsTrailers(ScreenConstructorData*);~UIOptionsTrailers() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ;
};


inline UIOptionsTrailers::~UIOptionsTrailers() {}
