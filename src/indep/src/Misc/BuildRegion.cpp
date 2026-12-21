#include "BuildRegion.hpp"

bool BuildRegion::IsPal()
{
    eBuildRegion region = GetBuildRegion();
    if (region == BUILD_REGION_EU || region == BUILD_REGION_UK ||
           region == BUILD_REGION_FRANCE || region == BUILD_REGION_GERMANY ||
           region == BUILD_REGION_ITALY || region == BUILD_REGION_SPAIN) return true;
    return false;
}

// PC 0064A020 | PS2 IsEurope__11BuildRegionv
bool BuildRegion::IsEurope()
{
    eBuildRegion region = GetBuildRegion();
    if (region == BUILD_REGION_EU || region == BUILD_REGION_UK ||
           region == BUILD_REGION_FRANCE || region == BUILD_REGION_GERMANY ||
           region == BUILD_REGION_ITALY || region == BUILD_REGION_SPAIN) return true;
    return false;
}

enum eLanguages { eLANGUAGE_NONE=-1,eLANGUAGE_FIRST=0,eLANGUAGE_ENGLISH=0,
    eLANGUAGE_FRENCH=1,eLANGUAGE_GERMAN=2,eLANGUAGE_ITALIAN=3,eLANGUAGE_SPANISH=4,
    eLANGUAGE_DUTCH=5,eLANGUAGE_SWEDISH=6,eLANGUAGE_DANISH=7,eLANGUAGE_KOREAN=8,
    eLANGUAGE_CHINESE=9,eLANGUAGE_JAPANESE=10,eLANGUAGE_THAI=11,eLANGUAGE_POLISH=12,
    eLANGUAGE_FINNISH=13,eLANGUAGE_LARGEST=14,eLANGUAGE_LABELS=15,eLANGUAGE_MAX=16 };
eLanguages GetCurrentLanguage();
bool GetIsCollectorsEdition();
bool PcUsesAlternateSlusCode();


const char* BuildRegion::GetAbbreviation()
{
    eBuildRegion region=GetBuildRegion();
    if(region==BUILD_REGION_AMERICA)return "NA";
    if(region==BUILD_REGION_EU)return "EU";
    if(region==BUILD_REGION_UK)return "EU";
    if(region==BUILD_REGION_FRANCE)return "EU";
    if(region==BUILD_REGION_GERMANY)return "EU";
    if(region==BUILD_REGION_ITALY)return "EU";
    if(region==BUILD_REGION_SPAIN)return "EU";
    if(region==BUILD_REGION_KOREA)return "KO";
    if(region==BUILD_REGION_JAPAN)return "JP";
    if(region==BUILD_REGION_THAILAND)return "TH";
    if(region==BUILD_REGION_CHINA)return "CH";
    if (region==BUILD_REGION_TAIWAN) {
        return "CH";
    } else {
        return "Unknown BUILD_REGION_xxxx";
    }
}


bool BuildRegion::IsAmerica()
{
    if (GetBuildRegion() == BUILD_REGION_AMERICA) return true;
    return false;
}


bool BuildRegion::IsKorea()
{
    return GetBuildRegion()==BUILD_REGION_KOREA;
}


bool BuildRegion::ShowLanguageSelect()
{
    return false;
}


const char* BuildRegion::GetSlusCode()
{
    return GetIsCollectorsEdition() ? "SLUS_21351" : "SLUS_21267";
}


const char* BuildRegion::GetSkuCode()
{
    return GetBuildRegion()==BUILD_REGION_AMERICA ? "14705" : "SKU_UNKNOWN";
}


bool BuildRegion::ShowESRBNotice()
{
    return GetBuildRegion()==BUILD_REGION_AMERICA;
}


const char* BuildRegion::GetAdvertString()
{
    return GetBuildRegion()==BUILD_REGION_AMERICA ? "NFSMWNA" : "NFSMW";
}


