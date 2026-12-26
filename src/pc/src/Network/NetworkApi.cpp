#include "../../../indep/src/Identifiers/AsciiCodes.hpp"
#include "../../../indep/src/Identifiers/NetworkValues.hpp"
#include "../../../indep/src/Identifiers/TextEncoding.hpp"
#include "../../../indep/src/Identifiers/NetworkFlags.hpp"
#include <C99Format.h>
#include "NetworkRuntime.hpp"
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <ctime>

extern "C" int Utf8StrLen(const char* string)
{
    int count=0;
    while(*string) {
        const unsigned char first=static_cast<unsigned char>(*string);
        if(first<UTF8_SINGLE_BYTE_LIMIT) ++string;
        else if((first&UTF8_TWO_BYTE_PREFIX_MASK)==UTF8_TWO_BYTE_PREFIX) string+=2;
        else if((first&UTF8_THREE_BYTE_PREFIX_MASK)==UTF8_THREE_BYTE_PREFIX) string+=3;
        else string+=4;
        ++count;
    }
    return count;
}

extern "C" int Utf8DecodeToUCS2(unsigned short* destination,int length,const char* source)
{
    int count=0;
    while(*source && count<length-1) {
        const unsigned int bytes=NetworkText::DecodeCharacter(source,destination[count]);
        if(bytes<=3) ++count;
        source+=bytes;
    }
    destination[count]=0;
    return count+1;
}

extern "C" int Utf8EncodeFrom8Bit(char* destination,int length,const char* source,const Utf8EncodeTblT* table)
{
    length-=2;
    int count=0;
    while(*source && count<length) {
        const unsigned short code=table->uCodeTbl[static_cast<unsigned char>(*source)];
        char* output=destination+count;
        int bytes;
        if(code<UTF8_SINGLE_BYTE_LIMIT) {
            output[0]=static_cast<char>(code);
            bytes=1;
        } else if(code<UTF8_TWO_BYTE_LIMIT) {
            output[0]=static_cast<char>((code>>6)|UTF8_TWO_BYTE_PREFIX);
            output[1]=static_cast<char>((code&UTF8_CONTINUATION_PAYLOAD_MASK)|UTF8_CONTINUATION_PREFIX);
            bytes=2;
        } else {
            output[0]=static_cast<char>((code>>12)|UTF8_THREE_BYTE_PREFIX);
            output[1]=static_cast<char>(((code>>6)&UTF8_CONTINUATION_PAYLOAD_MASK)|UTF8_CONTINUATION_PREFIX);
            output[2]=static_cast<char>((code&UTF8_CONTINUATION_PAYLOAD_MASK)|UTF8_CONTINUATION_PREFIX);
            bytes=3;
        }
        count+=bytes;
        ++source;
    }
    destination[count]=0;
    return count+1;
}

extern "C" int Utf8TranslateTo8Bit(char* destination,int length,const char* source,char replacement,const Utf8TransTblT* tables)
{
    int count=0;
    unsigned short code=0;
    bool haveCode=false;
    while(*source && count<length-1) {
        const unsigned int bytes=NetworkText::DecodeCharacter(source,code);

        if(bytes==4 && (!source[1] || !source[2] || !source[3])) break;
        source+=bytes;
        if(bytes<=3) haveCode=true;
        if(!haveCode) continue;
        const Utf8TransTblT* table=tables;
        while(table->uRangeEnd && !(code>=table->uRangeBegin && code<=table->uRangeEnd)) ++table;
        if(table->uRangeEnd) {
            const unsigned char mapped=table->pCodeTbl[static_cast<unsigned short>(code-table->uRangeBegin)];
            destination[count++]=mapped==UTF8_TRANSLATION_UNMAPPED && replacement?replacement:static_cast<char>(mapped);
        } else if(replacement) destination[count++]=replacement;
    }
    destination[count]=0;
    return count+1;
}

