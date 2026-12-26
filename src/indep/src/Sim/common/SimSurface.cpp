#include "../../Identifiers/Attributes.hpp"
#include "../SimSurface.h"

static Attrib::Class* TheSurfaceClass = 0;
#pragma bss_seg(push, ".bss$W04")
const Attrib::Collection* SimSurface::mUnknown;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W03")
const Attrib::Collection* SimSurface::mNullSpec;
#pragma bss_seg(pop)
const Attrib::Collection* SimSurface::mOverride = 0;
const SimSurface SimSurface::kNull;

const Attrib::Collection* SimSurface::Lookup(const UCrc32& namehash)
{
    const Attrib::Collection* collection = TheSurfaceClass->GetCollection(namehash.GetValue());
    return collection ? collection : mUnknown;
}

SimSurface::SimSurface(const Attrib::Collection* collection)
    : Attrib::Gen::simsurface(collection, 0, 0)
{
    if (!mCollection)
        Change(mNullSpec);
}

SimSurface::SimSurface(const unsigned int& key)
    : Attrib::Gen::simsurface(key, 0, 0)
{
    if (!mCollection)
        Change(mNullSpec);
}

bool SimSurface::IsTypeOf(const SimSurface& surface) const
{
    const Attrib::Collection* current=mCollection;
    const Attrib::Collection* target=surface.mCollection;
    if (!current || !target) return false;
    do
    {
        if (target==current) break;
        current=Attrib::GetCollectionParent(current);
    } while(current);
    return target==current;
}

SimSurface SimSurface::GetParentSurface() const
{
    if (mCollection == kNull.mCollection)
        return kNull;
    const Attrib::Collection* parent = Attrib::GetCollectionParent(mCollection);
    if (parent)
        return SimSurface(parent);
    return kNull;
}

void SimSurface::Init(const SimSurface& from)
{
    Change(from.mCollection);
}

void SimSurface::UpdateSystem() {}

void SimSurface::InitSystem()
{
    mNullSpec = Attrib::FindCollection(WORLD_ATTRIBUTE_KEY_SIMULATION_SURFACE, WORLD_ATTRIBUTE_KEY_NULL_COLLECTION);
    const_cast<SimSurface&>(kNull).Change(mNullSpec);
    mUnknown = Attrib::FindCollection(WORLD_ATTRIBUTE_KEY_SIMULATION_SURFACE, Attrib::StringToKey("unknown"));
    TheSurfaceClass = const_cast<Attrib::Class*>(Attrib::Database::Get()->GetClass(WORLD_ATTRIBUTE_KEY_SIMULATION_SURFACE));
}
