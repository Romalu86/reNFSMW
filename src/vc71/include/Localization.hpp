#pragma once

class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char*,int,const unsigned short*);bool UnpackString(unsigned short*,int,const char*);
    void AddEntry(unsigned short);
protected: int NumEntries;unsigned short EntryTable[3072];
};

extern WideCharHistogram* pWideCharHistogram;

inline void PackLocalizedWideString(char* destination,int capacity,const unsigned short* source)
{
    pWideCharHistogram->PackString(destination,capacity,source);
}