namespace NetworkFields {
char divider='\n';
int appendDivider=1;
const char hexDigits[]="0123456789abcdef";
const char flagCharacters[]="@ABCDEFGHIJKLMNOPQRSTUVWXYZ0123-";

inline const unsigned char* DigitValues()
{
    static const unsigned char digitValues[384] = {
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
          0,  1,  2,  3,  4,  5,  6,  7,  8,  9,128,128,128,128,128,128,
        128, 10, 11, 12, 13, 14, 15,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128, 10, 11, 12, 13, 14, 15,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,
        128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128
    };
    return digitValues;
}

inline const signed char* FlagBits()
{
    static const signed char flagBits[256] = {
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
         -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 31, -1, -1,
         27, 28, 29, 30, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
          0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,
         16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, -1, -1, -1, -1, -1,
          0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,
         16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, -1, -1, -1, -1, -1
    };
    return flagBits;
}

inline const unsigned char* EscapeFlags()
{
    static const unsigned char escapeFlags[256] = {
          7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,
          7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,
         14,  4,  7,  4,  4,  7,  4,  4,  4,  4,  4,  4, 12,  4,  4,  4,
          0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  7,  0,  0,
          0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
          0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
          0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
          0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  7,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
          2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2
    };
    return escapeFlags;
}

unsigned char FoldCase(unsigned char value)
{
    return value>='a' && value<='z'?static_cast<unsigned char>(value-'a'+'A'):value;
}

unsigned char HexValue(unsigned char value)
{
    if(value>='0' && value<='9') return static_cast<unsigned char>(value-'0');
    if(value>='A' && value<='F') return static_cast<unsigned char>(value-'A'+10);
    if(value>='a' && value<='f') return static_cast<unsigned char>(value-'a'+10);
    return NETWORK_INVALID_HEX_DIGIT;
}

#pragma inline_depth(0)
bool SameName(const char* field,const char* name,int length)
{
    for(int index=0;index<length;++index)
        if(FoldCase(static_cast<unsigned char>(field[index]))!=FoldCase(static_cast<unsigned char>(name[index]))) return false;
    return true;
}

bool NeedsEscape(unsigned char value,int mode)
{
    if(mode==4) return value<TAG_FIELD_DIGIT_START || value=='=' || value==ASCII_DELETE;
    return value<ASCII_SPACE_CODE || value=='"' || value=='%' || value=='=' || value==ASCII_DELETE ||
           (mode==2 && (value==' ' || value>=ASCII_EXTENDED_START));
}

char* PrepareAppend(char* record,int length,const char* name,int valueLength)
{
    if(!record || *record=='=') return 0;
    const bool named=name!=0;
    if(!named) { *record=0; name=""; }
    const int nameLength=static_cast<int>(std::strlen(name));
    char* end=record;
    for(int index=0;index<nameLength && *end;++index) ++end;
    while(*end) {
        if(*end=='=') {
            if(static_cast<unsigned char>(end[-1])<=ASCII_SPACE_CODE) return 0;
            char* candidate=end-nameLength;
            if((candidate==record || static_cast<unsigned char>(candidate[-1])<=ASCII_SPACE_CODE) &&
               SameName(candidate,name,nameLength)) {
                char* next=end;
                char* space=0;
                while(static_cast<unsigned char>(*next)>=ASCII_SPACE_CODE) {
                    if(*next==' ') space=next;
                    else if(*next=='=' && space) { next=space; break; }
                    ++next;
                }
                while(*next && static_cast<unsigned char>(*next)<ASCII_SPACE_CODE) ++next;
                const std::size_t tailLength=std::strlen(next);
                std::memmove(candidate,next,tailLength+1);
                end=candidate+tailLength;
                break;
            }
        }
        ++end;
    }
    const int separator=end!=record && static_cast<unsigned char>(end[-1])>=ASCII_SPACE_CODE &&
                        static_cast<unsigned char>(end[-1])!=static_cast<unsigned char>(divider)?1:0;
    if(length-static_cast<int>(end-record)<nameLength+valueLength+separator+appendDivider+2) return 0;
    if(separator) *end++=divider;
    while(*name) *end++=*name++;
    if(named) *end++='=';
    *end=0;
    return end;
}

int FinishAppend(char* record,char* end,const char* name)
{
    if(appendDivider && name) *end++=divider;
    *end=0;
    return static_cast<int>(end-record);
}

int CancelAppend(char* record,char* end)
{
    while(end!=record) {
        --end;
        if(static_cast<unsigned char>(*end)<ASCII_SPACE_CODE) {
            if(*end=='\n') ++end;
            break;
        }
    }
    *end=0;
    return -1;
}

int PutText(char* record,int length,const char* name,const char* value,int valueLength)
{
    char* destination=PrepareAppend(record,length,name,valueLength);
    if(!destination) return -1;
    std::memcpy(destination,value,valueLength);
    return FinishAppend(record,destination+valueLength,name);
}

char* PutEscaped(char* destination,unsigned char value)
{
    *destination++='%';
    *destination++=hexDigits[value>>4];
    *destination++=hexDigits[value&15];
    return destination;
}
}

extern "C" const char* TagFieldFind(const char* record,const char* name)
{
    if(!record || !name || !*name) return 0;
    const int nameLength=static_cast<int>(std::strlen(name));
    const char* end=record;
    for(int index=0;index<nameLength;++index) {
        if(!*end) return 0;
        ++end;
    }
    if(*end=='=' && NetworkFields::SameName(record,name,nameLength)) return end+1;
    if(!*end) return 0;
    for(++end;*end;++end) {
        if(*end!='=') continue;
        if(static_cast<unsigned char>(end[-1])<=ASCII_SPACE_CODE) return 0;
        const char* candidate=end-nameLength;
        if(static_cast<unsigned char>(candidate[-1])<=ASCII_SPACE_CODE && NetworkFields::SameName(candidate,name,nameLength)) return end+1;
    }
    return 0;
}

