#pragma once
class FEObject;
class FEPackage;
class FECodeListBox;
class FEMatrix4;
class FEMouse;
struct FEMouseInfo;
typedef struct
{
    unsigned int ID;
    const char* pFilename;
    unsigned int Type;
    unsigned int Flags;
    unsigned int Handle;
    unsigned int UserParam;
} FEResourceRequest;
typedef struct { FEObject* pObj; unsigned int uSortKey; } FEObjectListEntry;
enum FEng_WarningLevel { FEng_NonWarning, FEng_SoftWarning, FEng_HardWarning };
// Partial ABI recovery: named PC slots used by recovered methods are mapped;
// complete derived overrides and aggregate MSVC virtual-dispatch validation remain pending.
class FEGameInterface
{
public:
    virtual unsigned char* GetPackageData(const char*, unsigned char**, bool&) = 0;
    virtual bool LoadResources(FEPackage*, int, FEResourceRequest*) = 0;
    virtual bool UnloadResources(FEPackage*, int, FEResourceRequest*) = 0;
    virtual void PackageWasLoaded(FEPackage*) = 0;
    virtual bool PackageWillUnload(FEPackage*) = 0;
    virtual bool UnloadUnreferencedLibrary(FEPackage*);
    virtual void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) = 0;
    virtual void NotifySoundMessage(unsigned int, FEObject*, unsigned int, unsigned int) = 0;
    virtual void BeginPackageRendering(FEPackage*) = 0;
    virtual void EndPackageRendering(FEPackage*) = 0;
    virtual void GenerateRenderContext(unsigned short, FEObject*) = 0;
    virtual bool GetContextTransform(unsigned short, FEMatrix4&) = 0;
    virtual void RenderObjectList(FEObjectListEntry*, unsigned int);
    virtual void RenderObject(FEObject*) = 0;
    virtual void DrawMousePointer(FEMouse&);
    virtual void GetViewTransformation(FEMatrix4*) = 0;
    virtual unsigned int GetJoyPadMask(unsigned char) = 0;
    virtual void GetMouseInfo(FEMouseInfo&) = 0;
    virtual bool DoesPointTouchObject(float, float, FEObject*) = 0;
    virtual bool SetCellData(FECodeListBox*, unsigned int, unsigned int);
    virtual void OutputWarning(const char*, FEng_WarningLevel);
    virtual void DebugMessageQueued(unsigned int, FEObject*, FEPackage*, FEObject*, unsigned int);
    virtual void DebugMessageProcessed(unsigned int, FEObject*, FEObject*, FEPackage*, unsigned int);
    virtual void DebugMessageBeginUpdate();
    virtual void DebugMessageEndUpdate();
};

// PC 00516380 | PS2 UnloadUnreferencedLibrary__15FEGameInterfaceP9FEPackage
inline bool FEGameInterface::UnloadUnreferencedLibrary(FEPackage*)
{ return false; }

// PC 00516390 | PS2 RenderObjectList__15FEGameInterfaceP17FEObjectListEntryUi
inline void FEGameInterface::RenderObjectList(FEObjectListEntry* objects, unsigned int count)
{ while (count) RenderObject(objects[--count].pObj); }

// PC 005163C0 | PS2 DrawMousePointer__15FEGameInterfaceR7FEMouse
inline void FEGameInterface::DrawMousePointer(FEMouse&)
{}

// PC 005163E0 | PS2 SetCellData__15FEGameInterfaceP13FECodeListBoxUiUi
inline bool FEGameInterface::SetCellData(FECodeListBox*, unsigned int, unsigned int)
{ return false; }

// Native base vtable slot20 targets the complete RET8 body005163F0..005163F3.
inline void FEGameInterface::OutputWarning(const char*, FEng_WarningLevel)
{}

// PC 00516400 | PS2 DebugMessageQueued__15FEGameInterfaceUiP8FEObjectP9FEPackageT2Ui
inline void FEGameInterface::DebugMessageQueued(unsigned int, FEObject*, FEPackage*, FEObject*, unsigned int)
{}

// PC 00516410 | PS2 DebugMessageProcessed__15FEGameInterfaceUiP8FEObjectT2P9FEPackageUi
inline void FEGameInterface::DebugMessageProcessed(unsigned int, FEObject*, FEObject*, FEPackage*, unsigned int)
{}

// PC 00516420 | PS2 DebugMessageBeginUpdate__15FEGameInterface
inline void FEGameInterface::DebugMessageBeginUpdate()
{}

// PC 00516430 | PS2 DebugMessageEndUpdate__15FEGameInterface
inline void FEGameInterface::DebugMessageEndUpdate()
{}
