#include "FEPackageList.h"
#include "FEPackage.h"
#include "../../bware/inc/bware.hpp"

FEPackageList::FEPackageList() {}
FEPackageList::~FEPackageList() {}

bool FEPackageList::RemovePackage(FEPackage* package)
{
    return Packages.RemNode(package) != 0;
}

void FEPackageList::AddPackage(FEPackage* package)
{
    FEPackage* previous = GetLastPackage();
    while (previous != 0 && previous->GetPriority() > package->GetPriority())
        previous = previous->GetPrev();
    Packages.InsertAfter(previous, package);
}

void FEPackageList::AddPackageAfter(FEPackage* package, FEPackage* after)
{
    Packages.InsertAfter(after, package);
}

FEPackage* FEPackageList::FindPackage(const char* name, unsigned char controller) const
{
    unsigned int controlMask = 1U << controller;
    unsigned int hash = FEHashUpper(name);
    FEPackage* package = GetFirstPackage();
    while (package != 0) {
        if (package->GetNameHash() == hash && controlMask == package->GetControlMask() &&
            bStrICmp(package->GetName(), name) == 0)
            return package;
        package = package->GetNext();
    }
    return 0;
}

void FEPackageList::ReplaceParentLinks(const FEPackage* parent, const FEPackage* replacement)
{
    FEPackage* package = GetFirstPackage();
    while (package != 0) {
        if (package->GetParentPackage() == parent)
            package->SetParentPackage(const_cast<FEPackage*>(replacement));
        package = package->GetNext();
    }
}
