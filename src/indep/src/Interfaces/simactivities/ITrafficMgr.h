#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
class ITrafficMgr : public UTL::COM::IUnknown, public UTL::Collections::Singleton<ITrafficMgr> {
public:
    static void* _IHandle();
    virtual void FlushAllTraffic(bool)=0;
protected:
    ITrafficMgr(UTL::COM::Object*); virtual ~ITrafficMgr();
private:
    ITrafficMgr(const ITrafficMgr&); ITrafficMgr& operator=(const ITrafficMgr&);
};

namespace UMath { struct Matrix4; struct Vector3; }
// Original FDR4 009358AC, own destructor scope in this header.
class ITrafficCenter : public UTL::Collections::Listable<ITrafficCenter,8>
{
public:
    virtual bool GetTrafficBasis(UMath::Matrix4&,UMath::Vector3&) = 0;
protected:
    virtual ~ITrafficCenter();
    ITrafficCenter();
};


inline void* ITrafficMgr::_IHandle() { return reinterpret_cast<void*>(&ITrafficMgr::_IHandle); }


inline ITrafficMgr::ITrafficMgr(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ITrafficMgr::~ITrafficMgr() {}

inline ITrafficCenter::ITrafficCenter() {}
inline ITrafficCenter::~ITrafficCenter() {}
