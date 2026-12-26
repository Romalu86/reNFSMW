#pragma once
#include "../feng/FEObjectCallback.h"
class ObjectVisibilitySetter : public FEObjectCallback
{
    bool Visible;
public:
    ObjectVisibilitySetter(bool visible);
    ~ObjectVisibilitySetter() ;
    bool Callback(FEObject* object) ;
};

inline ObjectVisibilitySetter::ObjectVisibilitySetter(bool visible)
: Visible(visible) {}

inline ObjectVisibilitySetter::~ObjectVisibilitySetter()
{}

struct FEPackageRenderInfo;
class cFEngRender;

class RenderObjectDisconnect : public FEObjectCallback
{
public:
    FEPackageRenderInfo* PkgRenderInfo;
    cFEngRender* pFEngRenderer;
    RenderObjectDisconnect();
    ~RenderObjectDisconnect() ;
    bool Callback(FEObject* object) ;
};

inline RenderObjectDisconnect::~RenderObjectDisconnect()
{}

class FEPackage;
class FEngMovieStopper : public FEObjectCallback
{
public:
    ~FEngMovieStopper() ;
    bool Callback(FEObject* obj) ;
};
class FEngMovieStarter : public FEObjectCallback
{
    FEPackage* pPackage;
public:
    FEngMovieStarter(FEPackage* pkg);
    ~FEngMovieStarter() ;
    bool Callback(FEObject* obj) ;
};
class FEngHidePCObjects : public FEObjectCallback
{
public:
    ~FEngHidePCObjects() ;
    bool Callback(FEObject* obj) ;
};
class FEngTransferFlagsToChildren : public FEObjectCallback
{
public:
    int FlagToTransfer;
    FEngTransferFlagsToChildren(int flag);
    ~FEngTransferFlagsToChildren() ;
    bool Callback(FEObject* obj) ;
};

class ObjectDirtySetter : public FEObjectCallback
{
public:
    FEPackageRenderInfo* pRenderInfo;
    ObjectDirtySetter(); ~ObjectDirtySetter() ;
    bool Callback(FEObject* obj) ;
};

inline FEngMovieStarter::FEngMovieStarter(FEPackage* pkg) : pPackage(pkg)
{

}

inline FEngTransferFlagsToChildren::FEngTransferFlagsToChildren(int flag) : FlagToTransfer(flag)
{

}

inline FEngMovieStarter::~FEngMovieStarter()
{

}

inline FEngTransferFlagsToChildren::~FEngTransferFlagsToChildren()
{

}

inline FEngHidePCObjects::~FEngHidePCObjects()
{

}

inline FEngMovieStopper::~FEngMovieStopper()
{

}

inline ObjectDirtySetter::~ObjectDirtySetter()
{

}
