#pragma once
#include "../simmodels/IModel.h"

class IRenderable : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool InView() const=0;
    virtual bool IsRenderable() const=0;
    virtual HMODEL GetModelHandle() const=0;
    virtual IModel* GetModel()=0;
    virtual const IModel* GetModel() const=0;
    virtual float DistanceToView() const=0;
protected:
    explicit IRenderable(UTL::COM::Object* object)
        : UTL::COM::IUnknown(object, _IHandle()) {}
    virtual ~IRenderable() {}
private:
    IRenderable(const IRenderable& renderable);
    IRenderable& operator=(const IRenderable& other);
};

inline void* IRenderable::_IHandle() { return reinterpret_cast<void*>(&IRenderable::_IHandle); }
