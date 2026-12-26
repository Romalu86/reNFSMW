#pragma once
#include "../Identifiers/FrontEnd.hpp"
class FELibraryRef
{
public:
    unsigned int ObjGUID;
    unsigned int PackNameHash;
    unsigned int LibGUID;
    FELibraryRef() : ObjGUID(0), PackNameHash(DIALOG_MESSAGE_NOTHING_NATIVE), LibGUID(0) {}
};
