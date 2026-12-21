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
    short Geti16(unsigned int);
    float Getf32(unsigned int index) { return reinterpret_cast<float*>(Data())[index]; }
    FETag* Next() { return reinterpret_cast<FETag*>(Data() + GetSize()); }
};
// PC has one-byte bools (object size 0x50); PS2 names only, not its bool layout.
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
    FEChunk* FindChild(FEChunk*, unsigned int);
    unsigned int GetTypeSize(unsigned int);
    bool ReadTypeSizes();
    bool ReadHeaderChunk();
    bool ReadReferencedPackagesChunk();
    bool ReadLibraryRefsChunk();
    bool ReadResourceChunk();
    bool ReadPackageResponseChunk();
    bool ReadObjectChunk();
    FEObject* CreateObject(unsigned int);
    bool ReadObjectTags(FETag*, unsigned int);
    void ProcessStringTag(FETag*);
    void ProcessImageTag(FETag*);
    void ProcessMultiImageTag(FETag*);
    void ProcessListBoxTag(FETag*);
    void ProcessCodeListBoxTag(FETag*);
    bool ReadScriptTags(FETag*, unsigned int);
    bool ReadMessageResponseTags(FETag*, unsigned int, bool);
    bool ReadMessageTargetListChunk();
    bool FindReferencedObject(unsigned int, FEObject**, FEPackage**);
public:
    FEPackageReader();
    ~FEPackageReader();
    void Reset();
    FEPackage* Load(const void*, FEGameInterface*, FEngine*, bool, bool, bool);
};
