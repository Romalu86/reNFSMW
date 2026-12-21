#include "FETypeNode.h"
#include "FEKeyTrack.h"
#include "FEngStandard.h"
#include "FECodeListBox.h"
#include "FEMovie.h"
#include "FESimpleImage.h"
#include "FEColoredImage.h"
#include "FEAnimImage.h"
#include "FEMultiImage.h"
#include "FEImage.h"
#include "FEString.h"
#include "FEGroup.h"
#include "FEngine.h"
#include "FEChunk.h"
#include "FEPackageReader.h"

struct FETypeSize { unsigned int ID, Size; };

// PC 005B8D10 | PS2 __15FEPackageReader
FEPackageReader::FEPackageReader()
{ Reset(); }

FEPackageReader::~FEPackageReader() {}

// PC 005B2320 | PS2 ReadTypeSizes__15FEPackageReader
bool FEPackageReader::ReadTypeSizes()
{
    FEChunk* end = pChunk->GetLastChunk();
    FEChunk* sizes = pChunk->GetFirstChunk();
    while (sizes->GetID() != 0x53707954 && sizes != end)
        sizes = sizes->GetNext();
    if (sizes->GetID() == 0x53707954)
    {
        TypeSizeCount = sizes->GetSize() / sizeof(FETypeSize);
        TypeSizeList = reinterpret_cast<FETypeSize*>(sizes->GetData());
    }
    return true;
}

// PC 005B2380 | PS2 ReadLibraryRefsChunk__15FEPackageReader
#pragma optimize("s", on)
bool FEPackageReader::ReadLibraryRefsChunk()
{
    FEChunk* references = FindChild(pChunk, 0x5262694C);
    if (!references)
        return pPack->GetLibraryList().GetNumElements() == 0;
    const unsigned int count = references->GetSize() / sizeof(FELibraryRef);
    if (references->GetSize() != count * sizeof(FELibraryRef))
        return false;
    unsigned int* data = reinterpret_cast<unsigned int*>(references->GetData());
    pPack->SetNumLibraryRefs(count);
    FELibraryRef* reference = pPack->GetLibraryReference(0);
    for (unsigned int index = 0; index < count; ++index)
    {
        reference[index].ObjGUID = data[0];
        reference[index].PackNameHash = data[1];
        reference[index].LibGUID = data[2];
        data += 3;
    }
    return true;
}
#pragma optimize("", on)

// PC 005B2420 | PS2 ReadResourceChunk__15FEPackageReader
bool FEPackageReader::ReadResourceChunk()
{
    FEChunk* resources = FindChild(pChunk, 0xCC736552);
    if (!resources)
        return false;
    FEChunk* names = resources->GetFirstChunk();
    if (names->GetID() != 0x6D4E7352)
        return false;
    FEChunk* requests = names->GetNext();
    if (requests->GetID() != 0x71527352)
        return false;
    unsigned int* data = reinterpret_cast<unsigned int*>(requests->GetData());
    const unsigned int count = *data++;
    pPack->NumRequests = count;
    if (count)
    {
        pPack->pRequests = new FEResourceRequest[count];
        pPack->pResourceNames = new char[names->GetSize()];
        for (unsigned int index = 0; index < count; ++index)
        {
            pPack->pRequests[index].ID = data[0];
            pPack->pRequests[index].pFilename = reinterpret_cast<const char*>(data[1]);
            pPack->pRequests[index].Type = data[2];
            pPack->pRequests[index].Flags = data[3];
            pPack->pRequests[index].Handle = data[4];
            pPack->pRequests[index].UserParam = data[5];
            data += 6;
        }
        FEngMemCpy(pPack->pResourceNames, names->GetData(), names->GetSize());
        for (unsigned int index = 0; index < count; ++index)
            pPack->pRequests[index].pFilename = pPack->pResourceNames + reinterpret_cast<unsigned int>(pPack->pRequests[index].pFilename);
    }
    return true;
}

