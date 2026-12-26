#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "../Identifiers/Resources.hpp"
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

FEPackageReader::FEPackageReader()
{ Reset(); }

FEPackageReader::~FEPackageReader() {}

bool FEPackageReader::ReadTypeSizes()
{
    FEChunk* end = pChunk->GetLastChunk();
    FEChunk* sizes = pChunk->GetFirstChunk();
    while (sizes->GetID() != FE_CHUNK_TAG_TYPE_SIZES && sizes != end)
        sizes = sizes->GetNext();
    if (sizes->GetID() == FE_CHUNK_TAG_TYPE_SIZES)
    {
        TypeSizeCount = sizes->GetSize() / sizeof(FETypeSize);
        TypeSizeList = reinterpret_cast<FETypeSize*>(sizes->GetData());
    }
    return true;
}

#pragma optimize("s", on)
bool FEPackageReader::ReadLibraryRefsChunk()
{
    FEChunk* references = FindChild(pChunk, FE_CHUNK_TAG_LIBRARY_BINDINGS);
    if (!references)
        return pPack->GetLibraryList().GetNumElements() == 0;
    const unsigned int count = references->GetSize() / sizeof(FELibraryRef);
    if (references->GetSize() != count * sizeof(FELibraryRef))
        return false;
    unsigned int* pData = reinterpret_cast<unsigned int*>(references->GetData());
    pPack->SetNumLibraryRefs(count);
    FELibraryRef* reference = pPack->GetLibraryReference(0);
    for (unsigned int index = 0; index < count; ++index)
    {
        reference[index].ObjGUID = pData[0];
        reference[index].PackNameHash = pData[1];
        reference[index].LibGUID = pData[2];
        pData += 3;
    }
    return true;
}
#pragma optimize("", on)

