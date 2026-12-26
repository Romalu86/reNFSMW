#include "FEPackageList.h"
#include "FEPackage.h"
#include "../../bware/inc/bware.hpp"

FEPackageList::FEPackageList() {}
FEPackageList::~FEPackageList() {}

bool FEPackageList::RemovePackage(FEPackage* pPack)
{
    return Packages.RemNode(pPack) != 0;
}

void FEPackageList::AddPackage(FEPackage* pPack)
{
    FEPackage* previous = GetLastPackage();
    while (previous != 0 && previous->GetPriority() > pPack->GetPriority())
        previous = previous->GetPrev();
    Packages.InsertAfter(previous, pPack);
}

void FEPackageList::AddPackageAfter(FEPackage* pPack, FEPackage* pAfter)
{
    Packages.InsertAfter(pAfter, pPack);
}

FEPackage* FEPackageList::FindPackage(const char* pName, unsigned char ControllerIndex) const
{
    unsigned int controlMask = 1U << ControllerIndex;
    unsigned int hash = FEHashUpper(pName);
    FEPackage* package = GetFirstPackage();
    while (package != 0) {
        if (package->GetNameHash() == hash && controlMask == package->GetControlMask() &&
            bStrICmp(package->GetName(), pName) == 0)
            return package;
        package = package->GetNext();
    }
    return 0;
}

void FEPackageList::ReplaceParentLinks(const FEPackage* pParent, const FEPackage* pReplacement)
{
    FEPackage* package = GetFirstPackage();
    while (package != 0) {
        if (package->GetParentPackage() == pParent)
            package->SetParentPackage(const_cast<FEPackage*>(pReplacement));
        package = package->GetNext();
    }
}
