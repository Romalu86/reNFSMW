#include "../../Identifiers/FrontEndFlags.hpp"
#include "FEngInterface.hpp"
#include "../../feng/FEPackage.h"
#include "../FEPackageManager.hpp"
#include "FEngInterfaceFEObjects.hpp"
#include "FEngInterfaceFEButtons.hpp"

void FEngSetCurrentButton(const char* pkg_name, unsigned int hash)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(pkg_name);
    if (package)
    {
        FEButtonMap* map = package->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == hash) button = map->GetButton(i);
        if (button) package->SetCurrentButton(button, true);
    }
}

FEObject* FEngGetCurrentButton(const char* pkg_name)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(pkg_name);
    FEObject* button = 0;
    if (package) button = package->GetCurrentButton();
    return button;
}

void FEngSetButtonState(const char* pkg_name, unsigned int button_hash, bool enabled)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(pkg_name);
    if (package)
    {
        FEButtonMap* map = package->GetButtonMap();
        FEObject* button = 0;
        for (unsigned int i = 0; i < map->GetCount(); ++i)
            if (map->GetButton(i)->NameHash == button_hash) button = map->GetButton(i);
        if (button)
        {
            if (enabled == true) button->Flags &= ~FF_IGNORE_BUTTON;
            else button->Flags |= FF_IGNORE_BUTTON;
        }
    }
}

bool FEngGetButtonState(const char* pkg_name, unsigned int button_hash)
{
    FEObject* feObject = FEngResolvePackageObject(pkg_name, button_hash);
    if (feObject) return !(feObject->Flags & FF_IGNORE_BUTTON);
    return false;
}