bool FEPackageReader::ReadResourceChunk()
{
    FEChunk* resources = FindChild(pChunk, FE_CHUNK_TAG_RESOURCE_LIST);
    if (!resources)
        return false;
    FEChunk* names = resources->GetFirstChunk();
    if (names->GetID() != FE_CHUNK_TAG_RESOURCE_NAMES)
        return false;
    FEChunk* requests = names->GetNext();
    if (requests->GetID() != FE_CHUNK_TAG_RESOURCE_REQUESTS)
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

#pragma optimize("s", on)
#pragma inline_depth(1)
bool FEPackageReader::ReadHeaderChunk()
{
    if (pChunk->GetID() != FE_CHUNK_TAG_FRONT_END_NATIVE)
        return false;
    FEChunk* header = pChunk->GetFirstChunk();
    if (header->GetID() != FE_CHUNK_TAG_PACKAGE_HEADER_INT)
        return false;
    unsigned int* data = reinterpret_cast<unsigned int*>(header->GetData());
    if (data[0] < FE_PACKAGE_MIN_VERSION_INT)
        return false;
    pPack = new FEPackage;
    pPack->pCurrentButton = 0;
    ResourceCount = data[2];
    ObjectCount = data[3];
    char* pShortName = reinterpret_cast<char*>(&data[6]);
    char* pFileName = pShortName + data[4];
    pPack->SetName(pShortName);
    pPack->SetFilename(pFileName);
    return true;
}
#pragma inline_depth()
#pragma optimize("", on)

void FEPackageReader::ProcessImageTag(FETag* pTag)
{
    if (pTag->GetID() == FE_CHUNK_TAG_IMAGE_FLAGS)
        static_cast<FEImage*>(pObj)->ImageFlags = pTag->Getu32(0);
}

void FEPackageReader::ProcessMultiImageTag(FETag* pTag)
{
    FEMultiImage* image = static_cast<FEMultiImage*>(pObj);
    switch (pTag->GetID())
    {
    case FE_CHUNK_TAG_TEXTURE1: image->hTexture[0] = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_TEXTURE2: image->hTexture[1] = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_TEXTURE3: image->hTexture[2] = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_TEXTURE_FLAGS1: image->TextureFlags[0] = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_TEXTURE_FLAGS2: image->TextureFlags[1] = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_TEXTURE_FLAGS3: image->TextureFlags[2] = pTag->Getu32(0); break;
    }
}

void FEPackageReader::ProcessStringTag(FETag* pTag)
{
    FEString* string = static_cast<FEString*>(pObj);
    switch (pTag->GetID())
    {
    case FE_CHUNK_TAG_STRING_LENGTH: string->string.SetLength(pTag->Getu32(0)); break;
    case FE_CHUNK_TAG_STRING_TEXT: string->string = reinterpret_cast<const short*>(pTag->Data()); break;
    case FE_CHUNK_TAG_STRING_FORMAT: string->Format = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_STRING_LEADING: string->Leading = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_STRING_MAX_WIDTH: string->MaxWidth = pTag->Getu32(0); break;
    case FE_CHUNK_TAG_STRING_LABEL:
        if (bLoadObjectNames)
            string->SetLabel(reinterpret_cast<const char*>(pTag->Data()));
        break;
    case FE_CHUNK_TAG_STRING_LABEL_HASH: string->SetLabelHash(pTag->Getu32(0)); break;
    }
}

bool FEPackageReader::FindReferencedObject(unsigned int ObjGUID, FEObject** pRefObj, FEPackage** pRefPack)
{
    *pRefObj = 0;
    *pRefPack = 0;
    FELibraryRef* reference = pPack->FindLibraryReference(ObjGUID);
    if (!reference)
        return false;
    *pRefPack = pEngine->FindLibraryPackage(reference->PackNameHash);
    if (!*pRefPack)
        return false;
    *pRefObj = (*pRefPack)->FindObjectByGUID(reference->LibGUID);
    return *pRefObj != 0;
}

bool FEPackageReader::ReadMessageTargetListChunk()
{
    FEChunk* targets = FindChild(pChunk, FE_CHUNK_TAG_EVENT_TARGETS);
    if (targets)
    {
        FETag* tag = reinterpret_cast<FETag*>(targets->GetData());
        FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<char*>(tag) + targets->GetSize());
        unsigned int CurMsgTarg = 0;
        for (; tag < end; tag = tag->Next())
        {
            switch (tag->GetID())
            {
            case FE_CHUNK_TAG_TARGET_COUNT:
                pPack->NumMsgTargets = tag->Getu32(0);
                pPack->pMsgTargets = new FEMsgTargetList[pPack->NumMsgTargets];
                break;
            case FE_CHUNK_TAG_MESSAGE_TARGETS:
            {
                const unsigned int count = tag->GetSize() / 4 - 1;
                unsigned int* data = reinterpret_cast<unsigned int*>(tag->Data());
                pPack->pMsgTargets[CurMsgTarg].SetMsgID(*data++);
                pPack->pMsgTargets[CurMsgTarg].Allocate(count);
                for (unsigned int index = 0; index < count; ++index)
                    pPack->pMsgTargets[CurMsgTarg].AppendTarget(pPack->FindObjectByGUID(data[index]));
                ++CurMsgTarg;
                break;
            }
            }
        }
    }
    return true;
}

bool FEPackageReader::ReadPackageResponseChunk()
{
    FEChunk* responses = FindChild(pChunk, FE_CHUNK_TAG_PACKAGE_RESPONSES);
    if (responses)
        ReadMessageResponseTags(reinterpret_cast<FETag*>(responses->GetData()), responses->GetSize(), true);
    return true;
}

