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

class FEGameInterface
{
public:
    virtual unsigned char* GetPackageData(const char* pPackageName, unsigned char** pBlockStart, bool& bDeleteBlock) = 0;
    virtual bool LoadResources(FEPackage* pPackage, int Count, FEResourceRequest* pList) = 0;
    virtual bool UnloadResources(FEPackage* pPackage, int Count, FEResourceRequest* pList) = 0;
    virtual void PackageWasLoaded(FEPackage* fePackage) = 0;
    virtual bool PackageWillUnload(FEPackage* pPackage) = 0;
    virtual bool UnloadUnreferencedLibrary(FEPackage* fePackage);
    virtual void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) = 0;
    virtual void NotifySoundMessage(unsigned int message, FEObject* feObject, unsigned int param1, unsigned int param2) = 0;
    virtual void BeginPackageRendering(FEPackage* pPackage) = 0;
    virtual void EndPackageRendering(FEPackage* pPackage) = 0;
    virtual void GenerateRenderContext(unsigned short contextId, FEObject* feObject) = 0;
    virtual bool GetContextTransform(unsigned short uContext, FEMatrix4& Matrix) = 0;
    virtual void RenderObjectList(FEObjectListEntry* pList, unsigned int Count);
    virtual void RenderObject(FEObject* pObject) = 0;
    virtual void DrawMousePointer(FEMouse& feMouse);
    virtual void GetViewTransformation(FEMatrix4* pView) = 0;
    virtual unsigned int GetJoyPadMask(unsigned char joyPadIndex) = 0;
    virtual void GetMouseInfo(FEMouseInfo& Info) = 0;
    virtual bool DoesPointTouchObject(float xPos, float yPos, FEObject* pButton) = 0;
    virtual bool SetCellData(FECodeListBox* listBox, unsigned int column, unsigned int row);
    virtual void OutputWarning(const char* pString, FEng_WarningLevel WarningLevel);
    virtual void DebugMessageQueued(unsigned int message, FEObject* sender, FEPackage* package, FEObject* target, unsigned int messageData);
    virtual void DebugMessageProcessed(unsigned int message, FEObject* sender, FEObject* target, FEPackage* package, unsigned int messageData);
    virtual void DebugMessageBeginUpdate();
    virtual void DebugMessageEndUpdate();
};

inline bool FEGameInterface::UnloadUnreferencedLibrary(FEPackage* fePackage)
{ return false; }

inline void FEGameInterface::RenderObjectList(FEObjectListEntry* pList, unsigned int count)
{ while (count) RenderObject(pList[--count].pObj); }

inline void FEGameInterface::DrawMousePointer(FEMouse& feMouse)
{}

inline bool FEGameInterface::SetCellData(FECodeListBox* listBox, unsigned int column, unsigned int row)
{ return false; }

inline void FEGameInterface::OutputWarning(const char* pString, FEng_WarningLevel WarningLevel)
{}

inline void FEGameInterface::DebugMessageQueued(unsigned int message, FEObject* sender, FEPackage* package, FEObject* target, unsigned int messageData)
{}

inline void FEGameInterface::DebugMessageProcessed(unsigned int message, FEObject* sender, FEObject* target, FEPackage* package, unsigned int messageData)
{}

inline void FEGameInterface::DebugMessageBeginUpdate()
{}

inline void FEGameInterface::DebugMessageEndUpdate()
{}
