#include "FEngStandard.h"
#pragma once
class FEObject;
struct SFERadixKey { FEObject* pobObject; unsigned int ulKey; };
template<int N> class FEObjectSorter
{
    unsigned int mulNumObjects;
    SFERadixKey mastFinalList[N];
    SFERadixKey mastScratchList[N];
public:
    FEObjectSorter() : mulNumObjects(0) {}
    void Zero();
    void AddObject(FEObject*, float depth);
    unsigned int GetNumObjects() { return mulNumObjects; }
    SFERadixKey* GetListPtr() { return mastFinalList; }
    void SortObjects();
};

template<int N> void FEObjectSorter<N>::Zero()
{ mulNumObjects = 0; }

template<int N> void FEObjectSorter<N>::AddObject(FEObject* object, float depth)
{
    mastFinalList[mulNumObjects].pobObject = object;
    mastFinalList[mulNumObjects].ulKey = *reinterpret_cast<unsigned int*>(&depth);
    ++mulNumObjects;
}

// PC 005B3850 | PS2 SortObjects__t14FEObjectSorter1i1024
template<int N> void FEObjectSorter<N>::SortObjects()
{
    SFERadixKey* source = mastFinalList;
    SFERadixKey* target = mastScratchList;
    int counts[256];
    int indices[256];
    int bytes = static_cast<int>(mulNumObjects << 3);
    for (int pass = 0; pass < 4; ++pass)
    {
        FEngMemSet(counts, 0, sizeof(counts));
        unsigned char* key = reinterpret_cast<unsigned char*>(source) + 4 + pass;
        for (int offset = 0; offset < bytes; offset += 8)
            ++counts[key[offset]];
        indices[0] = 0;
        for (int i = 0; i < 255; ++i)
            indices[i + 1] = indices[i] + counts[i];
        for (int i = 0; i < static_cast<int>(mulNumObjects); ++i)
        {
            unsigned char bucket = key[i * 8];
            target[indices[bucket]].pobObject = source[i].pobObject;
            target[indices[bucket]].ulKey = source[i].ulKey;
            ++indices[bucket];
        }
        SFERadixKey* swap = source;
        source = target;
        target = swap;
    }
}
