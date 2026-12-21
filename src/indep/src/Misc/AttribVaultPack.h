#pragma once
#include "../../bware/inc/bware.hpp"

struct AttribVaultPackEntry
{
    unsigned int mVaultNameOffset;
    unsigned int mBinSize;
    unsigned int mVltSize;
    unsigned int mBinOffset;
    unsigned int mVltOffset;
};
struct AttribVaultPackHeader
{
    char mMagic[4];
    unsigned int mNumEntries;
    unsigned int mStringBlockOffset;
    unsigned int mStringBlockSize;
};
struct AttribVaultPackImage
{
    AttribVaultPackHeader mHeader;
    AttribVaultPackEntry mEntry[1];
    const char* GetVaultName(int index);
    int GetVaultIndex(const char* name);
    AttribVaultPackEntry& GetEntry(int index);
    unsigned char* GetData(unsigned int offset);
    void EndianSwap();
};



inline const char* AttribVaultPackImage::GetVaultName(int index)
{
    unsigned int offset = GetEntry(index).mVaultNameOffset;
    offset += mHeader.mStringBlockOffset;
    return reinterpret_cast<const char*>(GetData(offset));
}


inline int AttribVaultPackImage::GetVaultIndex(const char* name)
{
    for (int onEntry=0; onEntry<static_cast<int>(mHeader.mNumEntries); ++onEntry)
        if (bStrCmp(name,GetVaultName(onEntry))==0) return onEntry;
    return -1;
}


inline AttribVaultPackEntry& AttribVaultPackImage::GetEntry(int index)
{ return mEntry[index]; }


inline unsigned char* AttribVaultPackImage::GetData(unsigned int offset)
{ return reinterpret_cast<unsigned char*>(&mHeader)+offset; }