#pragma optimize("s", on)
#pragma inline_depth(1)
const char* BuildRegion::GetLanguageISOCode()
{
    eBuildRegion region=GetBuildRegion();
    if(region==BUILD_REGION_AMERICA)return "EN";
    if(region==BUILD_REGION_EU || region==BUILD_REGION_UK || region==BUILD_REGION_FRANCE ||
       region==BUILD_REGION_GERMANY || region==BUILD_REGION_ITALY || region==BUILD_REGION_SPAIN)
    {
        switch(GetCurrentLanguage())
        {
        case eLANGUAGE_ENGLISH: return "en";
        case eLANGUAGE_FRENCH: return "fr";
        case eLANGUAGE_GERMAN: return "de";
        case eLANGUAGE_ITALIAN: return "it";
        case eLANGUAGE_SPANISH: return "es";
        case eLANGUAGE_DUTCH: return "nl";
        case eLANGUAGE_SWEDISH: return "sv";
        case eLANGUAGE_DANISH: return "da";
        case eLANGUAGE_POLISH: return "pl";
        case eLANGUAGE_FINNISH: return "fi";
        default: return 0;
        }
    }
    if(region==BUILD_REGION_KOREA)return "ko";
    if(region==BUILD_REGION_JAPAN)return "ja";
    return "en";
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("s", on)
#pragma inline_depth(1)
const char* BuildRegion::GetCountryISOCode()
{
    eBuildRegion region=GetBuildRegion();
    if(region==BUILD_REGION_AMERICA)return "US";
    if(region==BUILD_REGION_EU || region==BUILD_REGION_UK || region==BUILD_REGION_FRANCE ||
       region==BUILD_REGION_GERMANY || region==BUILD_REGION_ITALY || region==BUILD_REGION_SPAIN)
    {
        switch(GetCurrentLanguage())
        {
        case eLANGUAGE_ENGLISH: return "GB";
        case eLANGUAGE_FRENCH: return "FR";
        case eLANGUAGE_GERMAN: return "DE";
        case eLANGUAGE_ITALIAN: return "IT";
        case eLANGUAGE_SPANISH: return "ES";
        case eLANGUAGE_DUTCH: return "NL";
        case eLANGUAGE_SWEDISH: return "SE";
        case eLANGUAGE_DANISH: return "DK";
        case eLANGUAGE_POLISH: return "PL";
        case eLANGUAGE_FINNISH: return "FI";
        default: return 0;
        }
    }
    if(region==BUILD_REGION_KOREA)return "KP";
    if(region==BUILD_REGION_JAPAN)return "JP";
    return "??";
}
#pragma inline_depth()
#pragma optimize("", on)

#include "../../bware/inc/bware.hpp"
#include <cstring>

// Native initialized gate008FB574=-1; selection00982D24 is in PE zero-fill.
// Provisional variable spellings; one shared binding for these PC operands.
int pcRegionConfigurationStatus=-1;
eBuildRegion pcConfiguredBuildRegion=BUILD_REGION_AMERICA;
#pragma bss_seg(".bss$465")
bool pcAlternateSlusCodeFlag; // Native00982C30, PE zero-fill.
#pragma bss_seg(MW_ZERO_SECTION)

eBuildRegion GetBuildRegion()
{
    const int status=pcRegionConfigurationStatus;
    const eBuildRegion configured=pcConfiguredBuildRegion;
    return static_cast<eBuildRegion>((static_cast<unsigned int>(status == -1) - 1u) &
        static_cast<unsigned int>(configured));
}

bool PcUsesAlternateSlusCode()
{
    return pcAlternateSlusCodeFlag;
}

bool PcIsNonAmericanBuildRegion()
{
    return GetBuildRegion()!=BUILD_REGION_AMERICA;
}

const char* BuildRegion::GetName()
{
    const eBuildRegion region=GetBuildRegion();
    if(region==BUILD_REGION_AMERICA)return "America";
    if(region==BUILD_REGION_EU)return "Europe";
    if(region==BUILD_REGION_UK)return "EuropeEng";
    if(region==BUILD_REGION_FRANCE)return "EuropeFr";
    if(region==BUILD_REGION_GERMANY)return "EuropeGer";
    if(region==BUILD_REGION_ITALY)return "EuropeItal";
    if(region==BUILD_REGION_SPAIN)return "EuropeSpan";
    if(region==BUILD_REGION_KOREA)return "Korea";
    if(region==BUILD_REGION_JAPAN)return "Japan";
    if(region==BUILD_REGION_THAILAND)return "Thailand";
    if(region==BUILD_REGION_CHINA)return "China";
    if(region==BUILD_REGION_TAIWAN)return "ChinaTraditional";
    return "Unknown BUILD_REGION_xxxx";
}

bool BuildRegion::IsEuropeEng() { return GetBuildRegion()==BUILD_REGION_UK; }
bool BuildRegion::IsEuropeFr() { return GetBuildRegion()==BUILD_REGION_FRANCE; }
bool BuildRegion::IsEuropeGer() { return GetBuildRegion()==BUILD_REGION_GERMANY; }
bool BuildRegion::IsEuropeSpan() { return GetBuildRegion()==BUILD_REGION_SPAIN; }
bool BuildRegion::IsEuropeItal() { return GetBuildRegion()==BUILD_REGION_ITALY; }

bool BuildRegion::IsAsia()
{
    const eBuildRegion region=GetBuildRegion();
    if (region==BUILD_REGION_KOREA || region==BUILD_REGION_JAPAN ||
        region==BUILD_REGION_TAIWAN || region==BUILD_REGION_CHINA || region==BUILD_REGION_THAILAND) return true;
    return false;
}

bool BuildRegion::IsJapan() { return GetBuildRegion()==BUILD_REGION_JAPAN; }

void BuildRegion::GetExeFilename(char* filename)
{
    std::memset(filename,0,32);
    bStrCat(filename,filename,"Nfs");
    bStrCat(filename,filename,"MW");
    bStrCat(filename,filename,"Release");
    bStrCat(filename,filename,"");
    bStrCat(filename,filename,".exe");
}
