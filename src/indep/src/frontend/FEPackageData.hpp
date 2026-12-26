#include "../Identifiers/FrontEnd.hpp"
#include "../../bware/inc/bChunk.hpp"
#pragma once
#include "../../bware/inc/bList.hpp"
class bChunk;
class MenuScreen;
class FEPackage;
class FEObject;
class SlotPool;
class ScreenConstructorData;

struct ScreenFactoryDatum {
    const char* FEngPackageFilename;
    MenuScreen* (*ConstructorFunction)(ScreenConstructorData*);
};

struct FEPackageRenderInfo {
    SlotPool* EpolySlotPool;
    bool AllowOverflows;
};

class FEPackageData : public bTNode<FEPackageData>
{
public:
    int LastKnownControlMask;
    int bWasSetupForHotchunk;
    FEPackageData(bChunk* chunk);
    virtual ~FEPackageData();
    unsigned int GetNameHash();
    void* GetDataChunk();
    bChunk* GetChunk();
    FEPackage* GetPackage();
    bool IsCompressedChunk();
    void Activate(FEPackage* package,int arg);
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2);
    void NotifySoundMessage(unsigned int msg,FEObject* obj,unsigned int control_mask,unsigned int pkg_ptr);
    void UnActivate();
    bool IsActive();
    void Close();
    void SetPermanent(int flag);
    int GetPermanent();
    void SetArgument(int pArg);
    int GetArgument();
    bool GetVisibility();
    void SetVisibility(bool visible);
    int GetLastKnownControlMask();
    bool WasSetupForHotchunk();
    void SetupForHotchunk();
    void ClearHotchunk();
    MenuScreen* GetScreen();
    FEPackageRenderInfo* GetRenderInfo();
    static int IsInScreenConstructor();
private:
    friend class FEPackageManager;
    void* DataChunk;
    bChunk* MyChunk;
    MenuScreen* pScreen;
    FEPackage* pPackage;
    short IsPermanent;
    short IsVisible;
    ScreenFactoryDatum* CreateData;
    FEPackageRenderInfo RenderInfo;
    int mArg;
    static int mInScreenConstructor;
};

inline int FEPackageData::IsInScreenConstructor()
{ return mInScreenConstructor > 0; }

inline bChunk* FEPackageData::GetChunk()
{ return MyChunk; }

inline FEPackage* FEPackageData::GetPackage()
{ return pPackage; }

inline MenuScreen* FEPackageData::GetScreen()
{ return pScreen; }

inline int FEPackageData::GetArgument()
{ return mArg; }

inline void FEPackageData::SetArgument(int pArg)
{ mArg=pArg; }

inline bool FEPackageData::GetVisibility()
{ return IsVisible!=0; }

inline void FEPackageData::SetVisibility(bool visible)
{ IsVisible=visible; }

inline void FEPackageData::SetPermanent(int flag)
{ IsPermanent=static_cast<short>(flag); }

inline bool FEPackageData::IsActive()
{ return pPackage!=0; }

inline void FEPackageData::ClearHotchunk()
{ bWasSetupForHotchunk=0; }

inline FEPackageRenderInfo* FEPackageData::GetRenderInfo()
{ return &RenderInfo; }

inline bool FEPackageData::IsCompressedChunk()
{ return MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA_END; }

unsigned char FEngGetLastButton(const char* pkg_name);
void FEngSetLastButton(const char* pkg_name,unsigned char button_hash);

inline int FEPackageData::GetPermanent() { return IsPermanent; }
