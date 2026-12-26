#pragma once
class FEChunk
{
    unsigned int ID, Size;
public:
    FEChunk(unsigned int chunkId, unsigned int chunkSize);
    FEChunk();
    unsigned int GetID() { return ID; }
    unsigned int GetSize() { return Size; }
    bool IsNestedChunk();
    bool IsDataChunk();
    unsigned int CountChildren();
    char* GetData() { return reinterpret_cast<char*>(this) + sizeof(*this); }
    FEChunk* GetFirstChunk() { return reinterpret_cast<FEChunk*>(reinterpret_cast<char*>(this) + sizeof(*this)); }
    FEChunk* GetLastChunk() { return reinterpret_cast<FEChunk*>(reinterpret_cast<char*>(this) + Size + sizeof(*this)); }
    FEChunk* GetNext() { return GetLastChunk(); }
};
