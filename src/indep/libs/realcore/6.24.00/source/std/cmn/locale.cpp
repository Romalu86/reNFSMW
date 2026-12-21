#include <cstdlib>
#include <cstdint>

enum LOCALESTATE { LOCALE_LANGUAGEID=0, LOCALE_LANGUAGECOUNT=1,
                   LOCALE_STRINGCOUNT=2, LOCALE_HASINDEX=3 };

struct LOCALE_HEADER {
    std::uint32_t chunkid,chunksize,flags;
    std::uint16_t languagecount,languageid;
};
struct LOCALE_INDEX {
    std::uint32_t chunkid,chunksize,stringcount,pad;
};
struct LOCALE_LANGUAGE {
    std::uint32_t chunkid,chunksize,languageid,stringcount;
};
static_assert(sizeof(LOCALE_HEADER)==16 && sizeof(LOCALE_INDEX)==16 && sizeof(LOCALE_LANGUAGE)==16,
              "Native locale record geometry");

int LOCALE_getstate(const void* localefile,LOCALESTATE state)
{
    const LOCALE_HEADER* header=static_cast<const LOCALE_HEADER*>(localefile);
    const unsigned char* bytes=static_cast<const unsigned char*>(localefile);
    switch(state) {
    case LOCALE_LANGUAGEID: return header->languageid;
    case LOCALE_LANGUAGECOUNT: return header->languagecount;
    case LOCALE_STRINGCOUNT: {
        const std::uint32_t* offsets=reinterpret_cast<const std::uint32_t*>(bytes+16);
        const LOCALE_LANGUAGE* bank=reinterpret_cast<const LOCALE_LANGUAGE*>(bytes+offsets[header->languageid]);
        return static_cast<int>(bank->stringcount);
    }
    case LOCALE_HASINDEX: return header->flags&1u;
    default: return 0;
    }
}

void LOCALE_setstate(void* localefile,LOCALESTATE state,int value)
{
    if(state==LOCALE_LANGUAGEID)
        static_cast<LOCALE_HEADER*>(localefile)->languageid=static_cast<std::uint16_t>(value);
}

static int compare(const void* arg1,const void* arg2)
{
    return static_cast<int>(*static_cast<const std::uint16_t*>(arg1))-
           static_cast<int>(*static_cast<const std::uint16_t*>(arg2));
}

static int getstringidbyindex(unsigned short key,const LOCALE_INDEX* index)
{
    const void* entries=reinterpret_cast<const unsigned char*>(index)+16;
    const std::uint16_t* result=static_cast<const std::uint16_t*>(
        std::bsearch(&key,entries,index->stringcount,4,compare));
    return result ? result[1] : -1;
}

const char* LOCALE_getstrA(const void* localefile,int stringid)
{
    const unsigned char* bytes=static_cast<const unsigned char*>(localefile);
    const LOCALE_HEADER* header=static_cast<const LOCALE_HEADER*>(localefile);
    if(LOCALE_getstate(localefile,LOCALE_HASINDEX))
        stringid=getstringidbyindex(static_cast<unsigned short>(stringid),
            reinterpret_cast<const LOCALE_INDEX*>(bytes+header->chunksize));
    const std::uint32_t* offsets=reinterpret_cast<const std::uint32_t*>(bytes+16);
    const unsigned char* bank=bytes+offsets[header->languageid];
    const LOCALE_LANGUAGE* language=reinterpret_cast<const LOCALE_LANGUAGE*>(bank);
    if(stringid<0 || stringid>=static_cast<int>(language->stringcount)) return 0;
    return reinterpret_cast<const char*>(bank+
        reinterpret_cast<const std::uint32_t*>(bank+16)[stringid]);
}

const wchar_t* LOCALE_getstrW(const void* localefile,int stringid)
{
    const unsigned char* bytes=static_cast<const unsigned char*>(localefile);
    const LOCALE_HEADER* header=static_cast<const LOCALE_HEADER*>(localefile);
    if(LOCALE_getstate(localefile,LOCALE_HASINDEX))
        stringid=getstringidbyindex(static_cast<unsigned short>(stringid),
            reinterpret_cast<const LOCALE_INDEX*>(bytes+header->chunksize));
    const std::uint32_t* offsets=reinterpret_cast<const std::uint32_t*>(bytes+16);
    const unsigned char* bank=bytes+offsets[header->languageid];
    const LOCALE_LANGUAGE* language=reinterpret_cast<const LOCALE_LANGUAGE*>(bank);
    if(stringid<0 || stringid>=static_cast<int>(language->stringcount)) return 0;
    return reinterpret_cast<const wchar_t*>(bank+
        reinterpret_cast<const std::uint32_t*>(bank+16)[stringid]);
}

void* LOCALE_create(void* localefile,int)
{
    return localefile;
}
