#pragma once
#include "../../feng/FEObject.h"
#include "../../feng/FEPackage.h"
#include "../FEPackageManager.hpp"
void FEngSetCurrentButton(const char*, unsigned int);
FEObject* FEngGetCurrentButton(const char*);
void FEngSetButtonState(const char*, unsigned int, bool);
bool FEngGetButtonState(const char*, unsigned int);

// PC 0051A1D0 | PS2 FEngSetCurrentButton__FPCcP8FEObject
inline void FEngSetCurrentButton(const char* package, FEObject* object)
{ FEngSetCurrentButton(package, object->NameHash); }

// PC 0051A230 | PS2 FEngEnableButton__FPCcUi
inline void FEngEnableButton(const char* package, unsigned int hash)
{
    FEPackage* owner = FEPackageManager::Get()->FindPackage(package);
    if (owner)
    {
        FEButtonMap* map = owner->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == hash) button = map->GetButton(i);
        if (button) button->Flags &= ~0x04000000u;
    }
}

// PC 0051A1E0 | PS2 FEngDisableButton__FPCcUi
inline void FEngDisableButton(const char* package, unsigned int hash)
{
    FEPackage* owner = FEPackageManager::Get()->FindPackage(package);
    if (owner)
    {
        FEButtonMap* map = owner->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == hash) button = map->GetButton(i);
        if (button) button->Flags |= 0x04000000u;
    }
}
