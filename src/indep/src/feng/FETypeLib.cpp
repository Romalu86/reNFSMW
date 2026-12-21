#include "FEScript.h"
#include "FEKeyTrack.h"
#include "FETypeLib.h"
#include "FEMath.h"
#include "FETypes.h"
#include "../../bware/inc/bware.hpp"

static const char* FEColor1Name = "Top Left";
static const char* FEColor2Name = "Top Right";
static const char* FEColor3Name = "Bottom Right";
static const char* FEColor4Name = "Bottom Left";
static const char* FEFrameNumName = "Frame Number";

FETypeNode* FETypeLib::CreateBaseObjectType(const char* name)
{
    FETypeNode* type = new FETypeNode;
    type->SetName(name);
    type->AddField("Color", 6);
    type->AddField("Pivot", 4);
    type->AddField("Position", 4);
    type->AddField("Rotation", 5);
    type->AddField("Size", 4);

    FEVector3 zero(0.0f, 0.0f, 0.0f);
    FEVector3 size(1.0f, 1.0f, 1.0f);
    FEQuaternion rotation;
    FEColor white(0xffffffff);
    FEFieldNode* field = type->GetFirstField();
    field->SetDefault(&white);
    field = field->GetNext();
    field->SetDefault(&zero);
    field = field->GetNext();
    field->SetDefault(&zero);
    field = field->GetNext();
    field->SetDefault(&rotation);
    field = field->GetNext();
    field->SetDefault(&size);
    return type;
}

FETypeNode* FETypeLib::CreateImageObjectType(const char* name)
{
    FETypeNode* type = CreateBaseObjectType(name);
    type->AddField("Upper Left", 3);
    type->AddField("Lower Right", 3);
    FEVector2 zero(0.0f, 0.0f);
    FEFieldNode* field = type->GetField("Upper Left");
    field->SetDefault(&zero);
    FEVector2 one(1.0f, 1.0f);
    field->GetNext()->SetDefault(&one);
    return type;
}

FETypeNode* FETypeLib::CreateMultiImageObjectType(const char* name)
{
    FETypeNode* type = CreateImageObjectType(name);
    char buffer[32];
    FEVector3 pivot(0.0f, 0.0f, 0.0f);
    FEVector2 topLeft(0.0f, 0.0f);
    FEVector2 bottomRight(1.0f, 1.0f);
    for (int i = 1; i < 4; ++i) {
        bSPrintf(buffer, "Tex %d: Top Left", i);
        type->AddField(buffer, 3);
        type->GetField(buffer)->SetDefault(&topLeft);
    }
    for (int i = 1; i < 4; ++i) {
        bSPrintf(buffer, "Tex %d: Bottom Right", i);
        type->AddField(buffer, 3);
        type->GetField(buffer)->SetDefault(&bottomRight);
    }
    bSPrintf(buffer, "Pivot Rot (Z)");
    type->AddField(buffer, 4);
    type->GetField(buffer)->SetDefault(&pivot);
    return type;
}

bool FETypeLib::Startup()
{
    FETypeNode* type = CreateImageObjectType("Image");
    type->SetID(1);
    AddType(type);

    type = CreateImageObjectType("CBV Image");
    type->AddField(FEColor1Name, 6);
    type->AddField(FEColor2Name, 6);
    type->AddField(FEColor3Name, 6);
    type->AddField(FEColor4Name, 6);
    FEColor white(0xffffffff);
    type->GetField(FEColor1Name)->SetDefault(&white);
    type->GetField(FEColor2Name)->SetDefault(&white);
    type->GetField(FEColor3Name)->SetDefault(&white);
    type->GetField(FEColor4Name)->SetDefault(&white);
    type->SetID(9);
    AddType(type);

    type = CreateImageObjectType("Anim Image");
    type->AddField(FEFrameNumName, 1);
    int defaultFrame = 0;
    type->GetField(FEFrameNumName)->SetDefault(&defaultFrame);
    type->SetID(10);
    AddType(type);

    type = CreateBaseObjectType("Simple Image");
    type->SetID(11);
    AddType(type);
    type = CreateMultiImageObjectType("MultiImage");
    type->SetID(12);
    AddType(type);
    type = CreateBaseObjectType("String");
    type->SetID(2);
    AddType(type);
    type = CreateBaseObjectType("Model");
    type->SetID(3);
    AddType(type);
    type = CreateBaseObjectType("Movie");
    type->SetID(7);
    AddType(type);
    type = CreateBaseObjectType("Effect");
    type->SetID(8);
    AddType(type);
    type = CreateBaseObjectType("List");
    type->SetID(4);
    AddType(type);
    type = CreateBaseObjectType("Group");
    type->SetID(5);
    AddType(type);
    type = CreateBaseObjectType("Code List");
    type->SetID(6);
    AddType(type);
    return true;
}

FETypeNode* FETypeLib::FindType(unsigned int id)
{
    FETypeNode* type = GetFirstType();
    while (type != 0) {
        if (type->GetID() == id)
            return type;
        type = type->GetNext();
    }
    return type;
}

// Original global table declaration; native seven32-bit entries at008F56A8.
extern int FEKeyInterpDefault[7];

// PC 005C3080; FETypeNode pointer overload and complete52-byte FEScript layout.
FEScript* FETypeLib::CreateObjectScript(FETypeNode* pType)
{
    FEScript* script = new FEScript;
    script->SetTrackCount(pType->GetFieldCount());
    int TrackNum = 0;
    int Offset = 0;
    for (FEFieldNode* pField = pType->GetFirstField(); pField; pField = pField->GetNext())
    {
        FEKeyTrack* pTrack = &script->pTracks[TrackNum];
        pTrack->ParamType = static_cast<unsigned char>(pField->GetType());
        pTrack->ParamSize = static_cast<unsigned char>(pField->GetSize());
        pTrack->InterpType = static_cast<unsigned char>(FEKeyInterpDefault[pTrack->ParamType]);
        pTrack->InterpAction = static_cast<unsigned char>(script->Flags & 3);
        pTrack->LongOffset = Offset;
        pTrack->BaseKey.tTime = -1;
        pField->GetDefault(&pTrack->BaseKey.Val);
        Offset += pField->GetSize() >> 2;
        ++TrackNum;
    }
    return script;
}