// PC 005BC710 | PS2 ReadHeaderChunk__15FEPackageReader
#pragma optimize("s", on)
#pragma inline_depth(1)
bool FEPackageReader::ReadHeaderChunk()
{
    if (pChunk->GetID() != 0xE76E4546)
        return false;
    FEChunk* header = pChunk->GetFirstChunk();
    if (header->GetID() != 0x64486B50)
        return false;
    unsigned int* data = reinterpret_cast<unsigned int*>(header->GetData());
    if (data[0] < 0x20000)
        return false;
    pPack = new FEPackage;
    pPack->pCurrentButton = 0;
    ResourceCount = data[2];
    ObjectCount = data[3];
    char* name = reinterpret_cast<char*>(&data[6]);
    char* filename = name + data[4];
    pPack->SetName(name);
    pPack->SetFilename(filename);
    return true;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 005B2580 | PS2 ProcessImageTag__15FEPackageReaderP5FETag
void FEPackageReader::ProcessImageTag(FETag* tag)
{
    if (tag->GetID() == 0x6649)
        static_cast<FEImage*>(pObj)->ImageFlags = tag->Getu32(0);
}

// PC 005B25A0 | PS2 ProcessMultiImageTag__15FEPackageReaderP5FETag
void FEPackageReader::ProcessMultiImageTag(FETag* tag)
{
    FEMultiImage* image = static_cast<FEMultiImage*>(pObj);
    switch (tag->GetID())
    {
    case 0x314D: image->hTexture[0] = tag->Getu32(0); break;
    case 0x324D: image->hTexture[1] = tag->Getu32(0); break;
    case 0x334D: image->hTexture[2] = tag->Getu32(0); break;
    case 0x614D: image->TextureFlags[0] = tag->Getu32(0); break;
    case 0x624D: image->TextureFlags[1] = tag->Getu32(0); break;
    case 0x634D: image->TextureFlags[2] = tag->Getu32(0); break;
    }
}

// PC 005BF060 | PS2 ProcessStringTag__15FEPackageReaderP5FETag
void FEPackageReader::ProcessStringTag(FETag* pTag)
{
    FEString* string = static_cast<FEString*>(pObj);
    switch (pTag->GetID())
    {
    case 0x6253: string->string.SetLength(pTag->Getu32(0)); break;
    case 0x7453: string->string = reinterpret_cast<const short*>(pTag->Data()); break;
    case 0x6A53: string->Format = pTag->Getu32(0); break;
    case 0x6C53: string->Leading = pTag->Getu32(0); break;
    case 0x7753: string->MaxWidth = pTag->Getu32(0); break;
    case 0x4C53:
        if (bLoadObjectNames)
            string->SetLabel(reinterpret_cast<const char*>(pTag->Data()));
        break;
    case 0x4853: string->SetLabelHash(pTag->Getu32(0)); break;
    }
}

// PC 005B8F20 | PS2 FindReferencedObject__15FEPackageReaderUiPP8FEObjectPP9FEPackage
bool FEPackageReader::FindReferencedObject(unsigned int guid, FEObject** object, FEPackage** package)
{
    *object = 0;
    *package = 0;
    FELibraryRef* reference = pPack->FindLibraryReference(guid);
    if (!reference)
        return false;
    *package = pEngine->FindLibraryPackage(reference->PackNameHash);
    if (!*package)
        return false;
    *object = (*package)->FindObjectByGUID(reference->LibGUID);
    return *object != 0;
}

// PC 005B8D40 | PS2 ReadMessageTargetListChunk__15FEPackageReader
bool FEPackageReader::ReadMessageTargetListChunk()
{
    FEChunk* targets = FindChild(pChunk, 0x67726154);
    if (targets)
    {
        FETag* tag = reinterpret_cast<FETag*>(targets->GetData());
        FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<char*>(tag) + targets->GetSize());
        unsigned int current = 0;
        for (; tag < end; tag = tag->Next())
        {
            switch (tag->GetID())
            {
            case 0x6354:
                pPack->NumMsgTargets = tag->Getu32(0);
                pPack->pMsgTargets = new FEMsgTargetList[pPack->NumMsgTargets];
                break;
            case 0x744D:
            {
                const unsigned int count = tag->GetSize() / 4 - 1;
                unsigned int* data = reinterpret_cast<unsigned int*>(tag->Data());
                pPack->pMsgTargets[current].SetMsgID(*data++);
                pPack->pMsgTargets[current].Allocate(count);
                for (unsigned int index = 0; index < count; ++index)
                    pPack->pMsgTargets[current].AppendTarget(pPack->FindObjectByGUID(data[index]));
                ++current;
                break;
            }
            }
        }
    }
    return true;
}

