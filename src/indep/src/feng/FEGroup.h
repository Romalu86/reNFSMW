#pragma once
#include "FEObject.h"
class FEGroup : public FEObject
{
    FEMinList Children;
public:
    FEGroup() { Type = FE_Group; }
    FEGroup(const FEGroup& object, bool cloneChildren, bool reference);
    virtual ~FEGroup() {}
    virtual FEObject* Clone(bool reference) { return new FEGroup(*this, true, reference); }
    void AddObject(FEObject* object) { Children.AddTail(object); }
    void AddObjectAfter(FEObject*, FEObject*);
    void RemoveObject(FEObject*);
    unsigned int GetNumChildren() const { return Children.GetNumElements(); }
    FEObject* GetFirstChild() const { return static_cast<FEObject*>(Children.GetHead()); }
    FEObject* GetLastChild() const;
    FEObject* FindChild(unsigned int hash) const;
    FEObject* FindChild(const char* name) const;
    FEObject* FindChildRecursive(unsigned int hash) const;
    FEObject* FindChildRecursive(const char* name) const;
};
