#include <cstdint>
#include "../../../bware/inc/bChunk.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../feng/FEWideString.h"
#include "../../misc/BuildRegion.hpp"
#include "../../misc/ResourceLoader.hpp"
#include "../../misc/bFile.hpp"
#include "../../misc/GameFlow.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../MemoryCard/MemoryCard.hpp"
#include <cstring>

int DisableWideStringHistogram=0;

bool ConvertUTF8ToUCS2(unsigned short* destination,int capacity,const unsigned char* source)
{
    const int bytes=static_cast<int>(std::strlen(reinterpret_cast<const char*>(source)));
    int input=0,output=0;
    bool invalid=false;
    while(input<bytes && output<capacity)
    {
        const unsigned int first=source[input++];
        unsigned int value=first;
        if(first>=0x80)
        {
            if((first&0xE0)==0xC0 && input<bytes && (source[input]&0xC0)==0x80)
                value=((first&0x1F)<<6)+(source[input++]&0x3F);
            else if((first&0xF0)==0xE0 && input+1<bytes &&
                (source[input]&0xC0)==0x80 && (source[input+1]&0xC0)==0x80)
            {
                value=(((first<<6)+(source[input]&0x3F))<<6)+(source[input+1]&0x3F);
                input+=2;
                value&=0xFFFF;
                if(value>=0xFF80) value&=0xFF;
            }
            else invalid=true;
        }
        destination[output++]=static_cast<unsigned short>(value);
    }
    destination[output]=0;
    if (!(!invalid)) return false;
    return true;
}

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};

struct FontNameInfo
{
    unsigned int GlobalFonts[8], InGameFonts[8], FrontendFonts[8];
    int GlobalFontsLoaded, InGameFontsLoaded, FrontendFontsLoaded;
};
struct bPrintfLocaleInfo { char decimal_char, group_char, group_len; };
struct LanguageInfo
{
    eLanguages Language;
    char* Name;
    char* Filename;
    FontNameInfo* pFontNameInfo;
    bPrintfLocaleInfo* pbPrintfLocaleInfo;
};
struct StringRecord { unsigned int Hash; unsigned char* PackedString; };
struct LanguageChunkHeader
{
    int HistogramTablePos, NumStringRecords, StringRecordTablePos, StringTablePos;
    void PlatEndianSwap();
};
class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char*,int,const unsigned short*);bool UnpackString(unsigned short*,int,const char*);
    void AddEntry(unsigned short);