// PC 005C35B0 | PS2 ReadPackageResponseChunk__15FEPackageReader
bool FEPackageReader::ReadPackageResponseChunk()
{
    FEChunk* responses = FindChild(pChunk, 0x52676B50);
    if (responses)
        ReadMessageResponseTags(reinterpret_cast<FETag*>(responses->GetData()), responses->GetSize(), true);
    return true;
}

// PC 005C2C40 | PS2 ReadMessageResponseTags__15FEPackageReaderP5FETagUib
bool FEPackageReader::ReadMessageResponseTags(FETag* tag, unsigned int length, bool package)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(tag) + length);
    FEMessageResponse* message = 0;
    FEResponse* response = 0;
    int current = -1;
    for (; tag < end; tag = tag->Next())
    {
        switch (tag->GetID())
        {
        case 0x694D:
        {
            unsigned int id = tag->Getu32(0);
            message = 0;
            if (!package && bIsReference)
                message = pObj->FindResponse(id);
            if (!message)
            {
                message = new FEMessageResponse;
                message->SetMsgID(id);
                if (package)
                    pPack->AddResponse(message);
                else
                    pObj->Responses.AddTail(message);
            }
            else
                message->PurgeResponses();
            current = -1;
            break;
        }
        case 0x434D: message->SetCount(tag->Getu32(0)); break;
        case 0x694D + 5:
            response = message->GetResponse(++current);
            response->SetID(tag->Getu32(0));
            break;
        case 0x7552: response->SetParam(tag->Getu32(0)); break;
        case 0x7352: response->SetParam(reinterpret_cast<const char*>(tag->Data())); break;
        case 0x7452: response->ResponseTarget = tag->Getu32(0); break;
        }
    }
    return true;
}

