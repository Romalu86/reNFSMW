#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../../../bware/inc/bMath.hpp"
class IVehicle; class ICEScene; class CAnimScene;
// Exact original nested enum; its declaration-owner header is absent from
// the supplied source tree. No replacement header is invented.
class CAnimChooser {
public:
    enum eType { Intro=0,Arrest=1,Ending=2,World=3,Moment=4,MaxTypes=5 };
    CAnimChooser(); virtual ~CAnimChooser();
    char* ChooseAnim(eType,char*,int&);
};
class INIS : public UTL::COM::IUnknown, public UTL::Collections::Singleton<INIS> {
public:
    static void* _IHandle();
    virtual void AddCar(UCrc32,IVehicle*)=0;
    virtual IVehicle* GetCar(UCrc32)=0;
    virtual void StartLocation(const UMath::Vector3&,float)=0;
    virtual void StartLocationInRenderCoords(const bVector3&,unsigned short)=0;
    virtual const UMath::Vector3* GetStartLocation()=0;
    virtual const UMath::Vector3* GetStartCameraLocation()=0;
    virtual void SetPreMovie(const char*)=0;
    virtual void SetPostMovie(const char*)=0;
    virtual CAnimChooser::eType GetType()=0;
    virtual void Load(CAnimChooser::eType,const char*,int,bool)=0;
    virtual bool SkipOverNIS()=0;
    virtual void Pause()=0;
    virtual void UnPause()=0;
    virtual bool IsLoaded() const=0;
    virtual bool IsPlaying() const=0;
    virtual bool InMovie() const=0;
    virtual void ServiceLoads()=0;
    virtual ICEScene* GetScene() const=0;
    virtual CAnimScene* GetAnimScene() const=0;
    virtual void Release()=0;
    virtual void StartEvents()=0;
    virtual void FireEventTag(const char*)=0;
    virtual void ResetEvents(float)=0;
    virtual void StartPlayingNow()=0;
    virtual bool IsWorldMomement() const=0;
protected:
    INIS(UTL::COM::Object*); virtual ~INIS();
private:
    INIS(const INIS&); INIS& operator=(const INIS&);
};


inline void* INIS::_IHandle() { return reinterpret_cast<void*>(&INIS::_IHandle); }


inline INIS::INIS(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline INIS::~INIS() {}

class INISLISTENER : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual void ArrestLevel(int)=0;
protected:
    INISLISTENER(UTL::COM::Object*);
    virtual ~INISLISTENER();
private:
    INISLISTENER(const INISLISTENER&);
    INISLISTENER& operator=(const INISLISTENER&);
};


inline void* INISLISTENER::_IHandle() { return reinterpret_cast<void*>(&INISLISTENER::_IHandle); }


inline INISLISTENER::INISLISTENER(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline INISLISTENER::~INISLISTENER() {}
