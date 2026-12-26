#pragma once
#include "FEPackage.h"
class FEChunk;
struct FETypeSize;
class FETag
{
    unsigned short ID, Size;
public:
    unsigned short GetID() { return ID; }
    unsigned short GetSize() { return Size; }
    unsigned char* Data() { return reinterpret_cast<unsigned char*>(this) + sizeof(*this); }
    unsigned int Getu32(unsigned int index) { return reinterpret_cast<unsigned int*>(Data())[index]; }
    int Geti32(unsigned int index) { return reinterpret_cast<int*>(Data())[index]; }
    unsigned short Getu16(unsigned int index) { return reinterpret_cast<unsigned short*>(Data())[index]; }
    short Geti16(unsigned int byteOffset);
    float Getf32(unsigned int index) { return reinterpret_cast<float*>(Data())[index]; }
    FETag* Next() { return reinterpret_cast<FETag*>(Data() + GetSize()); }
};

class FEPackageReader
{
    FEPackage* pPack;
    FEChunk* pChunk;
    bool bIsLibrary, bLoadObjectNames, bLoadScriptNames;
    FEObject* pObj;
    FEGroup* pLastParent;
    FEGroup* pParent;
    bool bIsReference;
    FEObject* pRefObj;
    FEPackage* pRefPack;
    unsigned int CurListCol, CurListRow, CurListCell;
    unsigned int TypeSizeCount;
    FETypeSize* TypeSizeList;
    FEGameInterface* pInterface;
    FEngine* pEngine;
    unsigned int ResourceCount, ObjectCount, ButtonCount, CurButton;
    FEChunk* FindChild(FEChunk* pChunk, unsigned int ID);
    unsigned int GetTypeSize(unsigned int TypeID);
    bool ReadTypeSizes();
    bool ReadHeaderChunk();
    bool ReadReferencedPackagesChunk();
    bool ReadLibraryRefsChunk();
    bool ReadResourceChunk();
    bool ReadPackageResponseChunk();
    bool ReadObjectChunk();
    FEObject* CreateObject(unsigned int Type);
    bool ReadObjectTags(FETag* pTag, unsigned int Length);
    void ProcessStringTag(FETag* pTag);
    void ProcessImageTag(FETag* pTag);
    void ProcessMultiImageTag(FETag* pTag);
    void ProcessListBoxTag(FETag* pTag);
    void ProcessCodeListBoxTag(FETag* pTag);
    bool ReadScriptTags(FETag* pTag, unsigned int Length);
    bool ReadMessageResponseTags(FETag* pTag, unsigned int Length, bool bPackage);
    bool ReadMessageTargetListChunk();
    bool FindReferencedObject(unsigned int ObjGUID, FEObject** pRefObj, FEPackage** pRefPack);
public:
    FEPackageReader();
    ~FEPackageReader();
    void Reset();
    FEPackage* Load(const void* pDataPtr, FEGameInterface* interfaceRef, FEngine* pEng, bool bLoadObjNames, bool bLoadScrNames, bool bLibrary);
};