// PC 005BEE70 | PS2 CreateObject__15FEPackageReaderUi
#pragma optimize("s", on)
#pragma inline_depth(1)
FEObject* FEPackageReader::CreateObject(unsigned int type)
{
    FEObject* object;
    switch (type)
    {
    case FE_None: return 0;
    case FE_String: object = new FEString; break;
    case FE_List: object = new FEListBox; break;
    case FE_CodeList:
        object = new FECodeListBox;
        static_cast<FECodeListBox*>(object)->SetGameInterface(pInterface);
        break;
    case FE_Group: object = new FEGroup; break;
    case FE_Image: object = new FEImage; break;
    case FE_Movie: object = new FEMovie; break;
    case FE_ColoredImage: object = new FEColoredImage; break;
    case FE_AnimImage: object = new FEAnimImage; break;
    case FE_SimpleImage: object = new FESimpleImage; break;
    case FE_MultiImage: object = new FEMultiImage; break;
    default: object = new FEObject; break;
    }
    object->Type = static_cast<FEObjType>(type);
    object->SetDataSize(GetTypeSize(type));
    return object;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 005C5180 | PS2 ReadReferencedPackagesChunk__15FEPackageReader
bool FEPackageReader::ReadReferencedPackagesChunk()
{
    FEChunk* references = FindChild(pChunk, 0x4C62694C);
    if (!references)
        return true;
    unsigned int* data = reinterpret_cast<unsigned int*>(references->GetData());
    char* names = reinterpret_cast<char*>(data);
    const unsigned int count = *data++;
    FEList& libraries = pPack->GetLibraryList();
    for (unsigned int index = 0; index < count; ++index)
    {
        FENode* node = new FENode;
        node->SetName(names + data[index]);
        libraries.AddTail(node);
    }
    for (FENode* node = libraries.GetHead(); node; node = node->GetNext())
    {
        FEPackage* library = pEngine->FindLibraryPackage(node->GetNameHash());
        if (!library)
        {
            bool remove;
            unsigned char* allocation;
            unsigned char* packageData = pInterface->GetPackageData(node->GetName(), &allocation, remove);
            if (!packageData)
                return false;
            library = pEngine->LoadPackage(packageData, true);
            if (remove)
                delete[] allocation;
            if (!library)
                return false;
            pInterface->PackageWasLoaded(library);
            library->SetPriority(1);
            pEngine->AddToLibraryList(library);
        }
        else
            library->SetPriority(library->GetPriority() + 1);
    }
    return true;
}

// PC 005C4CB0 | PS2 Load__15FEPackageReaderPCvP15FEGameInterfaceP7FEnginebbb
FEPackage* FEPackageReader::Load(const void* data, FEGameInterface* interface, FEngine* engine, bool objectNames, bool scriptNames, bool library)
{
    FEPackage* result = 0;
    Reset();
    bIsLibrary = library;
    bLoadObjectNames = objectNames;
    bLoadScriptNames = scriptNames;
    pChunk = reinterpret_cast<FEChunk*>(const_cast<void*>(data));
    pInterface = interface;
    pEngine = engine;
    if (ReadHeaderChunk() && ReadTypeSizes() && ReadReferencedPackagesChunk() &&
        ReadLibraryRefsChunk() && ReadResourceChunk() && ReadObjectChunk() &&
        ReadPackageResponseChunk() && ReadMessageTargetListChunk())
    {
        pPack->bIsLibrary = bIsLibrary;
        if (pPack->Startup(pInterface))
        {
            result = pPack;
            pPack = 0;
        }
    }
    delete pPack;
    pPack = 0;
    return result;
}

void FEKeyInterp(FEScript*, unsigned char, int, FEObject*);

// PC 005BC790 | PS2 ProcessListBoxTag__15FEPackageReaderP5FETag
void FEPackageReader::ProcessListBoxTag(FETag* pTag)
{
    FEListBox* list = static_cast<FEListBox*>(pObj);
    switch (pTag->GetID())
    {
    case 0x644C:
        list->SetNumColumns(pTag->Getu32(0));
        list->SetNumRows(pTag->Getu32(1));
        CurListCell = CurListRow = CurListCol = 0xFFFFFFFF;
        list->SetCurrentColumn(0);
        list->SetCurrentRow(0);
        break;
    case 0x774C: list->SetAutoWrap(pTag->Getu32(0) != 0); break;
    case 0x764C:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetViewDimensions(point);
        break;
    }
    case 0x734C:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetSelectionSpeed(point);
        break;
    }
    case 0x634C:
    {
        FEListEntryData& column = list->mpstColumnData[++CurListCol];
        column.fValue = pTag->Getf32(0);
        column.ulJustification = pTag->Getu32(1);
        break;
    }
    case 0x724C:
    {
        FEListEntryData& row = list->mpstRowData[++CurListRow];
        row.fValue = pTag->Getf32(0);
        row.ulJustification = pTag->Getu32(1);
        break;
    }
    case 0x6343:
        if (++CurListCell != 0)
            list->IncrementCellByColumn();
        list->SetCellColor(FEColor(pTag->Getu32(0)));
        break;
    case 0x7343:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetCellScale(point);
        break;
    }
    case 0x7243: list->SetCellResource(0, 0, pTag->Getu32(0)); break;
    case 0x5443: list->SetCellType(pTag->Getu32(0)); break;
    case 0x7443: list->SetCellString(reinterpret_cast<const short*>(pTag->Data())); break;
    case 0x6943:
    {
        const float left=pTag->Getf32(0);
        const float top=pTag->Getf32(1);
        const float right=pTag->Getf32(2);
        const float bottom=pTag->Getf32(3);
        const FERect rectangle(left,top,right,bottom);
        list->SetCellUV(rectangle);
        break;
    }
    }
}

// PC 005BC9B0 | PS2 ProcessCodeListBoxTag__15FEPackageReaderP5FETag
void FEPackageReader::ProcessCodeListBoxTag(FETag* pTag)
{
    FECodeListBox* list = static_cast<FECodeListBox*>(pObj);
    switch (pTag->GetID())
    {
    case 0x444C: list->Initialize(pTag->Getu32(0), pTag->Getu32(1)); break;
    case 0x764C:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetViewDimensions(point);
        break;
    }
    case 0x4953: list->AllocateStrings(pTag->Getu32(0), pTag->Getu32(1)); break;
    case 0x744C:
        list->SetFlags(0xFFFFFFFE, false);
        list->SetFlags(pTag->Getu32(0) & 0xFFFFFFFE, true);
        break;
    case 0x6A4C:
        list->SetCellJustification(0, 0, pTag->Getu32(0), list->GetNumVisColumns(), list->GetNumVisRows());
        break;
    case 0x6343:
        list->SetCellColor(0, 0, pTag->Getu32(0), list->GetNumVisColumns(), list->GetNumVisRows());
        break;
    case 0x7343:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetCellScale(0, 0, point, list->GetNumVisColumns(), list->GetNumVisRows());
        break;
    }
    }
}

