#pragma once

enum eBuildRegion
{
    BUILD_REGION_AMERICA = 0,
    BUILD_REGION_EU = 1,
    BUILD_REGION_KOREA = 2,
    BUILD_REGION_JAPAN = 3,
    BUILD_REGION_TAIWAN = 4,
    BUILD_REGION_UK = 5,
    BUILD_REGION_FRANCE = 6,
    BUILD_REGION_GERMANY = 7,
    BUILD_REGION_ITALY = 8,
    BUILD_REGION_SPAIN = 9,
    BUILD_REGION_ROA = 10,
    BUILD_REGION_CHINA = 11,
    BUILD_REGION_THAILAND = 12,
    BUILD_REGION_SOUTHAMERICA = 13,
    BUILD_REGION_ASIA = 10,
    BUILD_REGION_EUROPE = 1
};

eBuildRegion GetBuildRegion();
namespace BuildRegion { bool IsPal(); bool IsEurope(); }

namespace BuildRegion {
    const char* GetAbbreviation();
    bool IsAmerica();
    bool IsKorea();
    bool ShowLanguageSelect();
    const char* GetSlusCode();
    const char* GetLanguageISOCode();
    const char* GetCountryISOCode();
    const char* GetSkuCode();
    bool ShowESRBNotice();
    const char* GetAdvertString();
}

namespace BuildRegion {
    const char* GetName();
    bool IsEuropeEng(); bool IsEuropeFr(); bool IsEuropeGer();
    bool IsEuropeSpan(); bool IsEuropeItal(); bool IsAsia(); bool IsJapan();
    void GetExeFilename(char* filename);
}
bool PcIsNonAmericanBuildRegion();
