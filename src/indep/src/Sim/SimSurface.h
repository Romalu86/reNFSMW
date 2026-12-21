#pragma once
#include "../generated/attribsys/classes/simsurface.h"
#include "../../libs/support/utility/UCrc.h"
// Original type FDR0 006F7790; no extra storage beyond the20-byte attrib base.
class SimSurface : public Attrib::Gen::simsurface
{
public:
    SimSurface() : Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0)
    { if (mNullSpec) Change(mNullSpec); }
    SimSurface(const Attrib::RefSpec&); SimSurface(const unsigned int&);
    SimSurface(const char*); SimSurface(const Attrib::Collection*);
    SimSurface(const SimSurface& from) : Attrib::Gen::simsurface(from.mCollection, 0, 0) {}
    
    SimSurface& operator=(const SimSurface& from)
    { Change(from.mCollection); return *this; }
    static const Attrib::Collection* Lookup(const UCrc32&);
    bool IsTypeOf(const SimSurface&) const; SimSurface GetParentSurface() const;
    void DebugOverride(); static void InitSystem(); static void UpdateSystem();
    static const SimSurface kNull;
private:
    void Init(const SimSurface&);
    static const Attrib::Class* mClass;
    static const Attrib::Collection *mUnknown,*mNullSpec,*mOverride;
};
