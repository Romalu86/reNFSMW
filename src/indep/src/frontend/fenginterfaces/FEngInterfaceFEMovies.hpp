#include "FEngInterface.hpp"
#pragma once
#include "../../feng/FEMovie.h"
#include "FEngInterfaceFEObjects.hpp"
void FEngSetMovieName(FEMovie*, const char*);

// PC 00527F30 | PS2 FEngSetMovieName__FPCcUiT0
inline void FEngSetMovieName(const char* package, unsigned int hash, const char* name)
{
    FEngSetMovieName(static_cast<FEMovie*>(FEngResolvePackageObject(package, hash)), name);
}