extern "C" int TagFieldDelete(char* record,const char* name)
{
    const char* found=TagFieldFind(record,name);
    if(!found) return -1;
    char* start=record+(found-record);
    while(start!=record && static_cast<unsigned char>(start[-1])>ASCII_SPACE_CODE) --start;
    const char* cursor=found;
    const char* next=found;
    while(static_cast<unsigned char>(*cursor)>=ASCII_SPACE_CODE) {
        if(*cursor=='=') break;
        if(*cursor==' ') next=cursor;
        ++cursor;
    }
    if(*cursor!='=') next=cursor;
    while(static_cast<unsigned char>(*next)>0 && static_cast<unsigned char>(*next)<=ASCII_SPACE_CODE) ++next;
    while(*next) *start++=*next++;
    while(start!=record && static_cast<unsigned char>(start[-1])<=ASCII_SPACE_CODE) --start;
    *start=0;
    return 0;
}

#pragma inline_depth(8)
extern "C" int TagFieldGetNumber(const char* value,int defaultValue)
{
    int sign=1;
    unsigned int base=10;
    if(!value) return defaultValue;
    if(*value=='-') { ++value; sign=-1; }
    else if(*value=='$') { ++value; base=16; }
    else if(*value=='+') ++value;
    unsigned int result=0;
    unsigned int digit;
    while((digit=NetworkFields::DigitValues()[128+static_cast<signed char>(*value)])<base) {
        result=result*base+digit;
        ++value;
    }
    return static_cast<int>(result*sign);
}

extern "C" int TagFieldSetNumber(char* record,int length,const char* name,int value)
{
    char text[16];
    char* end=text+sizeof(text);
    char* cursor=end;
    unsigned int magnitude=value<0?0u-static_cast<unsigned int>(value):static_cast<unsigned int>(value);
    do { *--cursor=static_cast<char>('0'+magnitude%10); magnitude/=10; } while(magnitude);
    if(value<0) *--cursor='-';
    return NetworkFields::PutText(record,length,name,cursor,static_cast<int>(end-cursor));
}

extern "C" int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue)
{
    if(!value) {
        if(!defaultValue) return -1;
        if(!destination) return static_cast<int>(std::strlen(defaultValue));
        int count=1;
        while(count<length && *defaultValue) {
            *destination++=*defaultValue++;
            ++count;
        }
        *destination=0;
        return count-1;
    }
    unsigned char terminator;
    if(*value=='"') { terminator='"'; ++value; }
    else terminator=' ';
    if(!destination) {
        int count=0;
        while(*value!=terminator) {
            if(static_cast<unsigned char>(*value)<ASCII_SPACE_CODE) break;
            if(*value=='%' && static_cast<unsigned char>(value[1])>=ASCII_SPACE_CODE && static_cast<unsigned char>(value[2])>=ASCII_SPACE_CODE) value+=2;
            ++value;
            ++count;
        }
        return count;
    }
    if(length<1) return -1;
    int count=1;
    const unsigned char* cursor=reinterpret_cast<const unsigned char*>(value);
    while(count<length && *cursor!=terminator && *cursor>=ASCII_SPACE_CODE) {
        if(*cursor=='%' && cursor[1]=='%') {
            *destination++='%';
            cursor+=2;
        } else if(*cursor=='%' && cursor[1]>=ASCII_SPACE_CODE && cursor[2]>=ASCII_SPACE_CODE) {
            *destination++=static_cast<char>((NetworkFields::DigitValues()[128+cursor[1]]<<4)|
                                               NetworkFields::DigitValues()[128+cursor[2]]);
            cursor+=3;
        } else *destination++=static_cast<char>(*cursor++);
        ++count;
    }
    *destination=0;
    return count-1;
}

extern "C" int TagFieldSetString(char* record,int length,const char* name,const char* value)
{
    if(!value) { TagFieldDelete(record,name); return 0; }
    char* destination=NetworkFields::PrepareAppend(record,length,name,2);
    if(!destination) return -1;
    int remaining=length-static_cast<int>(destination-record)-1;
    const char* cursor=value;
    while(*cursor) {
        if(*cursor==' ' || *cursor==',') {
            *destination++='"';
            remaining-=2;
            break;
        }
        ++cursor;
    }
    while(*value && remaining>0) {
        const unsigned char character=static_cast<unsigned char>(*value);
        if(NetworkFields::EscapeFlags()[character]&1) {
            if(remaining>=3) {
                *destination++='%';
                *destination++=NetworkFields::hexDigits[static_cast<unsigned char>(*value)>>4];
                *destination++=NetworkFields::hexDigits[static_cast<unsigned char>(*value)&15];
            }
            remaining-=3;
        } else { *destination++=static_cast<char>(character); --remaining; }
        ++value;
    }
    if(*cursor==' ' || *cursor==',') *destination++='"';
    if(remaining<NetworkFields::appendDivider) {
        while(destination!=record) {
            --destination;
            if(static_cast<unsigned char>(*destination)<ASCII_SPACE_CODE) {
                if(*destination=='\n') ++destination;
                break;
            }
        }
        *destination=0;
        return -1;
    }
    if(NetworkFields::appendDivider && name) *destination++=NetworkFields::divider;
    *destination=0;
    return static_cast<int>(destination-record);
}

