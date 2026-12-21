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
    void AddPackage(FEPackage* package);
    void AddPackageAfter(FEPackage* package, FEPackage* after);
    bool RemovePackage(FEPackage* package);
    void ReplaceParentLinks(const FEPackage* parent, const FEPackage* replacement);
    unsigned int GetCount() const;
};