// PC 005C4670 | PS2 ReadObjectTags__15FEPackageReaderP5FETagUi
#pragma optimize("y", off)
bool FEPackageReader::ReadObjectTags(FETag* pTag, unsigned int Length)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(pTag) + Length);
    bIsReference = false;
    for (; pTag < end; pTag = pTag->Next())
    {
        switch (pTag->GetID())
        {
        case 0x744F: pObj = CreateObject(pTag->Getu32(0)); break;
        case 0x6E4F:
            if (bLoadObjectNames)
                pObj->SetName(reinterpret_cast<const char*>(pTag->Data()));
            break;
        case 0x684F: pObj->SetNameHash(pTag->Getu32(0)); break;
        case 0x504F:
            pObj->GUID = pTag->Getu32(0);
            pObj->NameHash = pTag->Getu32(1);
            pObj->Flags = pTag->Getu32(2);
            pObj->ResourceIndex = static_cast<unsigned short>(pTag->Getu32(3));
            if (pObj->Flags & 0x100000)
            {
                if (!FindReferencedObject(pObj->GUID, &pRefObj, &pRefPack))
                {
                    delete pObj;
                    pObj = 0;
                    return false;
                }
                bIsReference = true;
                pObj->Flags |= pRefObj->Flags;
                if (pObj->ResourceIndex == 0xFFFF)
                {
                    pObj->Handle = pRefObj->Handle;
                    pObj->UserParam = pRefObj->UserParam;
                }
                FEObject* copy;
                if (pRefObj->Type != FE_Group)
                    copy = pRefObj->Clone(true);
                else
                    copy = new FEGroup(static_cast<const FEGroup&>(*pRefObj), false, true);
                copy->GUID = pObj->GUID;
                copy->NameHash = pObj->NameHash;
                copy->Flags = pObj->Flags;
                copy->ResourceIndex = pObj->ResourceIndex;
                copy->Handle = pObj->Handle;
                copy->UserParam = pObj->UserParam;
                delete pObj;
                pObj = copy;
                for (FEScript* script = pObj->GetFirstScript(); script; script = script->GetNext())
                    if (script->pChainTo)
                        script->pChainTo = reinterpret_cast<FEScript*>(script->pChainTo->ID);
            }
            if (pObj->Flags & 0x10000000)
                pPack->ButtonMap.SetButton(CurButton++, pObj);
            break;
        case 0x4150:
            if (!pLastParent || pLastParent->GUID != pTag->Getu32(0))
                pLastParent = static_cast<FEGroup*>(pPack->FindObjectByGUID(pTag->Getu32(0)));
            pParent = pLastParent;
            break;
        case 0x4153:
            for (unsigned int index = 0; index < pTag->GetSize() / 4U; ++index)
                reinterpret_cast<unsigned int*>(pObj->pData)[index] = pTag->Getu32(index);
            break;
        default:
            if (pObj)
            {
                switch (pObj->Type)
                {
                case FE_String: ProcessStringTag(pTag); break;
                case FE_List: ProcessListBoxTag(pTag); break;
                case FE_CodeList: ProcessCodeListBoxTag(pTag); break;
                case FE_Image:
                case FE_AnimImage:
                case FE_ColoredImage: ProcessImageTag(pTag); break;
                case FE_MultiImage: ProcessImageTag(pTag); ProcessMultiImageTag(pTag); break;
                default: break;
                }
            }
            break;
        }
    }
    return true;
}
#pragma optimize("", on)