protected: int NumEntries;unsigned short EntryTable[3072];
};
FontNameInfo EuropeanFontNameInfo = {
    { 0x545570C6u, 0xA87927BEu, 0x5B9D84DBu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u },
    { 0x01424892u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u },
    { 0xAB6215C1u, 0x0920075Cu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u },
    0, 0, 0
};
bPrintfLocaleInfo EnglishLocaleInfo = { 46, 44, 3 };
bPrintfLocaleInfo FrenchLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo GermanLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo ItalianLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo SpanishLocaleInfo = { 44, 32, 0 };
bPrintfLocaleInfo DutchLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo SwedishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo PolishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo FinnishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo DanishLocaleInfo = { 44, 46, 3 };
LanguageInfo LanguageInfoTable[10] =
{
    { eLANGUAGE_ENGLISH, const_cast<char*>("ENGLISH"), const_cast<char*>("LANGUAGES\\ENGLISH.BIN"), &EuropeanFontNameInfo, &EnglishLocaleInfo },
    { eLANGUAGE_FRENCH, const_cast<char*>("FRENCH"), const_cast<char*>("LANGUAGES\\FRENCH.BIN"), &EuropeanFontNameInfo, &FrenchLocaleInfo },
    { eLANGUAGE_GERMAN, const_cast<char*>("GERMAN"), const_cast<char*>("LANGUAGES\\GERMAN.BIN"), &EuropeanFontNameInfo, &GermanLocaleInfo },
    { eLANGUAGE_ITALIAN, const_cast<char*>("ITALIAN"), const_cast<char*>("LANGUAGES\\ITALIAN.BIN"), &EuropeanFontNameInfo, &ItalianLocaleInfo },
    { eLANGUAGE_SPANISH, const_cast<char*>("SPANISH"), const_cast<char*>("LANGUAGES\\SPANISH.BIN"), &EuropeanFontNameInfo, &SpanishLocaleInfo },
    { eLANGUAGE_DUTCH, const_cast<char*>("DUTCH"), const_cast<char*>("LANGUAGES\\DUTCH.BIN"), &EuropeanFontNameInfo, &DutchLocaleInfo },
    { eLANGUAGE_SWEDISH, const_cast<char*>("SWEDISH"), const_cast<char*>("LANGUAGES\\SWEDISH.BIN"), &EuropeanFontNameInfo, &SwedishLocaleInfo },
    { eLANGUAGE_POLISH, const_cast<char*>("POLISH"), const_cast<char*>("LANGUAGES\\POLISH.BIN"), &EuropeanFontNameInfo, &PolishLocaleInfo },
    { eLANGUAGE_FINNISH, const_cast<char*>("FINNISH"), const_cast<char*>("LANGUAGES\\FINNISH.BIN"), &EuropeanFontNameInfo, &FinnishLocaleInfo },
    { eLANGUAGE_DANISH, const_cast<char*>("DANISH"), const_cast<char*>("LANGUAGES\\DANISH.BIN"), &EuropeanFontNameInfo, &DanishLocaleInfo },
};
eLanguages CurrentLanguage = eLANGUAGE_NONE;
#pragma bss_seg(".bss$232")
unsigned int NumStringRecords;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$233")
unsigned char* PackedStringTable;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$234")
StringRecord* RecordTable;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$235")
WideCharHistogram* pWideCharHistogram;
#pragma bss_seg(MW_ZERO_SECTION)
struct FontSizeInfo { unsigned int Hash; int Size; };
FontSizeInfo FontSizeInfoTable[11] = {
    {0x545570C6u,0}, {0x0920075Cu,0x40000}, {0x5B9D84DBu,0x10000},
    {0x9583AA1Au,0x100000}, {0xA87927BEu,0x10000}, {0xAB6215C1u,0x10000},
    {0xBBBA71C2u,0x4000}, {0xDCA5485Au,0x40000}, {0x833A8678u,0x80000},
    {0xF88A75F9u,0x40000}, {0x71C777D7u,0x80000}
};
int LanguageMemoryPoolNumber = -1;
void* pLanguageMemoryPoolMemory = 0;
int LanguageMemoryPoolSize = 0;
ResourceFile* pLanguageResourceFile = 0;
#pragma data_seg(push, ".data$525")
eLanguages ExcludeCycleLanguages[1] = {eLANGUAGE_JAPANESE};
#pragma data_seg(pop)

// PC 0056B7B0 | PS2 GetLanguageInfo__F10eLanguages
LanguageInfo* GetLanguageInfo(eLanguages language)
{
    for (int i = 0; i < 10; ++i)
        if (LanguageInfoTable[i].Language == language) return &LanguageInfoTable[i];
    return 0;
}

void InitLocalization()
{
    LanguageInfo* info = GetLanguageInfo(BuildRegion::IsKorea() ? eLANGUAGE_KOREAN : eLANGUAGE_ENGLISH);
    int total_font_size = 0;
    int n = 0;
    while (info->pFontNameInfo->GlobalFonts[n] != 0)
    {
        int font_size = -1;
        for (int i = 0; i < 11; ++i)
        {
            if (FontSizeInfoTable[i].Hash == info->pFontNameInfo->GlobalFonts[n])
            {
                font_size = FontSizeInfoTable[i].Size;
                break;
            }
        }
        if (font_size >= 0) total_font_size += font_size;
        ++n;
    }
    LanguageMemoryPoolSize = (total_font_size + 0x37FC8) & ~63;
    if (LanguageMemoryPoolNumber != 0)
    {
        LanguageMemoryPoolNumber = bGetFreeMemoryPoolNum();
        pLanguageMemoryPoolMemory = bMalloc(LanguageMemoryPoolSize,0);
        bInitMemoryPool(LanguageMemoryPoolNumber,pLanguageMemoryPoolMemory,LanguageMemoryPoolSize,"LanguageMemoryPool");
    }
    eLoadStreamingTexturePack("LANGUAGES\\LANGUAGETEXTURES.BIN",0,0,0);
    eWaitForStreamingTexturePackLoading("LANGUAGES\\LANGUAGETEXTURES.BIN");
}

void LanguageHasChanged(eLanguages new_language )
{
    if (FEDatabase) {
        if (CurrentLanguage != eLANGUAGE_ENGLISH)
            FEDatabase->GetGameplaySettings()->SpeedoUnits = 1;
        else
            FEDatabase->GetGameplaySettings()->SpeedoUnits = 0;
    }
    cFEng::Get()->MakeLoadedPackagesDirty();
}

