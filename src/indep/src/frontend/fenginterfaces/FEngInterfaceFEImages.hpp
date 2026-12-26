#pragma once
#include "FEngInterface.hpp"
#include "../../feng/FEImage.h"
FEImage* FEngFindImage(const char* pkg_name, int name_hash);
unsigned int FEngGetTextureHash(FEImage* image);
void FEngSetTextureHash(FEImage* image, unsigned int texture_hash);
void FEngSetButtonTexture(FEImage* image, unsigned int tex_hash);

inline void FEngSetTextureHash(const char* pkg_name, unsigned int obj_hash, unsigned int texture_hash)
{
    FEngAssignTextureHash(FEngResolvePackageImage(pkg_name, static_cast<int>(obj_hash)), texture_hash);
}