extern "C" int TagFieldSetFlags(char* record,int length,const char* name,unsigned int flags)
{
    char* destination=NetworkFields::PrepareAppend(record,length,name,0);
    if(!destination) return -1;
    char* limit=record+length-NetworkFields::appendDivider-1;
    for(const char* character=NetworkFields::flagCharacters;flags && *character;++character,flags>>=1) {
        if(flags&1) {
            if(destination>=limit) return NetworkFields::CancelAppend(record,destination);
            *destination++=*character;
        }
    }
    return NetworkFields::FinishAppend(record,destination,name);
}

extern "C" unsigned int TagFieldGetFlags(const char* value,unsigned int defaultValue)
{
    if(!value) return defaultValue;
    unsigned int result=0;
    int bit;
    while((bit=NetworkFields::FlagBits()[128+static_cast<signed char>(*value)])>=0) {
        result|=1u<<bit;
        ++value;
    }
    return result;
}

#pragma inline_depth(0)
extern "C" int TagFieldSetAddress(char* record,int length,const char* name,unsigned int address)
{
    char text[16];
    const int count=C99Format::Print(text,sizeof(text),"%u.%u.%u.%u",address>>24,(address>>16)&255,(address>>8)&255,address&255);
    return NetworkFields::PutText(record,length,name,text,count);
}

extern "C" unsigned int TagFieldGetAddress(const char* value,unsigned int defaultValue)
{
    if(!value) return defaultValue;
    unsigned int result=0;
    for(;*value;++value) {
        const unsigned char character=static_cast<unsigned char>(*value);
        if(character>='0' && character<='9') result=(result&TAG_FIELD_ADDRESS_OCTET_PREFIX)|((result&255)*10+character-'0');
        else if(character=='.') result<<=8;
        else break;
    }
    return result;
}

extern "C" int TagFieldSetToken(char* record,int length,const char* name,unsigned int token)
{
    char text[12];
    char* end=text;
    for(int shift=24;shift>=0;shift-=8) {
        const unsigned char character=static_cast<unsigned char>(token>>shift);
        if(NetworkFields::NeedsEscape(character,2)) end=NetworkFields::PutEscaped(end,character);
        else *end++=static_cast<char>(character);
    }
    return NetworkFields::PutText(record,length,name,text,static_cast<int>(end-text));
}

extern "C" unsigned int TagFieldGetToken(const char* value,unsigned int defaultValue)
{
    if(!value || static_cast<unsigned char>(*value)<=ASCII_SPACE_CODE) return defaultValue;
    unsigned int result=0;
    for(int index=0;index<4;++index) {
        unsigned char character=static_cast<unsigned char>(*value);
        if(character<ASCII_SPACE_CODE) character=' ';
        else if(character=='%') {
            character=static_cast<unsigned char>((NetworkFields::HexValue(static_cast<unsigned char>(value[1]))<<4)|
                                                   NetworkFields::HexValue(static_cast<unsigned char>(value[2])));
            value+=3;
        } else ++value;
        result=(result<<8)|character;
    }
    return result;
}

extern "C" int TagFieldSetEpoch(char* record,int length,const char* name,unsigned int seconds)
{
    if(!seconds) seconds=static_cast<unsigned int>(std::time(0));
    unsigned int days=seconds/86400;
    int year=1970;
    struct Calendar { static bool Leap(int value) { return value%4==0 && (value%100!=0 || value%400==0); } };
    while(days>=static_cast<unsigned int>(365+Calendar::Leap(year))) { days-=365+Calendar::Leap(year); ++year; }
    const int monthDays[]={31,28,31,30,31,30,31,31,30,31,30,31};
    int month=0;
    while(days>=static_cast<unsigned int>(monthDays[month]+(month==1 && Calendar::Leap(year)))) {
        days-=monthDays[month]+(month==1 && Calendar::Leap(year)); ++month;
    }
    char text[32];
    const int count=C99Format::Print(text,sizeof(text),"%d.%d.%d-%d:%02d:%02d",year,month+1,static_cast<int>(days+1),
                                 static_cast<int>((seconds%86400)/3600),static_cast<int>((seconds%3600)/60),static_cast<int>(seconds%60));
    return NetworkFields::PutText(record,length,name,text,count);
}

