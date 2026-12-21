#pragma once
#include "../simmodels/IModel.h"
// Original interface declaration; PC vtable/lifecycle implementation remains external.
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
    IRenderable(const IRenderable&);
    IRenderable& operator=(const IRenderable&);
};
// PC00404FF0 returns its own original interface-token function address.
inline void* IRenderable::_IHandle() { return reinterpret_cast<void*>(&IRenderable::_IHandle); }
