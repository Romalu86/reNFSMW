#include "FEngInterface.hpp"
#include "../../feng/FEPackage.h"
#include "../FEPackageManager.hpp"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterfaceFEButtons.hpp"

// PC 00515E90 | PS2 FEngSetCurrentButton__FPCcUi
void FEngSetCurrentButton(const char* name, unsigned int hash)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(name);
    if (package)
    {
        FEButtonMap* map = package->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == hash) button = map->GetButton(i);
        if (button) package->SetCurrentButton(button, true);
    }
}

// PC 00515EF0 | PS2 FEngGetCurrentButton__FPCc
FEObject* FEngGetCurrentButton(const char* name)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(name);
    FEObject* button = 0;
    if (package) button = package->GetCurrentButton();
    return button;
}

// PC 00515F20 | PS2 FEngSetButtonState__FPCcUib
void FEngSetButtonState(const char* name, unsigned int hash, bool enabled)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(name);
    if (package)
    {
        FEButtonMap* map = package->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == hash) button = map->GetButton(i);
        if (button)
        {
            if (enabled == true) button->Flags &= ~0x04000000u;
            else button->Flags |= 0x04000000u;
        }
    }
}

// PC 00525470 | PS2 FEngGetButtonState__FPCcUi
bool FEngGetButtonState(const char* name, unsigned int hash)
{
    FEObject* object = FEngResolvePackageObject(name, hash);
    if (object) return !(object->Flags & 0x04000000u);
    return false;
}
