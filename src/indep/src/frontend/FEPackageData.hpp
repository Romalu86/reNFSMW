#include "../../bware/inc/bChunk.hpp"
#pragma once
#include "../../bware/inc/bList.hpp"
class bChunk;
class MenuScreen;
class FEPackage;
class FEObject;
class SlotPool;
class ScreenConstructorData;
// Original two-field datum, raw FDR13:00F7DC6C; native stride8.
struct ScreenFactoryDatum {
    const char* FEngPackageFilename;
    MenuScreen* (*ConstructorFunction)(ScreenConstructorData*);
};
// Original type declaration needed by this consumer. PC fields +0/+4,
// sizeof8; the final three bytes are ordinary compiler alignment.
struct FEPackageRenderInfo {
    SlotPool* EpolySlotPool;
    bool AllowOverflows;
};
// Complete named PC layout: vptr+0, bNode+4, fields+0C..+34, sizeof56.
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
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int);
    void NotifySoundMessage(unsigned int,FEObject*,unsigned int,unsigned int);
    void UnActivate();
    bool IsActive();
    void Close();
    void SetPermanent(int value);
    int GetPermanent();
    void SetArgument(int value);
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

// PC 00516B50 | PS2 IsInScreenConstructor__13FEPackageData
inline int FEPackageData::IsInScreenConstructor()
{ return mInScreenConstructor > 0; }

// PC 00585535 | PS2 GetChunk__13FEPackageData
inline bChunk* FEPackageData::GetChunk()
{ return MyChunk; }

// PC 00591D9E | PS2 GetPackage__13FEPackageData
inline FEPackage* FEPackageData::GetPackage()
{ return pPackage; }

// PC 00591EA4 | PS2 GetScreen__13FEPackageData
inline MenuScreen* FEPackageData::GetScreen()
{ return pScreen; }

// PC 00585962 | PS2 GetArgument__13FEPackageData
inline int FEPackageData::GetArgument()
{ return mArg; }

// PC 00585938 | PS2 SetArgument__13FEPackageDatai
inline void FEPackageData::SetArgument(int value)
{ mArg=value; }

// PC 00591E3E | PS2 GetVisibility__13FEPackageData
inline bool FEPackageData::GetVisibility()
{ return IsVisible!=0; }

// PC 00591E5E | PS2 SetVisibility__13FEPackageDatab
inline void FEPackageData::SetVisibility(bool visible)
{ IsVisible=visible; }

// PC 00591E1E | PS2 SetPermanent__13FEPackageDatai
inline void FEPackageData::SetPermanent(int value)
{ IsPermanent=static_cast<short>(value); }

// PC 005856A5 | PS2 IsActive__13FEPackageData
inline bool FEPackageData::IsActive()
{ return pPackage!=0; }

// PC 00585A72 | PS2 ClearHotchunk__13FEPackageData
inline void FEPackageData::ClearHotchunk()
{ bWasSetupForHotchunk=0; }

// PC 005720BB | PS2 GetRenderInfo__13FEPackageData
inline FEPackageRenderInfo* FEPackageData::GetRenderInfo()
{ return &RenderInfo; }

// PC 005859B1 | PS2 IsCompressedChunk__13FEPackageData
inline bool FEPackageData::IsCompressedChunk()
{ return MyChunk->GetID()==0x30210u; }

// Original globals implemented in FEPackageData.cpp; declaration-only consumer boundaries.
unsigned char FEngGetLastButton(const char*);
void FEngSetLastButton(const char*,unsigned char);


inline int FEPackageData::GetPermanent() { return IsPermanent; }