extern "C" float TagFieldGetFloat(const char* value,float defaultValue)
{
    float sign=1.0f;
    unsigned int integer=0,fraction=0,divisor=1;
    if(!value) return defaultValue;
    if(*value=='+') ++value;
    else if(*value=='-') { sign=-1.0f; ++value; }
    while(*value>='0' && *value<='9') { integer=integer*10+(*value++&15); }
    if(*value=='.') {
        ++value;
        while(*value>='0' && *value<='9') { fraction=fraction*10+(*value++&15); divisor*=10; }
    }
    const double decimal=static_cast<int>(fraction);
    const double scale=static_cast<int>(divisor);
    const double whole=static_cast<int>(integer);
    return static_cast<float>(sign*(decimal/scale+whole));
}

extern "C" int TagFieldSetRaw(char* record,int length,const char* name,const char* value)
{
    if(!value) { TagFieldDelete(record,name); return 0; }
    char* destination=NetworkFields::PrepareAppend(record,length,name,0);
    if(!destination) return -1;
    unsigned char threshold=TAG_FIELD_FIRST_NONSPACE;
    if(static_cast<unsigned char>(*value)>=threshold) {
        const char* limit=record+length-2;
        do {
            if(destination>=limit) return NetworkFields::CancelAppend(record,destination);
            const char character=*value++;
            if(character=='"') threshold^=1;
            *destination++=character;
        } while(static_cast<unsigned char>(*value)>=threshold);
    }
    return NetworkFields::FinishAppend(record,destination,name);
}

extern "C" int TagFieldSetBinary(char* record,int length,const char* name,const void* source,int byteCount)
{
    if(byteCount<0) return -1;
    char* destination=NetworkFields::PrepareAppend(record,length,name,byteCount*2+1);
    if(!destination) return -1;
    *destination++='$';
    const unsigned char* bytes=static_cast<const unsigned char*>(source);
    for(int index=0;index<byteCount;++index) {
        *destination++=NetworkFields::hexDigits[bytes[index]>>4];
        *destination++=NetworkFields::hexDigits[bytes[index]&15];
    }
    return NetworkFields::FinishAppend(record,destination,name);
}

extern "C" int TagFieldGetBinary(const char* value,void* destination,int length)
{
    if(!value || (*value!='$' && *value!='^')) return -1;
    const bool hexadecimal=*value++=='$';
    if(!destination) {
        int count=0;
        if(hexadecimal) { while(static_cast<unsigned char>(value[0])>=TAG_FIELD_DIGIT_START && static_cast<unsigned char>(value[1])>=TAG_FIELD_DIGIT_START) { ++count; value+=2; } }
        else { while(static_cast<unsigned char>(*value++)>=TAG_FIELD_BINARY_BYTE_MIN) ++count; count=count*7/8; }
        return count;
    }
    if(length<1) return -1;
    unsigned char* bytes=static_cast<unsigned char*>(destination);
    int count=0;
    if(hexadecimal) {
        while(count<length && static_cast<unsigned char>(value[0])>=TAG_FIELD_DIGIT_START && static_cast<unsigned char>(value[1])>=TAG_FIELD_DIGIT_START) {
            bytes[count++]=static_cast<unsigned char>((NetworkFields::HexValue(static_cast<unsigned char>(value[0]))<<4)|
                                                      NetworkFields::HexValue(static_cast<unsigned char>(value[1])));
            value+=2;
        }
    } else {
        unsigned int bits=0;
        int bitCount=0;
        while(count<length && static_cast<unsigned char>(*value)>=TAG_FIELD_BINARY_BYTE_MIN) {
            bits|=(static_cast<unsigned int>(static_cast<unsigned char>(*value++))&TAG_FIELD_BINARY_DATA_MASK)<<bitCount;
            bitCount+=7;
            if(bitCount>=8) { bytes[count++]=static_cast<unsigned char>(bits); bits>>=8; bitCount-=8; }
        }
    }
    return count;
}