// PC 005C4A30 | PS2 ReadObjectChunk__15FEPackageReader
bool FEPackageReader::ReadObjectChunk()
{
    FEChunk* objects = FindChild(pChunk, 0xCC6A624F);
    if (!objects)
        return false;
    FEChunk* end = objects->GetLastChunk();
    FEChunk* object = objects->GetFirstChunk();
    if (!object || !end)
        return false;
    while (object->GetID() != 0xEA624F46)
    {
        if (object >= end)
            return true;
        if (object->GetID() == 0x6E747542)
        {
            ButtonCount = *reinterpret_cast<unsigned int*>(object->GetData());
            pPack->ButtonMap.SetCount(ButtonCount);
        }
        object = object->GetNext();
    }
    for (; object < end; object = object->GetNext())
    {
        FEChunk* sub = object->GetFirstChunk();
        FEChunk* subEnd = object->GetLastChunk();
        pObj = 0;
        pParent = 0;
        for (; sub < subEnd; sub = sub->GetNext())
        {
            switch (sub->GetID())
            {
            case 0x446A624F:
                if (!ReadObjectTags(reinterpret_cast<FETag*>(sub->GetData()), sub->GetSize()))
                    return false;
                break;
            case 0x70726353:
                ReadScriptTags(reinterpret_cast<FETag*>(sub->GetData()), sub->GetSize());
                break;
            case 0x5267734D:
                ReadMessageResponseTags(reinterpret_cast<FETag*>(sub->GetData()), sub->GetSize(), false);
                break;
            }
        }
        if (pObj)
        {
            if (pObj->Type == FE_List)
                static_cast<FEListBox*>(pObj)->RecalculateCummulative();
            else if (pObj->Type == FE_CodeList)
                static_cast<FECodeListBox*>(pObj)->FillAllCells();
            for (FEScript* script = pObj->GetFirstScript(); script; script = script->GetNext())
                if (script->pChainTo)
                    script->pChainTo = pObj->FindScript(reinterpret_cast<unsigned int>(script->pChainTo));
            FEScript* script = pObj->FindScript(0x001744B3);
            pObj->SetCurrentScript(script);
            script->CurTime = 0;
            if (!bIsLibrary)
                for (unsigned char index = 0; index < script->TrackCount; ++index)
                    FEKeyInterp(script, index, 0, pObj);
            if (pParent)
                pParent->AddObject(pObj);
            else
                pPack->AddObject(pObj);
        }
    }
    return true;
}