void LoadLanguageResources(bool load_global, bool load_frontend, bool load_ingame, bool blocking)
{
    LanguageInfo* info = GetLanguageInfo(CurrentLanguage);
    if (!load_global)
    {
        UnloadResourceFile(pLanguageResourceFile);
        pLanguageResourceFile = 0;
        if (info->pFontNameInfo->GlobalFontsLoaded)
        {
            eUnloadStreamingTexture(info->pFontNameInfo->GlobalFonts,8);
            info->pFontNameInfo->GlobalFontsLoaded = 0;
        }
    }
    if (!load_frontend && info->pFontNameInfo->FrontendFontsLoaded)
    {
        eUnloadStreamingTexture(info->pFontNameInfo->FrontendFonts,8);
        info->pFontNameInfo->FrontendFontsLoaded = 0;
    }
    if (!load_ingame && info->pFontNameInfo->InGameFontsLoaded)
    {
        eUnloadStreamingTexture(info->pFontNameInfo->InGameFonts,8);
        info->pFontNameInfo->InGameFontsLoaded = 0;
    }
    if (load_global)
    {
        if (!pLanguageResourceFile)
        {
            pLanguageResourceFile = CreateResourceFile(info->Filename,RESOURCE_FILE_LANGUAGE,0,0,0);
            int pool = 0;
            int file_size = bFileSize(info->Filename);
            if (bLargestMalloc(LanguageMemoryPoolNumber) >= file_size + 0x80) pool = LanguageMemoryPoolNumber;
            pLanguageResourceFile->SetAllocationParams((pool & 15) | 0x2000,info->Filename);
            pLanguageResourceFile->BeginLoading(0,0);
            if (blocking) WaitForResourceLoadingComplete();
        }
        if (!info->pFontNameInfo->GlobalFontsLoaded)
        {
            eLoadStreamingTexture(info->pFontNameInfo->GlobalFonts,8,0,0,LanguageMemoryPoolNumber);
            info->pFontNameInfo->GlobalFontsLoaded = 1;
        }
    }
    if (load_frontend && !info->pFontNameInfo->FrontendFontsLoaded)
    {
        eLoadStreamingTexture(info->pFontNameInfo->FrontendFonts,8,0,0,LanguageMemoryPoolNumber);
        info->pFontNameInfo->FrontendFontsLoaded = 1;
    }
    if (load_ingame && !info->pFontNameInfo->InGameFontsLoaded)
    {
        eLoadStreamingTexture(info->pFontNameInfo->InGameFonts,8,0,0,LanguageMemoryPoolNumber);
        info->pFontNameInfo->InGameFontsLoaded = 1;
    }
    if (blocking) eWaitForStreamingTexturePackLoading("LANGUAGES\\LANGUAGETEXTURES.BIN");
}

#pragma auto_inline(off)
void SetCurrentLanguage(eLanguages new_language)
{
    if (new_language == CurrentLanguage) return;
    if (CurrentLanguage != eLANGUAGE_NONE) LoadLanguageResources(false,false,false,false);
    CurrentLanguage = new_language;
    if (new_language != eLANGUAGE_NONE)
    {
        LoadLanguageResources(true,TheGameFlowManager.IsInFrontend(),TheGameFlowManager.IsInGame(),true);
        LanguageInfo* langInfo = GetLanguageInfo(CurrentLanguage);
        if (langInfo)
        {
            bPrintfLocaleInfo locInfo = *langInfo->pbPrintfLocaleInfo;
            bPrintfSetLocaleInfo(locInfo.decimal_char,locInfo.group_char,locInfo.group_len);
        }
        LanguageHasChanged(CurrentLanguage);
    }
    if (FEDatabase && !FEDatabase->GetUserProfile(0)->IsProfileNamed())
        FEDatabase->GetUserProfile(0)->SetProfileName(0,true);
    MemoryCard::LoadLocale(CurrentLanguage);
}
#pragma auto_inline(on)