#pragma inline_depth(8)
extern "C" int TagFieldSetStructure(char* record,int length,const char* name,const void* source,int byteCount,const char* pattern)
{
    using namespace NetworkFields;
    static const unsigned char escapeFlags[256]={
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
        14,4,7,4,4,7,4,4,4,4,4,4,12,4,4,4,
        0,0,0,0,0,0,0,0,0,0,0,0,0,7,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
        2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
    };
    unsigned int value=0;
    const unsigned char* data=static_cast<const unsigned char*>(source);
    const unsigned char* dataEnd;
    if(byteCount<0) dataEnd=data+65536;
    else dataEnd=data+byteCount;
    const char* limit=record+length-2;
    char* destination=PrepareAppend(record,length,name,0);
    if(!destination) return -1;
    while(*pattern && data<dataEnd) {
        if(*pattern=='#') { ++pattern; while(*pattern && *pattern++!='=') {} }
        int fieldLength=0;
        while(*pattern>='0' && *pattern<='9') fieldLength=fieldLength*10+(*pattern++&15);
        if(*pattern=='a') data+=fieldLength?fieldLength:1;
        int digits=0;
        if(*pattern=='b') { value=*data++; digits=2; }
        if(*pattern=='w') { unsigned short word; std::memcpy(&word,data,2); value=word; data+=2; digits=4; }
        if(*pattern=='l') { std::memcpy(&value,data,4); data+=4; digits=8; }
        if(digits>0) {
            if(destination+digits>limit) {
                while(destination!=record) {
                    --destination;
                    if(static_cast<unsigned char>(*destination)<ASCII_SPACE_CODE) {
                        if(*destination=='\n') ++destination;
                        break;
                    }
                }
                *destination=0;
                return -1;
            }
            char* fieldStart=destination;
            if(value>TAG_FIELD_NEGATIVE_HEX_THRESHOLD) { value=0u-value; *destination++='-'; }
            int shift=28;
            for(;shift>=0;shift-=4) if((value>>shift)&15) break;
            for(;shift>=0;shift-=4) *destination++=hexDigits[(value>>shift)&15];
            if(destination<fieldStart+digits) *destination++=',';
        }
        if(*pattern=='s' && fieldLength>0) {
            int count=0;
            for(;count<fieldLength && *data;++count,++data) {
                if(destination+3>limit) return CancelAppend(record,destination);
                if(escapeFlags[*data]&4) {
                    *destination++='%';
                    *destination++=hexDigits[*data>>4];
                    *destination++=hexDigits[*data&15];
                } else *destination++=static_cast<char>(*data);
            }
            data+=fieldLength-count;
            if(destination+1>limit) return CancelAppend(record,destination);
            *destination++=',';
        }
        if(pattern[1]!='*') ++pattern;
    }

    while(destination[-1]==',') --destination;
    return FinishAppend(record,destination,name);
}
#pragma inline_depth(0)

extern "C" int TagFieldGetStructure(const char* value,void* destination,int byteCount,const char* pattern)
{
    unsigned char* data=static_cast<unsigned char*>(destination);
    unsigned char* start=data;
    const int bound=byteCount<0?65535:byteCount;
    if(!value) value="";
    while(*pattern && static_cast<unsigned char>(*value)>ASCII_SPACE_CODE) {
        int fieldLength=0;
        while(*pattern>='0' && *pattern<='9') fieldLength=fieldLength*10+(*pattern++-'0');
        const char type=*pattern;
        const int digits=type=='b'?2:type=='w'?4:type=='l'?8:0;
        if(!destination) {

            if(digits) return digits/2;
            if(type=='a') return fieldLength?fieldLength:1;
            return type=='s' && fieldLength>0?fieldLength:0;
        }
        if(digits) {
            const bool negative=*value=='-';
            if(negative) ++value;
            unsigned int number=0;
            int remaining=digits;
            while(remaining>0 && NetworkFields::HexValue(static_cast<unsigned char>(*value))<16) {
                number=(number<<4)|NetworkFields::HexValue(static_cast<unsigned char>(*value++)); --remaining;
            }
            if(remaining>0 && *value==',') ++value;
            if(negative) number=0u-number;
            if(type=='b') *data++=static_cast<unsigned char>(number);
            else if(type=='w') { const unsigned short word=static_cast<unsigned short>(number); std::memcpy(data,&word,2); data+=2; }
            else { std::memcpy(data,&number,4); data+=4; }
        } else if(type=='s' && fieldLength>0) {
            int count=0;
            while(count<fieldLength-1 && (static_cast<unsigned char>(*value)>=TAG_FIELD_DIGIT_START || *value=='%')) {
                if(*value=='%') {
                    data[count++]=static_cast<unsigned char>((NetworkFields::HexValue(static_cast<unsigned char>(value[1]))<<4)|
                                                             NetworkFields::HexValue(static_cast<unsigned char>(value[2])));
                    value+=3;
                } else data[count++]=static_cast<unsigned char>(*value++);
            }
            std::memset(data+count,0,fieldLength-count);
            data+=fieldLength;
            if(*value==',') ++value;
        } else if(type=='a') data+=fieldLength?fieldLength:1;
        if(data-start>=bound) break;
        if(pattern[1]!='*') ++pattern;
    }
    if(!destination) return 0;
    const int result=static_cast<int>(data-start);
    if(result<byteCount) std::memset(data,0,byteCount-result);
    return result;
}