bool FEPackageReader::ReadMessageResponseTags(FETag* pTag, unsigned int length, bool bPackage)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(pTag) + length);
    FEMessageResponse* message = 0;
    FEResponse* response = 0;
    int current = -1;
    for (; pTag < end; pTag = pTag->Next())
    {
        switch (pTag->GetID())
        {
        case FE_CHUNK_TAG_MESSAGE_ID:
        {
            unsigned int id = pTag->Getu32(0);
            message = 0;
            if (!bPackage && bIsReference)
                message = pObj->FindResponse(id);
            if (!message)
            {
                message = new FEMessageResponse;
                message->SetMsgID(id);
                if (bPackage)
                    pPack->AddResponse(message);
                else
                    pObj->Responses.AddTail(message);
            }
            else
                message->PurgeResponses();
            current = -1;
            break;
        }
        case FE_CHUNK_TAG_RESPONSE_COUNT: message->SetCount(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_MESSAGE_ID + 5:
            response = message->GetResponse(++current);
            response->SetID(pTag->Getu32(0));
            break;
        case FE_CHUNK_TAG_RESPONSE_NUMBER: response->SetParam(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_RESPONSE_STRING: response->SetParam(reinterpret_cast<const char*>(pTag->Data())); break;
        case FE_CHUNK_TAG_RESPONSE_TARGET: response->ResponseTarget = pTag->Getu32(0); break;
        }
    }
    return true;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
FEObject* FEPackageReader::CreateObject(unsigned int type)
{
    FEObject* feObject;
    switch (type)
    {
    case FE_None: return 0;
    case FE_String: feObject = new FEString; break;
    case FE_List: feObject = new FEListBox; break;
    case FE_CodeList:
        feObject = new FECodeListBox;
        static_cast<FECodeListBox*>(feObject)->SetGameInterface(pInterface);
        break;
    case FE_Group: feObject = new FEGroup; break;
    case FE_Image: feObject = new FEImage; break;
    case FE_Movie: feObject = new FEMovie; break;
    case FE_ColoredImage: feObject = new FEColoredImage; break;
    case FE_AnimImage: feObject = new FEAnimImage; break;
    case FE_SimpleImage: feObject = new FESimpleImage; break;
    case FE_MultiImage: feObject = new FEMultiImage; break;
    default: feObject = new FEObject; break;
    }
    feObject->Type = static_cast<FEObjType>(type);
    feObject->SetDataSize(GetTypeSize(type));
    return feObject;
}
#pragma inline_depth()
#pragma optimize("", on)

bool FEPackageReader::ReadReferencedPackagesChunk()
{
    FEChunk* references = FindChild(pChunk, FE_CHUNK_TAG_LIBRARY_LIST);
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

FEPackage* FEPackageReader::Load(const void* pDataPtr, FEGameInterface* interface, FEngine* pEng, bool bLoadObjNames, bool bLoadScrNames, bool bLibrary)
{
    FEPackage* pResult = 0;
    Reset();
    bIsLibrary = bLibrary;
    bLoadObjectNames = bLoadObjNames;
    bLoadScriptNames = bLoadScrNames;
    pChunk = reinterpret_cast<FEChunk*>(const_cast<void*>(pDataPtr));
    pInterface = interface;
    pEngine = pEng;
    if (ReadHeaderChunk() && ReadTypeSizes() && ReadReferencedPackagesChunk() &&
        ReadLibraryRefsChunk() && ReadResourceChunk() && ReadObjectChunk() &&
        ReadPackageResponseChunk() && ReadMessageTargetListChunk())
    {
        pPack->bIsLibrary = bIsLibrary;
        if (pPack->Startup(pInterface))
        {
            pResult = pPack;
            pPack = 0;
        }
    }
    delete pPack;
    pPack = 0;
    return pResult;
}

void FEKeyInterp(FEScript* pScript, unsigned char TrackNum, int tTime, FEObject* pOutObj);

void FEPackageReader::ProcessListBoxTag(FETag* pTag)
{
    FEListBox* list = static_cast<FEListBox*>(pObj);
    switch (pTag->GetID())
    {
    case FE_CHUNK_TAG_LIST_DIMENSIONS:
        list->SetNumColumns(pTag->Getu32(0));
        list->SetNumRows(pTag->Getu32(1));
        CurListCell = CurListRow = CurListCol = FE_LIST_BEFORE_FIRST;
        list->SetCurrentColumn(0);
        list->SetCurrentRow(0);
        break;
    case FE_CHUNK_TAG_LIST_AUTO_WRAP: list->SetAutoWrap(pTag->Getu32(0) != 0); break;
    case FE_CHUNK_TAG_LIST_VISIBLE:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetViewDimensions(point);
        break;
    }
    case FE_CHUNK_TAG_LIST_STYLE:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetSelectionSpeed(point);
        break;
    }
    case FE_CHUNK_TAG_LIST_COLUMN:
    {
        FEListEntryData& column = list->mpstColumnData[++CurListCol];
        column.fValue = pTag->Getf32(0);
        column.ulJustification = pTag->Getu32(1);
        break;
    }
    case FE_CHUNK_TAG_LIST_ROW:
    {
        FEListEntryData& row = list->mpstRowData[++CurListRow];
        row.fValue = pTag->Getf32(0);
        row.ulJustification = pTag->Getu32(1);
        break;
    }
    case FE_CHUNK_TAG_CELL_COLOR:
        if (++CurListCell != 0)
            list->IncrementCellByColumn();
        list->SetCellColor(FEColor(pTag->Getu32(0)));
        break;
    case FE_CHUNK_TAG_CELL_STYLE:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        list->SetCellScale(point);
        break;
    }
    case FE_CHUNK_TAG_CELL_RESOURCE: list->SetCellResource(0, 0, pTag->Getu32(0)); break;
    case FE_CHUNK_TAG_CELL_TYPE: list->SetCellType(pTag->Getu32(0)); break;
    case FE_CHUNK_TAG_CELL_TEXT: list->SetCellString(reinterpret_cast<const short*>(pTag->Data())); break;
    case FE_CHUNK_TAG_CELL_IMAGE:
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

void FEPackageReader::ProcessCodeListBoxTag(FETag* pTag)
{
    FECodeListBox* listBox = static_cast<FECodeListBox*>(pObj);
    switch (pTag->GetID())
    {
    case FE_CHUNK_TAG_LIST_INITIALIZE: listBox->Initialize(pTag->Getu32(0), pTag->Getu32(1)); break;
    case FE_CHUNK_TAG_LIST_VISIBLE:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        listBox->SetViewDimensions(point);
        break;
    }
    case FE_CHUNK_TAG_LIST_ALLOCATE_STRINGS: listBox->AllocateStrings(pTag->Getu32(0), pTag->Getu32(1)); break;
    case FE_CHUNK_TAG_LIST_FLAGS:
        listBox->SetFlags(FE_LIST_WRITABLE_FLAGS, false);
        listBox->SetFlags(pTag->Getu32(0) & FE_LIST_WRITABLE_FLAGS, true);
        break;
    case FE_CHUNK_TAG_LIST_JUSTIFICATION:
        listBox->SetCellJustification(0, 0, pTag->Getu32(0), listBox->GetNumVisColumns(), listBox->GetNumVisRows());
        break;
    case FE_CHUNK_TAG_CELL_COLOR:
        listBox->SetCellColor(0, 0, pTag->Getu32(0), listBox->GetNumVisColumns(), listBox->GetNumVisRows());
        break;
    case FE_CHUNK_TAG_CELL_STYLE:
    {
        FEPoint point;
        point.h = pTag->Getf32(0); point.v = pTag->Getf32(1);
        listBox->SetCellScale(0, 0, point, listBox->GetNumVisColumns(), listBox->GetNumVisRows());
        break;
    }
    }
}

#pragma optimize("y", off)
bool FEPackageReader::ReadObjectTags(FETag* pTag, unsigned int Length)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(pTag) + Length);
    bIsReference = false;
    for (; pTag < end; pTag = pTag->Next())
    {
        switch (pTag->GetID())
        {
        case FE_CHUNK_TAG_OBJECT_TYPE: pObj = CreateObject(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_OBJECT_NAME:
            if (bLoadObjectNames)
                pObj->SetName(reinterpret_cast<const char*>(pTag->Data()));
            break;
        case FE_CHUNK_TAG_OBJECT_NAME_HASH: pObj->SetNameHash(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_OBJECT_GUID:
            pObj->GUID = pTag->Getu32(0);
            pObj->NameHash = pTag->Getu32(1);
            pObj->Flags = pTag->Getu32(2);
            pObj->ResourceIndex = static_cast<unsigned short>(pTag->Getu32(3));
            if (pObj->Flags & FF_USES_LIBRARY_OBJECT)
            {
                if (!FindReferencedObject(pObj->GUID, &pRefObj, &pRefPack))
                {
                    delete pObj;
                    pObj = 0;
                    return false;
                }
                bIsReference = true;
                pObj->Flags |= pRefObj->Flags;
                if (pObj->ResourceIndex == RESOURCE_INDEX_NOT_FOUND)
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
            if (pObj->Flags & FF_IS_BUTTON_INT)
                pPack->ButtonMap.SetButton(CurButton++, pObj);
            break;
        case FE_CHUNK_TAG_PARENT:
            if (!pLastParent || pLastParent->GUID != pTag->Getu32(0))
                pLastParent = static_cast<FEGroup*>(pPack->FindObjectByGUID(pTag->Getu32(0)));
            pParent = pLastParent;
            break;
        case FE_CHUNK_TAG_SCRIPT_ARRAY:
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

bool FEPackageReader::ReadObjectChunk()
{
    FEChunk* objects = FindChild(pChunk, FE_CHUNK_TAG_OBJECT_LIST);
    if (!objects)
        return false;
    FEChunk* end = objects->GetLastChunk();
    FEChunk* object = objects->GetFirstChunk();
    if (!object || !end)
        return false;
    while (object->GetID() != FE_CHUNK_TAG_FRONT_END_OBJECT)
    {
        if (object >= end)
            return true;
        if (object->GetID() == FE_CHUNK_TAG_BUTTON)
        {
            ButtonCount = *reinterpret_cast<unsigned int*>(object->GetData());
            pPack->ButtonMap.SetCount(ButtonCount);
        }
        object = object->GetNext();
    }
    for (; object < end; object = object->GetNext())
    {
        FEChunk* childChunk = object->GetFirstChunk();
        FEChunk* subEnd = object->GetLastChunk();
        pObj = 0;
        pParent = 0;
        for (; childChunk < subEnd; childChunk = childChunk->GetNext())
        {
            switch (childChunk->GetID())
            {
            case FE_CHUNK_TAG_OBJECT_DATA:
                if (!ReadObjectTags(reinterpret_cast<FETag*>(childChunk->GetData()), childChunk->GetSize()))
                    return false;
                break;
            case FE_CHUNK_TAG_SCRIPT:
                ReadScriptTags(reinterpret_cast<FETag*>(childChunk->GetData()), childChunk->GetSize());
                break;
            case FE_CHUNK_TAG_MESSAGE_RESPONSE:
                ReadMessageResponseTags(reinterpret_cast<FETag*>(childChunk->GetData()), childChunk->GetSize(), false);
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
            FEScript* script = pObj->FindScript(FE_KEY_INIT_INT);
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

bool FEPackageReader::ReadScriptTags(FETag* pTag, unsigned int length)
{
    FETag* end = reinterpret_cast<FETag*>(reinterpret_cast<unsigned char*>(pTag) + length);
    unsigned int currentTrack = FE_TRACK_BEFORE_FIRST;
    FEScript* script = 0;
    FEKeyTrack* track = 0;
    int runningOffset = 0;
    for (; pTag < end; pTag = pTag->Next())
    {
        switch (pTag->GetID())
        {
        case FE_CHUNK_TAG_SCRIPT_NAME:
            script = new FEScript;
            script->CurTime = 0;
            if (bLoadScriptNames)
                script->SetName(reinterpret_cast<const char*>(pTag->Data()));
            currentTrack = FE_TRACK_BEFORE_FIRST;
            runningOffset = 0;
            break;
        case FE_CHUNK_TAG_SCRIPT_HASH:
            if (!script)
            {
                script = new FEScript;
                script->CurTime = 0;
                currentTrack = FE_TRACK_BEFORE_FIRST;
                runningOffset = 0;
            }
            script->ID = pTag->Getu32(0);
            script->Length = pTag->Geti32(1);
            script->Flags = pTag->Getu32(2);
            script->SetTrackCount(pTag->Geti32(3));
            break;
        case FE_CHUNK_TAG_SCRIPT_CHAIN: script->pChainTo = reinterpret_cast<FEScript*>(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_LIST_ALLOCATE_STRINGS: track = 0; script = pObj->FindScript(pTag->Getu32(0)); break;
        case FE_CHUNK_TAG_STRING_LEADING: script->Length = pTag->Getu32(0); break;
        case FE_CHUNK_TAG_SCRIPT_FLAGS: if (script) script->Flags = pTag->Getu32(0); break;
        case FE_CHUNK_TAG_TRACK_INFO:
            track = &script->pTracks[++currentTrack];
            track->ParamType = pTag->Data()[0];
            track->ParamSize = pTag->Data()[1];
            track->InterpType = pTag->Data()[2];
            track->InterpAction = pTag->Data()[3];
            track->Length = pTag->Getu32(1);
            track->LongOffset = runningOffset;
            runningOffset += track->ParamSize >> 2;
            break;
        case FE_CHUNK_TAG_TRACK_OFFSET: track->LongOffset = pTag->Data()[0]; break;
        case FE_CHUNK_TAG_TRACK_INDEX:
            if (script)
            {
                unsigned short index = pTag->Getu16(0);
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
        case FE_CHUNK_TAG_TRACK_TYPE: if (script) track->InterpType = pTag->Data()[0]; break;
        case FE_CHUNK_TAG_TRACK_ACTION: if (script) track->InterpAction = pTag->Data()[0]; break;
        case FE_CHUNK_TAG_TRACK_BASE:
            track->BaseKey.tTime = pTag->Geti32(0);
            for (unsigned int index = 0; index < static_cast<unsigned int>(track->ParamSize >> 2); ++index)
                reinterpret_cast<unsigned int*>(&track->BaseKey.Val)[index] = pTag->Getu32(index + 1);
            break;
        case FE_CHUNK_TAG_KEY_DATA:
        {
            const unsigned int keySize = track->ParamSize + 4;
            const unsigned int count = pTag->GetSize() / keySize;
            const unsigned int valueCount = keySize / 4 - 1;
            unsigned char* data = pTag->Data();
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
        case FE_CHUNK_TAG_EVENT:
        {
            unsigned int count = pTag->GetSize() / sizeof(FEEvent);
            script->Events.SetCount(count);
            FEEvent* event = &script->Events[0];
            unsigned int* data = reinterpret_cast<unsigned int*>(pTag->Data());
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
    if (script->ID == FE_KEY_INIT_INT)
        pObj->pCurrentScript = script;
    return true;
}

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

FEChunk* FEPackageReader::FindChild(FEChunk* pChunk, unsigned int id)
{
    FEChunk* last = pChunk->GetLastChunk();
    FEChunk* child = pChunk->GetFirstChunk();
    while (child->GetID() != id && child != last)
        child = child->GetNext();
    if (child->GetID() == id) return child;
    return 0;
}

unsigned int FEPackageReader::GetTypeSize(unsigned int TypeID)
{
    for (unsigned int index = 0; index < TypeSizeCount; ++index)
        if (TypeSizeList[index].ID == TypeID)
            return TypeSizeList[index].Size;
    return 0;
}
