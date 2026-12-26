#include "../../Identifiers/InterfaceValues.hpp"
class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char* text,int string_size,const unsigned short* wide_string);bool UnpackString(unsigned short* wide_string,int wide_string_size,const char* text);
    void AddEntry(unsigned short wide_char);
protected: int NumEntries;unsigned short EntryTable[3072];
};

extern int DisableWideStringHistogram;

bool WideCharHistogram::UnpackString(unsigned short* wide_string,int wide_string_size,const char* string)
{
    bool error=false;
    int string_pos=0;
    int wide_string_pos=0;
    while (wide_string_pos<wide_string_size)
    {
        unsigned short wide_char;
        unsigned char c1=static_cast<unsigned char>(string[string_pos++]);
        if (c1<WIDE_CHAR_HISTOGRAM_BASE) wide_char=c1;
        else if (DisableWideStringHistogram) wide_char=c1;
        else
        {
            unsigned short index=EntryTable[c1];
            if (index>=WIDE_CHAR_HISTOGRAM_BASE) wide_char=index;
            else if (!index) wide_char=c1;
            else
            {
                unsigned char c2=static_cast<unsigned char>(string[string_pos++]);
                if (c2<WIDE_CHAR_HISTOGRAM_BASE) wide_char=0;
                else wide_char=EntryTable[(static_cast<unsigned int>(index)<<7)+c2-WIDE_CHAR_HISTOGRAM_BASE];
            }
            if (!wide_char) { error=true; wide_char='_'; }
        }
        wide_string[wide_string_pos++]=wide_char;
        if (!wide_char) break;
    }
    return !error;
}

#pragma optimize("s", on)
bool WideCharHistogram::PackString(char* string,int string_size,const unsigned short* wide_string)
{
    bool error=false;int string_pos=0;
    if(string_size<=0)return true;
    do
    {
        unsigned short wide_char=*wide_string++;
        if(wide_char>=FE_SIGN_EXTENDED_BYTE_MIN)wide_char=static_cast<unsigned short>(wide_char+0x100);
        if(wide_char<WIDE_CHAR_HISTOGRAM_BASE)string[string_pos++]=static_cast<char>(wide_char);
        else if(DisableWideStringHistogram)
        {if(wide_char<0x100)string[string_pos++]=static_cast<char>(wide_char);}
        else
        {
            int index=WIDE_CHAR_HISTOGRAM_BASE;
            while(index<NumEntries && EntryTable[index]!=wide_char)++index;
            if(index==NumEntries)error=true;
            else if(index<WIDE_CHAR_HISTOGRAM_SINGLE_BYTE_LIMIT)string[string_pos++]=static_cast<char>(index);
            else
            {
                int c1=WIDE_CHAR_HISTOGRAM_BASE;
                while(c1<WIDE_CHAR_HISTOGRAM_SINGLE_BYTE_LIMIT && EntryTable[c1]!=index/WIDE_CHAR_HISTOGRAM_PAGE_SIZE)++c1;
                if(c1==WIDE_CHAR_HISTOGRAM_SINGLE_BYTE_LIMIT)error=true;
                else
                {
                    string[string_pos++]=static_cast<char>(c1);
                    string[string_pos++]=static_cast<char>((index%WIDE_CHAR_HISTOGRAM_PAGE_SIZE)+WIDE_CHAR_HISTOGRAM_BASE);
                }
            }
        }
        if(wide_char==0)break;
    }while(string_pos<string_size);
    return !error;
}
#pragma optimize("", on)
