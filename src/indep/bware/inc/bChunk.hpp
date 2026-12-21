#pragma once

// PC chunk header reads: ID dword at +0, byte count dword at +4.
class bChunk
{
public:
    unsigned int ID;
    int Size;
    unsigned int GetID();
    // Original bChunk.hpp line168; native read in bValidateChunksRecursive.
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

    // Original bChunk.hpp lines198/199. PC inlined reads at0045D6C1/0045D731.
    int (*GetLoaderFunction())(bChunk*) { return LoaderFunction; }
    int (*GetUnloaderFunction())(bChunk*) { return UnloaderFunction; }

    // Original bChunk.hpp line200. Complete PC0045CA40..0045CA56.
    static unsigned int GetHash(unsigned int id)
    {
        return (id + (id >> 12) + (id >> 6)) & 63u;
    }

    static bChunkLoader* FindLoader(unsigned int id);
    static unsigned int CallLoaders(bChunk* chunks, int size, bool abortOnFailure);
    static unsigned int CallUnloaders(bChunk* chunks, int size, bool abortOnFailure);
};

int bChunkLoaderFunctionNull(bChunk* chunk);

// R07 original bChunk and CARP header accessors.
// Original type FDR19 0x011E43FC; PC aligned headers are16 bytes.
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
    void SetLastAddress(bChunkCarpHeader*);
    void PlatformEndianSwap();
private:
    int mCrpSize;
    int mSectionNumber;
    int mFlags;
    bChunkCarpHeader* mLastAddress;
};

// PC 0x00648215..0x00648217
inline unsigned int bChunk::GetID()
{
    return ID;
}

// PC 0x0064821F..0x00648225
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

// PC 0x0064821F..0x00648225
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

// PC 0x00648225..0x0064822B
inline bool bChunkCarpHeader::IsResolved() const
{
    return (mFlags & 1) != 0;
}

// PC 0x0064824F..0x0064825B
inline void bChunkCarpHeader::SetResolved()
{
    mFlags |= 1;
}

// Complete R26 PC validation boundaries.
bool bValidateChunks(bChunk* first_chunk, int sizeof_chunks);

// R26 full PC 0045CA00..0045CA08.
inline int bChunk::IsNestedChunk()
{
    return static_cast<int>(ID & 0x80000000u);
}

// R26 full PC 0045CA20..0045CA24.
inline int bChunkCarpHeader::GetFlags() const
{
    return mFlags;
}

// R26 full PC 0045CA30..0045CA34.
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
