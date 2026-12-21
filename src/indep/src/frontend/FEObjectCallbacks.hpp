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

// PC 00514C40 | PS2 __22ObjectVisibilitySetterb
inline ObjectVisibilitySetter::ObjectVisibilitySetter(bool visible)
: Visible(visible) {}

// PC 00514C60 | PS2 _$_22ObjectVisibilitySetter
inline ObjectVisibilitySetter::~ObjectVisibilitySetter()
{}

struct FEPackageRenderInfo;
class cFEngRender;
// Exact original callback contract and complete PC12-byte layout. The named
// constructor/Callback remain declaration boundaries pending their own bodies.
class RenderObjectDisconnect : public FEObjectCallback
{
public:
    FEPackageRenderInfo* PkgRenderInfo;
    cFEngRender* pFEngRenderer;
    RenderObjectDisconnect();
    ~RenderObjectDisconnect() ;
    bool Callback(FEObject* object) ;
};

// PC 00516790 | PS2 _$_22RenderObjectDisconnect
inline RenderObjectDisconnect::~RenderObjectDisconnect()
{}

class FEPackage;
class FEngMovieStopper : public FEObjectCallback
{
public:
    ~FEngMovieStopper() ;
    bool Callback(FEObject*) ;
};
class FEngMovieStarter : public FEObjectCallback
{
    FEPackage* pPackage;
public:
    FEngMovieStarter(FEPackage*);
    ~FEngMovieStarter() ;
    bool Callback(FEObject*) ;
};
class FEngHidePCObjects : public FEObjectCallback
{
public:
    ~FEngHidePCObjects() ;
    bool Callback(FEObject*) ;
};
class FEngTransferFlagsToChildren : public FEObjectCallback
{
public:
    int FlagToTransfer;
    FEngTransferFlagsToChildren(int);
    ~FEngTransferFlagsToChildren() ;
    bool Callback(FEObject*) ;
};

class ObjectDirtySetter : public FEObjectCallback
{
public:
    FEPackageRenderInfo* pRenderInfo;
    ObjectDirtySetter(); ~ObjectDirtySetter() ;
    bool Callback(FEObject*) ;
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
