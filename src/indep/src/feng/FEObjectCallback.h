#pragma once
class FEObject;
class FEObjectCallback
{
public:
    virtual ~FEObjectCallback() {}
    virtual bool Callback(FEObject* object) = 0;
};
