#pragma once
#include <cstring>
#include "FEList.h"

class FEFieldNode : public FENode
{
    int Type;
    unsigned int Size;
    unsigned int Offset;
    unsigned char* pDefault;
public:
    FEFieldNode() : Size(0), Offset(0), pDefault(0) {}
    virtual ~FEFieldNode() { delete[] pDefault; }
    int GetType() const { return Type; }
    void SetType(int value) { Type = value; }
    unsigned int GetSize() const { return Size; }
    void SetSize(unsigned int value) { Size = value; }
    unsigned int GetOffset() const { return Offset; }
    void SetOffset(unsigned int value) { Offset = value; }
    void SetDefault(void* source);
    void GetDefault(void* destination);
    void* GetDefault();
    FEFieldNode* GetNext() const { return static_cast<FEFieldNode*>(FEMinNode::GetNext()); }
    FEFieldNode* GetPrev() const;
};

class FETypeNode : public FENode
{
    FEMinList Fields;
    unsigned int TypeID;
public:
    void InsertField(FEFieldNode* previousField, FEFieldNode* newField);
    void AppendField(FEFieldNode* pField) { Fields.AddTail(pField); UpdateOffsets(); }
    void RemoveField(FEFieldNode* feFieldNode);
    void AddField(const char* name, int type);
    void UpdateOffsets();
    int GetFieldCount() { return static_cast<int>(Fields.GetNumElements()); }
    FEFieldNode* GetField(const char* name);
    FEFieldNode* GetField(int index) { unsigned int current=0; FEMinNode* node=Fields.GetHead(); while(node) { if(current==static_cast<unsigned int>(index)) break; node=node->GetNext(); ++current; } return static_cast<FEFieldNode*>(node); }
    FEFieldNode* GetFirstField() { return static_cast<FEFieldNode*>(Fields.GetHead()); }
    int GetFieldIndex(FEFieldNode* feFieldNode);
    unsigned int GetID() { return TypeID; }
    void SetID(unsigned int value) { TypeID = value; }
    unsigned int GetTypeSize();
    FETypeNode* GetNext() { return static_cast<FETypeNode*>(FEMinNode::GetNext()); }
    FETypeNode* GetPrev();
};

inline void FEFieldNode::SetDefault(void* source)
{
    delete[] pDefault;
    pDefault = 0;
    if (Size != 0) {
        pDefault = new unsigned char[Size];
        std::memcpy(pDefault, source, Size);
    }
}

inline void FETypeNode::UpdateOffsets()
{
    unsigned int offset = 0;
    FEFieldNode* field = static_cast<FEFieldNode*>(Fields.GetHead());
    while (field != 0) {
        unsigned int size = field->GetSize();
        field->SetOffset(offset);
        field = field->GetNext();
        offset += size;
    }
}

inline void FEFieldNode::GetDefault(void* destination)
{
    if (Size != 0 && pDefault != 0)
        std::memcpy(destination, pDefault, Size);
}
