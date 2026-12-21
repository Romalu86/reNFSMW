#pragma once
#include "../../libs/support/miscellaneous/CARP.h"
class SimSurface;
// Original two-byte resource type. Raw declaration: FDR31 018D7840.
class WSurface : private CARP::CollisionSurface
{
public:
    WSurface() { fSurface=0; fFlags=0; }
    WSurface(const CARP::CollisionSurface& surface)
    { fSurface = surface.fSurface; fFlags = surface.fFlags; }
    WSurface(unsigned char surface, unsigned char flags)
    { fSurface = surface; fFlags = flags; }
    static void InitSystem();
    const SimSurface& GetSimSurface() const;
    unsigned int Surface() const { return fSurface; }
    unsigned char Flags() const { return fFlags; }
    unsigned char& FlagsRef() { return fFlags; }
    bool HasFlag(unsigned char flag) const { return (fFlags & flag) != 0; }
    bool IsSurface(unsigned char surface) const;
    static const WSurface kNull;
};