void LanguageChangerCallback(int dir)
{
    dir = dir > 0 ? 1 : -1;
    eLanguages new_language = CurrentLanguage;
    for (;;)
    {
        new_language = static_cast<eLanguages>(new_language + dir);
        if (new_language >= eLANGUAGE_MAX) new_language = eLANGUAGE_FIRST;
        else if (new_language <= eLANGUAGE_FIRST) new_language = eLANGUAGE_MAX;
        if (new_language == CurrentLanguage) return;
        bool exclude_this_language = false;
        LanguageInfo* info = GetLanguageInfo(new_language);
        if (!info || !bFileExists(info->Filename)) exclude_this_language = true;
        for (int i = 0; i < 1; ++i)
            if (new_language == ExcludeCycleLanguages[i]) exclude_this_language = true;
        if (!exclude_this_language)
        {
            SetCurrentLanguage(new_language);
            return;
        }
    }
}

// PC 0056B7E0 | PS2 GetLanguageName__F10eLanguages
char* GetLanguageName(eLanguages language)
{
    LanguageInfo* info = GetLanguageInfo(language);
    return info ? info->Name : const_cast<char*>("UNKNOWN");
}

// PC 0056BB20 | PS2 GetCurrentLanguage__Fv
eLanguages GetCurrentLanguage()
{ return CurrentLanguage; }

// PC 0056BB30 | PS2 WideToCharString__FPcUiPCs
void WideToCharString(char* destination, unsigned int capacity, const short* source)
{
    if (!destination || !source) return;
    unsigned int count = 0;
    while (*source && count < capacity - 1)
    {
        if (*source >= 0 && *source <= 0xFF)
        {
            *destination++ = static_cast<char>(*source++);
            ++count;
        }
        else ++source;
    }
    *destination = 0;
}

// PC 0057E860 | PS2 PackedStringToWideString__FPUsiPCc
void PackedStringToWideString(unsigned short* destination, int capacity, const char* source)
{
    if (!pWideCharHistogram) bStrCpy(destination, source);
    else pWideCharHistogram->UnpackString(destination, capacity, source);
}

// PC 0057E8A0 | PS2 WideStringToPackedString__FPciPCUs
void WideStringToPackedString(char* destination, int capacity, const unsigned short* source)
{
    pWideCharHistogram->PackString(destination, capacity, source);
}

// PC 0057E8C0 | PS2 __as__12FEWideStringPCc
FEWideString& FEWideString::operator=(const char* source)
{
    short wide[1024];
    PackedStringToWideString(reinterpret_cast<unsigned short*>(wide), sizeof(wide), source);
    *this = wide;
    return *this;
}

// PC 0056BB80 | PS2 SearchForString__FUi
static const unsigned char* SearchForString(unsigned int hash)
{
    if (!RecordTable) return 0;
    unsigned int top = 0;
    unsigned int bottom = NumStringRecords - 1;
    unsigned int middle = bottom >> 1;
    for (;;)
    {
        unsigned int value = RecordTable[middle].Hash;
        if (value == hash) return RecordTable[middle].PackedString;
        if (bottom - top <= 2)
        {
            if (RecordTable[top].Hash == hash) return RecordTable[top].PackedString;
            if (value == hash) return RecordTable[middle].PackedString;
            if (RecordTable[bottom].Hash == hash) return RecordTable[bottom].PackedString;
        }
        if (middle == top) return 0;
        if (value > hash) bottom = middle;
        if (value < hash) top = middle;
        middle = (bottom + top) >> 1;
    }
}

// PC 0056BC00 | PS2 DoesStringExist__FUi
bool DoesStringExist(unsigned int hash)
{ if (SearchForString(hash)) return true; return false; }

// PC 0056BC10 | PS2 GetLocalizedString__FUi
char* GetLocalizedString(unsigned int hash)
{
    const unsigned char* result = SearchForString(hash);
    if (!result) result = SearchForString(0x9BB9CCC3u);
    return reinterpret_cast<char*>(const_cast<unsigned char*>(result));
}

// PC 0056BC30 | PS2 GetLocalizedString__FPcUiUi
void GetLocalizedString(char* destination, unsigned int capacity, unsigned int hash)
{
    bStrNCpy(destination, GetLocalizedString(hash), static_cast<int>(capacity));
}

// PC 0056BC60 | PS2 GetTranslatedString__Fi
char* GetTranslatedString(int hash)
{ return GetLocalizedString(static_cast<unsigned int>(hash)); }

// PC 0057E920 | PS2 GetLocalizedWideString__FPsiUi
bool GetLocalizedWideString(short* destination, int capacity, unsigned int hash)
{
    const unsigned char* result = SearchForString(hash);
    if (!result) return false;
    PackedStringToWideString(reinterpret_cast<unsigned short*>(destination), capacity, reinterpret_cast<const char*>(result));
    return true;
}

