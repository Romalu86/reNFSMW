#pragma once
class FELibraryRef
{
public:
    unsigned int ObjGUID;
    unsigned int PackNameHash;
    unsigned int LibGUID;
    FELibraryRef() : ObjGUID(0), PackNameHash(0xffffffff), LibGUID(0) {}
};
