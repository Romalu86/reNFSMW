#pragma once
#include "../../src/Identifiers/MemoryFlags.hpp"

class bChunk
{
public:
    unsigned int ID;
    int Size;
    unsigned int GetID();

    int GetSize() { return Size; }
    int IsNestedChunk();
    char* GetData();
    char* GetAlignedData(int alignment);
    int GetAlignedSize(int alignment);
    bChunk* GetFirstChunk();
    bChunk* GetLastChunk();
    bChunk* GetNext();
};

class bChunkLoader
{
public:
    bChunkLoader* Next;
    unsigned int ID;
    int (*LoaderFunction)(bChunk*);
    int (*UnloaderFunction)(bChunk*);

    static bChunkLoader* sLoaderTable[64];
    static unsigned char sNumLoaders[64];

    bChunkLoader(unsigned int id, int (*loader)(bChunk*), int (*unloader)(bChunk*));

    int (*GetLoaderFunction())(bChunk*) { return LoaderFunction; }
    int (*GetUnloaderFunction())(bChunk*) { return UnloaderFunction; }

    static unsigned int GetHash(unsigned int id)
    {
        return (id + (id >> 12) + (id >> 6)) & 63u;
    }

    static bChunkLoader* FindLoader(unsigned int id);
    static unsigned int CallLoaders(bChunk* chunks, int sizeof_chunks, bool abort_on_error);
    static unsigned int CallUnloaders(bChunk* chunks, int sizeof_chunks, bool abort_on_error);
};

int bChunkLoaderFunctionNull(bChunk* chunk);

class bChunkCarpHeader
{
public:
    int GetCarpSize() const;
    int GetSectionNumber() const;
    int GetFlags() const;
    bool IsResolved() const;
    void SetResolved();
    void SetNotResolved();
    bChunkCarpHeader* GetLastAddress() const;
    void SetLastAddress(bChunkCarpHeader* lastAddress);
    void PlatformEndianSwap();
private:
    int mCrpSize;
    int mSectionNumber;
    int mFlags;
    bChunkCarpHeader* mLastAddress;
};

inline unsigned int bChunk::GetID()
{
    return ID;
}

inline char* bChunk::GetData()
{
    return reinterpret_cast<char*>(this + 1);
}

inline bChunk* bChunk::GetFirstChunk()
{
    return this + 1;
}

inline bChunk* bChunk::GetLastChunk()
{
    return reinterpret_cast<bChunk*>(reinterpret_cast<char*>(GetFirstChunk()) + Size);
}

inline bChunk* bChunk::GetNext()
{
    return GetLastChunk();
}

inline char* bChunk::GetAlignedData(int alignment)
{
    return reinterpret_cast<char*>((reinterpret_cast<unsigned int>(GetData()) + alignment - 1) & ~(alignment - 1));
}

inline int bChunk::GetAlignedSize(int alignment)
{
    return static_cast<int>(static_cast<unsigned int>(Size) -
        (reinterpret_cast<unsigned int>(GetAlignedData(alignment)) -
         reinterpret_cast<unsigned int>(GetData())));
}

inline bool bChunkCarpHeader::IsResolved() const
{
    return (mFlags & 1) != 0;
}

inline void bChunkCarpHeader::SetResolved()
{
    mFlags |= 1;
}

bool bValidateChunks(bChunk* first_chunk, int sizeof_chunks);

inline int bChunk::IsNestedChunk()
{
    return static_cast<int>(ID & CHUNK_CONTAINER_BIT);
}

inline int bChunkCarpHeader::GetFlags() const
{
    return mFlags;
}

inline bChunkCarpHeader* bChunkCarpHeader::GetLastAddress() const
{
    return mLastAddress;
}

inline int bChunkCarpHeader::GetCarpSize() const
{
    return mCrpSize;
}

inline int bChunkCarpHeader::GetSectionNumber() const
{
    return mSectionNumber;
}

inline void bChunkCarpHeader::SetLastAddress(bChunkCarpHeader* lastAddress)
{
    mLastAddress = lastAddress;
}
