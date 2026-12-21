#include "../inc/bChunk.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdint>

// Names from PS2 symbols; PC tables at 0090DD48 and 0090DD00 respectively.
#pragma bss_seg(".bss$004")
bChunkLoader* bChunkLoader::sLoaderTable[64];
#pragma bss_seg()
unsigned char bChunkLoader::sNumLoaders[64];

// PC 0045D5F0..0045D5FD.
int bChunkLoaderFunctionNull(bChunk* chunk)
{
    return chunk->ID == 0;
}

// PC 0045D600..0045D64A. These offsets are read directly from the x86 body.
bChunkLoader::bChunkLoader(unsigned int id, int (*loader)(bChunk*), int (*unloader)(bChunk*))
{
    typedef int (*Callback)(bChunk*);
    Callback load = loader;
    const unsigned int chunkID = static_cast<volatile unsigned int&>(id);
    LoaderFunction = load;
    Callback unload = unloader;
    UnloaderFunction = unload;
    const unsigned int high = (chunkID >> 12) + chunkID;
    const unsigned int bucket = ((chunkID >> 6) + high) & 63u;
    ID = chunkID;
    Next = sLoaderTable[bucket];
    sLoaderTable[bucket] = this;
    ++sNumLoaders[bucket];
}

// PC 0045D650..0045D67D.
bChunkLoader* bChunkLoader::FindLoader(unsigned int id)
{
    unsigned int bucket = GetHash(id);
    bChunkLoader* loader = sLoaderTable[bucket];
    while (loader != 0) {
        if (loader->ID == id) return loader;
        loader = loader->Next;
    }
    return 0;
}

// PC 0045D680..0045D6E8.
unsigned int bChunkLoader::CallLoaders(bChunk* chunks, int sizeof_chunks, bool abort_on_error)
{
    unsigned char* current = reinterpret_cast<unsigned char*>(chunks);
    unsigned char* end = current + sizeof_chunks;
    while (current < end) {
        bChunk* chunk = reinterpret_cast<bChunk*>(current);
        unsigned int id = chunk->ID;
        unsigned int bucket = GetHash(id);
        bChunkLoader* loader = sLoaderTable[bucket];
        while (loader != 0 && loader->ID != id) loader = loader->Next;
        if (loader == 0 || loader->GetLoaderFunction()(chunk) == 0) {
            if (abort_on_error) return chunk->ID;
        }
        current += chunk->Size + 8;
    }
    return 0;
}

// PC 0045D6F0..0045D758.
unsigned int bChunkLoader::CallUnloaders(bChunk* chunks, int sizeof_chunks, bool abort_on_error)
{
    unsigned char* current = reinterpret_cast<unsigned char*>(chunks);
    unsigned char* end = current + sizeof_chunks;
    while (current < end) {
        bChunk* chunk = reinterpret_cast<bChunk*>(current);
        unsigned int id = chunk->ID;
        unsigned int bucket = GetHash(id);
        bChunkLoader* loader = sLoaderTable[bucket];
        while (loader != 0 && loader->ID != id) loader = loader->Next;
        if (loader == 0 || loader->GetUnloaderFunction()(chunk) == 0) {
            if (abort_on_error) return chunk->ID;
        }
        current += chunk->Size + 8;
    }
    return 0;
}

// R07 PC 0045D760 | PS2 PlatformEndianSwap__16bChunkCarpHeader.
// The original PC body is RET; its platform-specific no-op is preserved.
void bChunkCarpHeader::PlatformEndianSwap()
{
}

// R26 complete native body 0045D770..0045D822.
bool bValidateChunksRecursive(bChunk* the_chunk, int expected_level_size, int* current_offset, long max_size, bChunk* min_pointer, bChunk* max_pointer)
{
    int current_level_size = 0;
    if (IsBadReadPtr(the_chunk, 1)) return false;
    while (reinterpret_cast<std::uintptr_t>(the_chunk) >= reinterpret_cast<std::uintptr_t>(min_pointer) &&
           reinterpret_cast<std::uintptr_t>(the_chunk) < reinterpret_cast<std::uintptr_t>(max_pointer) &&
           current_level_size < expected_level_size)
    {
        const int chunk_size = the_chunk->GetSize();
        if (static_cast<int>(static_cast<unsigned int>(*current_offset) + static_cast<unsigned int>(chunk_size) + 8u) > max_size)
            return false;
        *current_offset = static_cast<int>(static_cast<unsigned int>(*current_offset) + 8u);
        if (the_chunk->IsNestedChunk())
        {
            const int childSize = the_chunk->Size;
            bChunk* child = reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(the_chunk) + 8);
            if (!bValidateChunksRecursive(child, childSize, current_offset, max_size, min_pointer, max_pointer))
                return false;
        }
        else
            *current_offset = static_cast<int>(static_cast<unsigned int>(*current_offset) + static_cast<unsigned int>(chunk_size));
        current_level_size = static_cast<int>(static_cast<unsigned int>(current_level_size) + static_cast<unsigned int>(chunk_size) + 8u);
        the_chunk = reinterpret_cast<bChunk*>(reinterpret_cast<std::uintptr_t>(the_chunk) +
                                             static_cast<unsigned int>(the_chunk->Size) + 8u);
    }
    return current_level_size == expected_level_size;
}

// R26 complete native body 0045D830..0045D857.
bool bValidateChunks(bChunk* first_chunk, int sizeof_chunks)
{
    int current_offset = 0;
    return bValidateChunksRecursive(first_chunk, sizeof_chunks, &current_offset, sizeof_chunks,
                                   first_chunk, reinterpret_cast<bChunk*>(reinterpret_cast<std::uintptr_t>(first_chunk) +
                                                                         static_cast<unsigned int>(sizeof_chunks)));
}

bChunkLoader bChunkLoaderNull(0x00000000u, bChunkLoaderFunctionNull, bChunkLoaderFunctionNull);
