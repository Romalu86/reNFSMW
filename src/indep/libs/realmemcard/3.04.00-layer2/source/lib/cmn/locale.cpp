#include "../../../include/common/realmemcard/memcard_system.h"
#include <cstring>
#include <cstdarg>
#include <cstdint>

namespace Realmc { namespace Locale {
static const char* (*gLocaleCallback)(int);
static int gTrcMsgBufferIndex;
#pragma section(".data$901", read, write)
__declspec(allocate(".data$901")) static wchar_t gTrcMsgBuffer[5][1024] = {0};
void SetLocaleGetStrCallback(const char* (*callback)(int))
{
    gLocaleCallback=callback;
}
const wchar_t* GetString(int strID,const char* parameterTypes,...)
{
    const int count=parameterTypes ? static_cast<int>(std::strlen(parameterTypes)) : 0;
    std::uintptr_t arguments[15];
    va_list values;
    va_start(values,parameterTypes);
    for(int i=0;i<count;++i)
    {
        switch(parameterTypes[i])
        {
        case 'c': arguments[i]=static_cast<signed char>(va_arg(values,int));break;
        case 'd':case 'p':case 's': arguments[i]=va_arg(values,std::uintptr_t);break;
        }
    }
    va_end(values);
    const wchar_t* format=reinterpret_cast<const wchar_t*>(gLocaleCallback(strID));
    if(!format)return 0;
    wchar_t* const result=gTrcMsgBuffer[gTrcMsgBufferIndex];
    wchar_t* destination=result;
    bool placeholder=false;
    wchar_t ch;
    do
    {
        ch=*format++;
        if(placeholder)
        {
            const int argument=static_cast<short>(ch)-'1';
            const char type=parameterTypes[argument];
            if(type=='s')
            {
                const wchar_t* text=reinterpret_cast<const wchar_t*>(arguments[argument]);
                while(*text)*destination++=*text++;
            }
            else if(type=='d')
            {
                int number=static_cast<int>(arguments[argument]);
                if(number<0)
                {
                    number=static_cast<int>(0u-static_cast<unsigned int>(number));
                    *destination++=L'-';
                }
                int remaining=number,digits=0;
                do { remaining/=10;++digits; } while(remaining!=0);
                char text[20];text[digits]=0;
                do
                {
                    text[--digits]=static_cast<char>('0'+number%10);
                    number/=10;
                } while(digits!=0);
                for(const char* textCursor=text;*textCursor;++textCursor)
                    *destination++=static_cast<wchar_t>(static_cast<signed char>(*textCursor));
            }
            placeholder=false;
        }
        else if(ch==L'%')placeholder=true;
        else if(ch!=L'"')*destination++=ch;
    } while(ch!=0);
    *destination=0;
    gTrcMsgBufferIndex=(gTrcMsgBufferIndex+1)%5;
    return result;
}
int GetWstrLength(const wchar_t* text)
{
    int length=0;
    if(text)while(*text++){++length;}
    return length;
}
void ConvertAsciiToUnicode(const char* source,unsigned short* destination)
{
    while(*source)
    {
        unsigned int value=0;
        if(source[0]=='\\' && source[1]=='x')
        {
            const char* digit=source+2;
            int count=0;
            while(*digit && count<4)
            {
                if(*digit>='0' && *digit<='9')value=value*16+*digit-'0';
                else if(*digit>='a' && *digit<='f')value=value*16+*digit-'a'+10;
                else goto ordinaryCharacter;
                ++digit;++count;
            }
            *destination++=static_cast<unsigned short>(value);
            source+=6;
            continue;
        }
ordinaryCharacter:
        *destination++=static_cast<unsigned char>(*source++);
    }
    *destination=0;
}

} }
