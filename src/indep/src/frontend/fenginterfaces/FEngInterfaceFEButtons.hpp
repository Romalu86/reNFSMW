#pragma once
#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../feng/FEObject.h"
#include "../../feng/FEPackage.h"
#include "../FEPackageManager.hpp"
void FEngSetCurrentButton(const char* pkg_name, unsigned int obj);
FEObject* FEngGetCurrentButton(const char* pkg_name);
void FEngSetButtonState(const char* pkg_name, unsigned int button_hash, bool enabled);
bool FEngGetButtonState(const char* pkg_name, unsigned int button_hash);

inline void FEngSetCurrentButton(const char* pkg_name, FEObject* object)
{ FEngSetCurrentButton(pkg_name, object->NameHash); }

inline void FEngEnableButton(const char* pkg_name, unsigned int button_hash)
{
    FEPackage* fePackage = FEPackageManager::Get()->FindPackage(pkg_name);
    if (fePackage)
    {
        FEButtonMap* map = fePackage->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == button_hash) button = map->GetButton(i);
        if (button) button->Flags &= ~FF_IGNORE_BUTTON;
    }
}

inline void FEngDisableButton(const char* pkg_name, unsigned int button_hash)
{
    FEPackage* fePackage = FEPackageManager::Get()->FindPackage(pkg_name);
    if (fePackage)
    {
        FEButtonMap* map = fePackage->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == button_hash) button = map->GetButton(i);
        if (button) button->Flags |= FF_IGNORE_BUTTON;
    }
}