extern "C" int TagFieldPrintf(char* record,int length,const char* format,...)
{
    char* destination=record;
    int remaining=length;
    const char* sourceRecord="";
    if(*format=='~') {
        ++format;
        while(*destination && remaining>1) { ++destination; --remaining; }
        if(remaining>1 && remaining<length && destination[-1]>=ASCII_SPACE_CODE) { *destination++=NetworkFields::divider; --remaining; }
    } else if(*format==',') {
        while(*destination && remaining>1) { ++destination; --remaining; }
        while(remaining<length && destination[-1]<=ASCII_SPACE_CODE) { --destination; ++remaining; }
        if(remaining<length && destination[-1]=='=') ++format;
    }
    va_list arguments;
    va_start(arguments,format);
    while(*format) {
        const unsigned char character=static_cast<unsigned char>(*format++);
        if(remaining<=1) break;
        if(character<=ASCII_SPACE_CODE) {
            *destination++=NetworkFields::divider; --remaining;
            while(*format && *format<=ASCII_SPACE_CODE) ++format;
        } else if(character=='#') {
            const int count=_snprintf(destination,remaining,"%d",va_arg(arguments,int));
            if(count<0) remaining=0;
            else { destination+=count; remaining-=count; }
        } else if(character!='%') { *destination++=static_cast<char>(character); --remaining; }
        else if(*format) {
            const char conversion=*format++;
            *destination=0;
            int count=0;
            if(conversion=='s') count=TagFieldSetString(destination,remaining,0,va_arg(arguments,const char*));
            else if(conversion=='d') count=TagFieldSetNumber(destination,remaining,0,va_arg(arguments,int));
            else if(conversion=='t') count=TagFieldSetToken(destination,remaining,0,va_arg(arguments,unsigned int));
            else if(conversion=='a') count=TagFieldSetAddress(destination,remaining,0,va_arg(arguments,unsigned int));
            else if(conversion=='f') count=TagFieldSetFlags(destination,remaining,0,va_arg(arguments,unsigned int));
            else if(conversion=='e') count=TagFieldSetEpoch(destination,remaining,0,va_arg(arguments,unsigned int));
            else if(conversion=='i') sourceRecord=va_arg(arguments,const char*);
            else if(conversion=='x') count=TagFieldSetRaw(destination,remaining,0,TagFieldFind(sourceRecord,va_arg(arguments,const char*)));
            else if(conversion=='r') {
                const char* text=va_arg(arguments,const char*);
                while(*text && remaining>0) { *destination++=*text++; --remaining; }
            }
            if(count>0) { destination+=count; remaining-=count; }
        }
    }
    va_end(arguments);
    if(NetworkFields::divider=='\n' && remaining!=length && remaining>1) { *destination++='\n'; --remaining; }
    if(remaining>0) *destination=0;
    return length-remaining;
}

extern "C" int TagFieldSetFloat(char* record,int length,const char* name,float value)
{
    const long double magnitude=value<0?-static_cast<long double>(value):static_cast<long double>(value);
    unsigned int integer=static_cast<unsigned int>(static_cast<__int64>(magnitude));
    char text[64];
    char* start=text+32;
    do { *--start=static_cast<char>('0'+integer%10); integer/=10; } while(integer);
    if(value<0) *--start='-';
    char* end=text+32;
    *end++='.';
    unsigned int fraction=static_cast<unsigned int>(static_cast<__int64>(magnitude*10000.0L))%10000;
    do {
        *end++=static_cast<char>('0'+fraction/1000);
        fraction=(fraction*10)%10000;
    } while(fraction);
    return NetworkFields::PutText(record,length,name,start,static_cast<int>(end-start));
}

extern "C" int TagFieldMerge(char* record,int capacity,const char* source)
{
    if(!source || !*source) return 0;
    char* input=record;
    char* output=record;
    char* name=record;
    while(*input) {
        const unsigned char character=static_cast<unsigned char>(*input);
        if(character<=ASCII_SPACE_CODE) { *output++=*input++; name=input; }
        else if(character!='=') *output++=*input++;
        else {
            if(input==name) { *output=0; break; }
            *input=0;
            const bool replaced=TagFieldFind(source,name)!=0;
            if(!replaced) { *input='='; *output++=*input++; }
            else {
                output-=input-name;
                ++input;
                while(*input && *input!='=') ++input;
                if(*input) while(input>record && static_cast<unsigned char>(input[-1])>ASCII_SPACE_CODE) --input;
                name=input;
            }
        }
    }
    while(output!=record && static_cast<unsigned char>(output[-1])<=ASCII_SPACE_CODE) --output;
    if(output>=record+capacity-2) {
        *output=0;
        if(output+1<record+capacity) {
            if(NetworkFields::appendDivider) *output++=NetworkFields::divider;
            *output=0;
        }
        return -1;
    }
    if(output!=record) *output++=NetworkFields::divider;
    while(*source && output<record+capacity-1) *output++=*source++;
    if(!*source) { *output=0; return 1; }
    NetworkFields::CancelAppend(record,output);
    return -1;
}

