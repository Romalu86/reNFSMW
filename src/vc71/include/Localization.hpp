#pragma once

class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char* text,int string_size,const unsigned short* wide_string);bool UnpackString(unsigned short* wide_string,int wide_string_size,const char* text);
    void AddEntry(unsigned short wide_char);
protected: int NumEntries;unsigned short EntryTable[3072];
};

extern WideCharHistogram* pWideCharHistogram;

inline void PackLocalizedWideString(char* destination,int capacity,const unsigned short* source)
{
    pWideCharHistogram->PackString(destination,capacity,source);
}
