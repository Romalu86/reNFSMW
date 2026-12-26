#include "FEGroup.h"

FEGroup::FEGroup(const FEGroup& object, bool bCloneChildren, bool bReference)
    : FEObject(object, bReference)
{
    if (bCloneChildren) {
        FEObject* child = static_cast<FEObject*>(object.Children.GetHead());
        while (child != 0) {
            AddObject(child->Clone(bReference));
            child = child->GetNext();
        }
    }
}

FEObject* FEGroup::FindChild(unsigned int hash) const
{
    FEObject* child = GetFirstChild();
    while (child != 0 && child->NameHash != hash)
        child = child->GetNext();
    return child;
}

FEObject* FEGroup::FindChild(const char* name) const
{
    FEObject* child = GetFirstChild();
    while (child != 0 && child->NameHash != FEHashUpper(name))
        child = child->GetNext();
    return child;
}

FEObject* FEGroup::FindChildRecursive(unsigned int hash) const
{
    FEObject* child = GetFirstChild();
    while (child != 0) {
        if (child->NameHash == hash)
            return child;
        if (child->Type == FE_Group) {
            FEObject* found = static_cast<FEGroup*>(child)->FindChildRecursive(hash);
            if (found != 0)
                return found;
        }
        child = child->GetNext();
    }
    return 0;
}

FEObject* FEGroup::FindChildRecursive(const char* name) const
{
    return FindChildRecursive(FEHashUpper(name));
}
