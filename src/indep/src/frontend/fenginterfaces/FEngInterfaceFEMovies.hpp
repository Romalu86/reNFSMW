#include "FEngInterface.hpp"
#pragma once
#include "../../feng/FEMovie.h"
#include "FEngInterfaceFEObjects.hpp"
void FEngSetMovieName(FEMovie* movie, const char* name);

inline void FEngSetMovieName(const char* pkg_name, unsigned int obj_hash, const char* name)
{
    FEngSetMovieName(static_cast<FEMovie*>(FEngResolvePackageObject(pkg_name, obj_hash)), name);
}