extern "C" unsigned int TagFieldGetEpoch(const char* value,unsigned int fallback)
{
    struct Epoch
    {
        static unsigned int Default(unsigned int fallback) { return fallback?fallback:static_cast<unsigned int>(std::time(0)); }
        static unsigned int Number(const char*& cursor,int limit)
        {
            unsigned int result=0;
            while(limit-- && *cursor>='0' && *cursor<='9') result=result*10+static_cast<unsigned char>(*cursor++)-'0';
            return result;
        }
        static unsigned int Component(const char*& text)
        {
            if(*text && (*text<'0' || *text>'9')) ++text;
            return Number(text,2);
        }
        static bool Leap(unsigned int year) { return year%4==0 && (year%100!=0 || year%400==0); }
    };
    if(!value) return Epoch::Default(fallback);
    if(*value=='$') {
        unsigned int result=0;
        for(++value;NetworkFields::HexValue(static_cast<unsigned char>(*value))<16;++value)
            result=(result<<4)|NetworkFields::HexValue(static_cast<unsigned char>(*value));
        return result?result:Epoch::Default(fallback);
    }
    if(*value<'0' || *value>'9') return Epoch::Default(fallback);
    const char* cursor=value;
    const unsigned int seconds=Epoch::Number(cursor,256);
    if(static_cast<unsigned char>(*cursor)<=ASCII_SPACE_CODE) return seconds?seconds:Epoch::Default(fallback);
    cursor=value;
    const unsigned int year=Epoch::Number(cursor,4);
    const unsigned int month=Epoch::Component(cursor),day=Epoch::Component(cursor),hour=Epoch::Component(cursor),minute=Epoch::Component(cursor),second=Epoch::Component(cursor);
    if(year<1970 || year>2107 || month<1 || month>12 || day<1 || day>31 || hour>23 || minute>59 || second>59) return Epoch::Default(fallback);
    static const unsigned int monthDays[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(day>monthDays[month-1]+(month==2 && Epoch::Leap(year))) return Epoch::Default(fallback);
    unsigned __int64 days=0;
    for(unsigned int current=1970;current<year;++current) days+=365+Epoch::Leap(current);
    for(unsigned int current=1;current<month;++current) days+=monthDays[current-1]+(current==2 && Epoch::Leap(year));
    days+=day-1;
    const unsigned __int64 result=days*86400+hour*3600+minute*60+second;
    return result && result<=EPOCH_SECONDS_MAX?static_cast<unsigned int>(result):Epoch::Default(fallback);
}

extern "C" int TagFieldGetRaw(const char* value,char* output,int capacity,const char* fallback)
{
    if(!value) {
        if(!fallback) return -1;
        int count=0;
        while(count<capacity-1 && fallback[count]) { output[count]=fallback[count]; ++count; }
        output[count]=0;
        return count;
    }
    int count=0;
    unsigned char minimum=TAG_FIELD_FIRST_NONSPACE;
    while(count<capacity-1 && static_cast<unsigned char>(*value)>=minimum) {
        const unsigned char character=static_cast<unsigned char>(*value++);
        if(character=='"') minimum^=1;
        output[count++]=static_cast<char>(character);
    }
    output[count]=0;
    return count;
}

#pragma inline_depth()
extern "C" DispListRef* BuddyApiRosterList(BuddyApiRefT* api) { return api->Roster().roster; }

extern "C" __declspec(noinline) void BuddyApiRefreshTitle(BuddyApiRefT* buddyApi,BuddyRosterT* buddyRosterT) { return; }
extern "C" __declspec(noinline) void BuddyApiSuspendXDK(BuddyApiRefT* buddyApi) { return; }
extern "C" __declspec(noinline) void BuddyApiResumeXDK(BuddyApiRefT* buddyApi) { return; }

int CompareLobbyNames(const char* left,const char* right)
{
    char leftChar,rightChar;
    int difference;
    do {
        leftChar=*left++;
        if(leftChar>='A' && leftChar<='Z') leftChar^=ASCII_LOWERCASE_BIT;
        rightChar=*right++;
        if(rightChar>='A' && rightChar<='Z') rightChar^=ASCII_LOWERCASE_BIT;
        difference=leftChar-rightChar;
    } while(leftChar && !difference);
    return difference;
}

extern "C" void NetFree(void* pMem);

extern "C" void LobbyChalDestroy(LobbyChalRefT* challenge)
{
    LobbyApiClearCallback(challenge->lobby,challenge->idleSlot);
    LobbyApiClearCallback(challenge->lobby,challenge->eventSlot);
    LobbyApiClearCallback(challenge->lobby,challenge->chatSlot);
    NetFree(challenge);
}
