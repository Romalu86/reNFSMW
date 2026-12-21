#pragma once
#include "../../libs/support/utility/UListable.h"
#include "../../bware/inc/bMath.hpp"
class ISndAttachable : public UTL::Collections::Listable<ISndAttachable,15>
{
public:
    virtual const bVector3* GetPosition()=0;
    virtual int GetType()=0;
};
