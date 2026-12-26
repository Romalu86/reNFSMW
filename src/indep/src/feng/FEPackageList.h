#pragma once
#include "FEList.h"
#include "FEPackage.h"
class FEPackage;
class FEPackageList
{
    FEList Packages;
public:
    FEPackageList();
    ~FEPackageList();
    FEPackage* GetFirstPackage() const { return static_cast<FEPackage*>(Packages.GetHead()); }
    FEPackage* GetLastPackage() const { return static_cast<FEPackage*>(Packages.GetTail()); }
    FEPackage* FindPackage(const char* name) const { return static_cast<FEPackage*>(Packages.FindNode(name)); }
    FEPackage* FindPackage(const char* name, unsigned char controller) const;
    void AddPackage(FEPackage* pPack);
    void AddPackageAfter(FEPackage* pPack, FEPackage* pAfter);
    bool RemovePackage(FEPackage* pPack);
    void ReplaceParentLinks(const FEPackage* pParent, const FEPackage* pReplacement);
    unsigned int GetCount() const;
};
