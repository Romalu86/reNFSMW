#pragma once
#include "../generated/attribsys/classes/simsurface.h"
#include "../../libs/support/utility/UCrc.h"

class SimSurface : public Attrib::Gen::simsurface
{
public:
    SimSurface() : Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0)
    { if (mNullSpec) Change(mNullSpec); }
    SimSurface(const Attrib::RefSpec& refSpec); SimSurface(const unsigned int& key);
    SimSurface(const char* name); SimSurface(const Attrib::Collection* collection);
    SimSurface(const SimSurface& from) : Attrib::Gen::simsurface(from.mCollection, 0, 0) {}

    SimSurface& operator=(const SimSurface& from)
    { Change(from.mCollection); return *this; }
    static const Attrib::Collection* Lookup(const UCrc32& namehash);
    bool IsTypeOf(const SimSurface& surface) const; SimSurface GetParentSurface() const;
    void DebugOverride(); static void InitSystem(); static void UpdateSystem();
    static const SimSurface kNull;
private:
    void Init(const SimSurface& from);
    static const Attrib::Class* mClass;
    static const Attrib::Collection *mUnknown,*mNullSpec,*mOverride;
};
