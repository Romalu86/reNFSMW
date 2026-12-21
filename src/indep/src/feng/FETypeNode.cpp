#include "FETypeNode.h"
#include <cstring>
#include "../../bware/inc/bware.hpp"

extern unsigned int FEKeyTypeSize[7];



#pragma inline_depth(0)
#pragma optimize("y", off)
void FETypeNode::AddField(const char* fieldName, int type)
{
    FEFieldNode* field = new FEFieldNode;
    field->SetName(fieldName);
    field->SetType(type);
    field->SetSize(FEKeyTypeSize[type]);
    AppendField(field);
}
#pragma optimize("", on)
#pragma inline_depth()



unsigned int FETypeNode::GetTypeSize()
{
    unsigned int size = 0;
    FEFieldNode* field = static_cast<FEFieldNode*>(Fields.GetHead());
    while (field != 0) {
        size += field->GetSize();
        field = field->GetNext();
    }
    return size;
}

FEFieldNode* FETypeNode::GetField(const char* fieldName)
{
    FEFieldNode* field = static_cast<FEFieldNode*>(Fields.GetHead());
    while (field != 0) {
        if (bStrICmp(field->GetName(), fieldName) == 0)
            break;
        field = field->GetNext();
    }
    return field;
}