// PC 0057E960 | PS2 LoaderLanguage__FP6bChunk
int LoaderLanguage(bChunk* chunk)
{
    if (chunk->GetID() == 0x39000u) {
        LanguageChunkHeader* header = reinterpret_cast<LanguageChunkHeader*>(chunk->GetData());
        NumStringRecords = static_cast<unsigned int>(header->NumStringRecords);
        pWideCharHistogram = reinterpret_cast<WideCharHistogram*>(reinterpret_cast<char*>(header) + header->HistogramTablePos);
        RecordTable = reinterpret_cast<StringRecord*>(reinterpret_cast<char*>(header) + header->StringRecordTablePos);
        PackedStringTable = reinterpret_cast<unsigned char*>(header) + header->StringTablePos;
        for (unsigned int i = 0; i < NumStringRecords; ++i)
            RecordTable[i].PackedString = PackedStringTable + reinterpret_cast<std::uintptr_t>(RecordTable[i].PackedString);
        return 1;
    }
    return 0;
}

// PC 0056BD10 | PS2 UnloaderLanguage__FP6bChunk
int UnloaderLanguage(bChunk* chunk)
{
    if (chunk->GetID() != 0x39000u) return 0;
    NumStringRecords = 0;
    PackedStringTable = 0;
    RecordTable = 0;
    pWideCharHistogram = 0;
    return 1;
}

int PcGetConfiguredLanguage();
void LoadCurrentLanguage()
{ SetCurrentLanguage(static_cast<eLanguages>(PcGetConfiguredLanguage())); }

#include "../MenuScreens/Common/feDialogBox.hpp"

// PC 005985C0 | PS2 ShowMessage__15DialogInterfacePCcT112eDialogTitleUie
int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowMessage(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598700 | PS2 ShowOk__15DialogInterfacePCcT112eDialogTitleUie
int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowOk(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598850 | PS2 ShowOkCancel__15DialogInterfacePCcT112eDialogTitleUie
int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowOkCancel(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 005989B0 | PS2 ShowOneButton__15DialogInterfacePCcT112eDialogTitleUiUiUiUie
int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,cancel_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598A60 | PS2 ShowOneButton__15DialogInterfacePCcT112eDialogTitleUiUiUie
int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,button_pressed_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598C00 | PS2 ShowTwoButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUi19eDialogFirstButtonsUie
int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,cancel_message,true,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598DD0 | PS2 ShowTwoButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUi19eDialogFirstButtonsUie
int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,0,false,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

// PC 00598FA0 | PS2 ShowThreeButtons__15DialogInterfacePCcT112eDialogTitleUiUiUiUiUiUiUi19eDialogFirstButtonsUie
int DialogInterface::ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowThreeButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button3_text_hash,button1_pressed_message,button2_pressed_message,button3_pressed_message,cancel_message,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}


void CareerSettings::Default()
{
    CurrentCar=0;SpecialFlags=0;CurrentBin=16;AdaptiveDifficulty=0;CurrentCash=0;
    for(int i=0;i<150;++i)
    {
        SMSMessages[i].SetHandle(static_cast<unsigned short>(i));
        if(!DoesStringExist(SMSMessages[i].GetMsgHash())) SMSMessages[i].SetHandle(0xFF);
        SMSMessages[i].Flags=0;
    }
    smsSortOrder_=0;
}

#include "../hud/FEPkg_Hud.hpp"
#include "../../world/OnlineManager.hpp"

void OnlineHUDSupport::Update(IPlayer* player)
{
    (void)player;
    if(!mIGenericMessage)
        IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface(&mIGenericMessage);
    OnlineRacer* racer=TheOnlineManager.GetLocalRacer();
    if(!(racer->GetEndRaceCountdown()>=0.0f)) return;
    const float seconds=racer->GetEndRaceCountdown();
    char message[128]={0};
    if(racer->IsFinishedRacing()) return;
    Timer countdown(static_cast<int>(static_cast<long long>(
        static_cast<float>(seconds)*4000.0f+0.5f)));
    char timeText[32];
    countdown.PrintToString(timeText,0);
    bSPrintf(message,"%s!\n%s",GetLocalizedString(0x862A0519u),timeText);
    if (seconds>10.0f)
        mIGenericMessage->RequestGenericMessage(message,true,0x821E6378u,0,0,GenericMessage_Priority_3);
    else
        mIGenericMessage->RequestGenericMessage(message,true,0x4F79CBA2u,0,0,GenericMessage_Priority_3);
}
