class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char*,int,const unsigned short*);bool UnpackString(unsigned short*,int,const char*);
    void AddEntry(unsigned short);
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
        if (c1<0x80) wide_char=c1;
        else if (DisableWideStringHistogram) wide_char=c1;
        else
        {
            unsigned short index=EntryTable[c1];
            if (index>=0x80) wide_char=index;
            else if (!index) wide_char=c1;
            else
            {
                unsigned char c2=static_cast<unsigned char>(string[string_pos++]);
                if (c2<0x80) wide_char=0;
                else wide_char=EntryTable[(static_cast<unsigned int>(index)<<7)+c2-0x80];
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
        if(wide_char>=0xFF80)wide_char=static_cast<unsigned short>(wide_char+0x100);
        if(wide_char<0x80)string[string_pos++]=static_cast<char>(wide_char);
        else if(DisableWideStringHistogram)
        {if(wide_char<0x100)string[string_pos++]=static_cast<char>(wide_char);}
        else
        {
            int index=0x80;
            while(index<NumEntries && EntryTable[index]!=wide_char)++index;
            if(index==NumEntries)error=true;
            else if(index<0x100)string[string_pos++]=static_cast<char>(index);
            else
            {
                int c1=0x80;
                while(c1<0x100 && EntryTable[c1]!=index/0x80)++c1;
                if(c1==0x100)error=true;
                else
                {
                    string[string_pos++]=static_cast<char>(c1);
                    string[string_pos++]=static_cast<char>((index%0x80)+0x80);
                }
            }
        }
        if(wide_char==0)break;
    }while(string_pos<string_size);
    return !error;
}
#pragma optimize("", on)
