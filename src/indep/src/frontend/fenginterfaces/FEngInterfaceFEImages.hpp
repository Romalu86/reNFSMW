#pragma once
#include "FEngInterface.hpp"
#include "../../feng/FEImage.h"
FEImage* FEngFindImage(const char*, int);
unsigned int FEngGetTextureHash(FEImage*);
void FEngSetTextureHash(FEImage*, unsigned int);
void FEngSetButtonTexture(FEImage*, unsigned int);

// PC 00527EE0 | PS2 FEngSetTextureHash__FPCcUiUi
inline void FEngSetTextureHash(const char* package, unsigned int objectHash, unsigned int textureHash)
{
    FEngAssignTextureHash(FEngResolvePackageImage(package, static_cast<int>(objectHash)), textureHash);
}


