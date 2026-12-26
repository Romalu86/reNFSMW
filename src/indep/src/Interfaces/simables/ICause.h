#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCollections.h"
class ISimable; class IExplosion;
namespace Sim { namespace Collision { struct Info; } }
struct HCAUSE__; typedef HCAUSE__* HCAUSE;
class ICause : public UTL::COM::IUnknown, public UTL::Collections::Instanceable<HCAUSE, ICause, 10> {
  public:
    static void* _IHandle();
protected:
    ICause(UTL::COM::Object* object);
    virtual ~ICause();
private:
    ICause(const ICause& cause);
    ICause& operator=(const ICause& other);
public:

    virtual void OnCausedCollision(const Sim::Collision::Info &cinfo, ISimable *from, ISimable *to) = 0;
    virtual void OnCausedExplosion(IExplosion *explosion, ISimable *to) = 0;
};

inline void* ICause::_IHandle() { return reinterpret_cast<void*>(&ICause::_IHandle); }

inline ICause::ICause(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline ICause::~ICause() {}