// PC 005C3610 | PS2 ReadScriptTags__15FEPackageReaderP5FETagUi
bool FEPackageReader::ReadScriptTags(FETag* tag, unsigned int length)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(tag) + length);
    unsigned int currentTrack = 0xFFFFFFFF;
    FEScript* script = 0;
    FEKeyTrack* track = 0;
    int runningOffset = 0;
    for (; tag < end; tag = tag->Next())
    {
        switch (tag->GetID())
        {
        case 0x6E53:
            script = new FEScript;
            script->CurTime = 0;
            if (bLoadScriptNames)
                script->SetName(reinterpret_cast<const char*>(tag->Data()));
            currentTrack = 0xFFFFFFFF;
            runningOffset = 0;
            break;
        case 0x6853:
            if (!script)
            {
                script = new FEScript;
                script->CurTime = 0;
                currentTrack = 0xFFFFFFFF;
                runningOffset = 0;
            }
            script->ID = tag->Getu32(0);
            script->Length = tag->Geti32(1);
            script->Flags = tag->Getu32(2);
            script->SetTrackCount(tag->Geti32(3));
            break;
        case 0x6353: script->pChainTo = reinterpret_cast<FEScript*>(tag->Getu32(0)); break;
        case 0x4953: track = 0; script = pObj->FindScript(tag->Getu32(0)); break;
        case 0x6C53: script->Length = tag->Getu32(0); break;
        case 0x6653: if (script) script->Flags = tag->Getu32(0); break;
        case 0x4946:
            track = &script->pTracks[++currentTrack];
            track->ParamType = tag->Data()[0];
            track->ParamSize = tag->Data()[1];
            track->InterpType = tag->Data()[2];
            track->InterpAction = tag->Data()[3];
            track->Length = tag->Getu32(1);
            track->LongOffset = runningOffset;
            runningOffset += track->ParamSize >> 2;
            break;
        case 0x6F54: track->LongOffset = tag->Data()[0]; break;
        case 0x6954:
            if (script)
            {
                unsigned short index = tag->Getu16(0);
                track = script->FindTrack(static_cast<FEKeyTrack_Indices>(index));
                if (!track)
                {
                    FEKeyTrack* replacement = new FEKeyTrack[script->TrackCount + 1];
                    FETypeNode* type = pEngine->GetTypeLib().FindType(pObj->Type);
                    FEFieldNode* field = type->GetField(index);
                    unsigned int sourceIndex = 0;
                    FEKeyTrack* source = script->pTracks;
                    for (unsigned int targetIndex = 0; targetIndex <= script->TrackCount; ++targetIndex)
                    {
                        if (source && sourceIndex < script->TrackCount &&
                            (!field || source[sourceIndex].LongOffset < static_cast<int>(field->GetOffset()) / 4))
                            replacement[targetIndex] = source[sourceIndex++];
                        else
                        {
                            track = &replacement[targetIndex];
                            track->ParamType = static_cast<unsigned char>(field->GetType());
                            track->ParamSize = static_cast<unsigned char>(field->GetSize());
                            track->InterpType = 1;
                            track->InterpAction = 0;
                            track->Length = script->Length;
                            track->LongOffset = field->GetOffset() >> 2;
                            field = 0;
                        }
                    }
                    delete[] script->pTracks;
                    script->pTracks = replacement;
                    ++script->TrackCount;
                }
            }
            break;
        case 0x7454: if (script) track->InterpType = tag->Data()[0]; break;
        case 0x6154: if (script) track->InterpAction = tag->Data()[0]; break;
        case 0x6254:
            track->BaseKey.tTime = tag->Geti32(0);
            for (unsigned int index = 0; index < static_cast<unsigned int>(track->ParamSize >> 2); ++index)
                reinterpret_cast<unsigned int*>(&track->BaseKey.Val)[index] = tag->Getu32(index + 1);
            break;
        case 0x644B:
        {
            const unsigned int keySize = track->ParamSize + 4;
            const unsigned int count = tag->GetSize() / keySize;
            const unsigned int valueCount = keySize / 4 - 1;
            unsigned char* data = tag->Data();
            unsigned int current = 0;
            if (track->IsReference())
                track->DeltaKeys.ReferenceList(0);
            do
            {
                FEKeyNode* key = current ? new FEKeyNode : &track->BaseKey;
                unsigned int* source = reinterpret_cast<unsigned int*>(data);
                key->tTime = static_cast<int>(*source);
                for (unsigned int index = 0; index < valueCount; ++index)
                    reinterpret_cast<unsigned int*>(&key->Val)[index] = source[index + 1];
                if (current)
                    track->DeltaKeys.AddTail(key);
                ++current;
                data += keySize;
            } while (current < count);
            break;
        }
        case 0x5645:
        {
            unsigned int count = tag->GetSize() / sizeof(FEEvent);
            script->Events.SetCount(count);
            FEEvent* event = &script->Events[0];
            unsigned int* data = reinterpret_cast<unsigned int*>(tag->Data());
            do
            {
                event->EventID = data[0];
                event->Target = data[1];
                event->tTime = data[2];
                data += 3;
                ++event;
            } while (--count);
            break;
        }
        }
    }
    if (!bIsReference)
        pObj->Scripts.AddTail(script);
    if (script->ID == 0x001744B3)
        pObj->pCurrentScript = script;
    return true;
}

// PC 005B8D12 | PS2 Reset__15FEPackageReader
void FEPackageReader::Reset()
{
    pChunk = 0;
    pPack = 0;
    pObj = 0;
    pParent = 0;
    pLastParent = 0;
    TypeSizeCount = 0;
    TypeSizeList = 0;
    ObjectCount = 0;
    ResourceCount = 0;
    CurButton = 0;
    ButtonCount = 0;
}

// PC 005B2320 | PS2 FindChild__15FEPackageReaderP7FEChunkUi
FEChunk* FEPackageReader::FindChild(FEChunk* parent, unsigned int id)
{
    FEChunk* last = parent->GetLastChunk();
    FEChunk* child = parent->GetFirstChunk();
    while (child->GetID() != id && child != last)
        child = child->GetNext();
    if (child->GetID() == id) return child;
    return 0;
}

// PC 005BEFD1 | PS2 GetTypeSize__15FEPackageReaderUi
unsigned int FEPackageReader::GetTypeSize(unsigned int type)
{
    for (unsigned int index = 0; index < TypeSizeCount; ++index)
        if (TypeSizeList[index].ID == type)
            return TypeSizeList[index].Size;
    return 0;
}
