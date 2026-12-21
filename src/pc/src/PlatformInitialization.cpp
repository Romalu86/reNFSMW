#include <C99Format.h>
#include "../../indep/bware/inc/bware.hpp"
#include <cstdio>
#include "../../indep/src/misc/bFile.hpp"
#include "../../indep/src/misc/BuildRegion.hpp"
#include "../../indep/libs/realcore/6.24.00/include/common/realcore/file.h"
#include "../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <tlhelp32.h>
#include <cstdlib>
#include <cstring>

// PC platform placement and descriptive identifiers are recorded separately.
// PS2 establishes InitPlatform's name, but not a Windows source-file owner.
#if !defined(__MINGW32__)
extern "C" int _stricmp(const char*, const char*);
#endif
extern "C" void _exit(int);
void InitializePrintChannels();
void THREAD_init();
int TIMER_init(int frequency);
char PcFindBootDiscDrive();
bool PcDriveContainsBootData(char drive);
extern char gPcFileFallbackDriveLetter;
extern int pcRegionConfigurationStatus;
extern eBuildRegion pcConfiguredBuildRegion;
extern bool pcAlternateSlusCodeFlag;

// Native zero-filled buffers at0093DC08/0093DD0C, each bounded by260 bytes.
#pragma bss_seg(push, ".bss$X52")
char gPcDiscFileRoot[260];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X53")
char gPcInstallDirectory[260];
#pragma bss_seg(pop)
long long gPcFilesystemCacheSize;
long long gPcFilesystemSwapSize;
char gPcProductRegistrationCode[21];
const char* gPcRegistryLanguageName;
extern unsigned int pcVideoSettingsWords[33];
extern int forceGraphicsDefaults;
extern bool limitLegacyNvidiaShaders;
int gPcBootDiscRescan = 1;
int gPcBootDiscOverride = 1;

// Actual12-byte records at008FB578, followed by the null-name terminator.
struct RegistryLanguageEntry {
    const char* name;
    int language;
    eBuildRegion region;
};
static const RegistryLanguageEntry RegistryLanguages[] = {
    { "English US", 0, BUILD_REGION_AMERICA },
    { "English UK", 0, BUILD_REGION_UK },
    { "French", 1, BUILD_REGION_FRANCE },
    { "German", 2, BUILD_REGION_GERMANY },
    { "Italian", 3, BUILD_REGION_ITALY },
    { "Spanish", 4, BUILD_REGION_SPAIN },
    { "Swedish", 6, BUILD_REGION_EU },
    { "Danish", 7, BUILD_REGION_EU },
    { "Dutch", 5, BUILD_REGION_EU },
    { "Korean", 8, BUILD_REGION_KOREA },
    { "Chinese (Traditional)", 9, BUILD_REGION_TAIWAN },
    { "Chinese (Simplified)", 9, BUILD_REGION_CHINA },
    { "Japanese", 10, BUILD_REGION_JAPAN },
    { "Thai", 11, BUILD_REGION_THAILAND },
    { "Polish", 12, BUILD_REGION_EU },
    { "Finnish", 13, BUILD_REGION_EU },
    { 0, 0, BUILD_REGION_AMERICA }
};

// PC006CB680..006CB9C8. Keep the original failed-open/close behavior and
// registry call arguments, including the reserved value1 in RegSetValueExA.
bool PcLoadPlatformRegistry() {
    HKEY key;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "Software\\Electronic Arts\\EA Games\\Need for Speed Most Wanted\\ergc",
            0, KEY_READ, &key) == ERROR_SUCCESS) {
        DWORD codeType = REG_SZ;
        DWORD codeBytes = 21;
        if (RegQueryValueExA(key, 0, 0, &codeType,
                reinterpret_cast<BYTE*>(gPcProductRegistrationCode), &codeBytes) != ERROR_SUCCESS)
            gPcProductRegistrationCode[0] = 0;
        else
            gPcProductRegistrationCode[20] = 0;
    }
    RegCloseKey(key);

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "Software\\EA Games\\Need for Speed Most Wanted", 0,
            KEY_READ | KEY_WRITE, &key) != ERROR_SUCCESS)
        RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "Software\\EA Games\\Need for Speed Most Wanted", 0, KEY_READ, &key);

    char text[260];
    std::memset(text, 0, sizeof(text));
    DWORD valueType = REG_SZ;
    DWORD valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "Install Dir", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS &&
        GetLongPathNameA(text, text, sizeof(text)) != 0)
        C99Format::Print(gPcInstallDirectory, sizeof(gPcInstallDirectory), "%s", text);

    std::memset(text, 0, sizeof(text));
    valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "CD Drive", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS) {
        const DWORD expandedLength = GetLongPathNameA(text, text, sizeof(text));
        GetLastError();
        if (expandedLength)
            C99Format::Print(gPcDiscFileRoot, sizeof(gPcDiscFileRoot), "%s", text);
    }

    valueBytes = sizeof(text);
    pcVideoSettingsWords[28] = RegQueryValueExA(key, "FirstTime", 0, &valueType,
        reinterpret_cast<BYTE*>(text), &valueBytes) != ERROR_SUCCESS;
    const DWORD firstTime = 1;
    RegSetValueExA(key, "FirstTime", 1, REG_DWORD,
        reinterpret_cast<const BYTE*>(&firstTime), sizeof(firstTime));

    valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "CacheSize", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS)
        gPcFilesystemCacheSize = static_cast<long long>(std::atoi(text));

    valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "SwapSize", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS)
        gPcFilesystemSwapSize = static_cast<long long>(std::atoi(text));

    valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "Language", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS) {
        for (const RegistryLanguageEntry* entry = RegistryLanguages; entry->name; ++entry) {
            if (_stricmp(text, entry->name) == 0) {
                pcRegionConfigurationStatus = entry->language;
                gPcRegistryLanguageName = entry->name;
                pcConfiguredBuildRegion = entry->region;
                break;
            }
        }
    } else {
        pcRegionConfigurationStatus = 0;
    }

    valueBytes = sizeof(text);
    if (RegQueryValueExA(key, "StreamingInstall", 0, &valueType,
            reinterpret_cast<BYTE*>(text), &valueBytes) == ERROR_SUCCESS)
        pcAlternateSlusCodeFlag = _stricmp(text, "off") != 0;
    else
        pcAlternateSlusCodeFlag = true;
    RegCloseKey(key);
    return true;
}

// Actual shared allocator pointer00910EF4 is defined by bMemory.cpp.
extern EA::Allocator::IAllocator* gMemoryAllocator;

// PC006CB9D0..006CBA26. Other options remain exactly as returned by getopts.
void PcApplyDiscFileRoot() {
    FILESYSOPTS options;
    options.size = sizeof(options);
    FILE_getopts(&options);
    options.MaxOpenFiles = 64;
    options.allocator = gMemoryAllocator;
    if (std::strlen(gPcDiscFileRoot) != 0)
        options.cacheSourceRoot = gPcDiscFileRoot;
    FILE_setopts(&options);
}

// PC006CBA70..006CBAEE. The final streaming flag reset follows the disc scan.
void PcInitializeFilePaths() {
    SetErrorMode(1);
    gPcInstallDirectory[0] = 0;
    gPcDiscFileRoot[0] = 0;
    gPcFilesystemCacheSize = 0;
    gPcFilesystemSwapSize = 0;
    PcLoadPlatformRegistry();
    gPcFileFallbackDriveLetter = gPcDiscFileRoot[0];
    PcApplyDiscFileRoot();
    FILE_init(0, 0);
    if (PcFindBootDiscDrive()) {
        pcAlternateSlusCodeFlag = false;
        gPcDiscFileRoot[0] = gPcFileFallbackDriveLetter;
        gPcDiscFileRoot[1] = ':';
        gPcDiscFileRoot[2] = '\\';
        gPcDiscFileRoot[3] = 0;
    } else {
        pcAlternateSlusCodeFlag = false;
    }
}

// PC006CBB70..006CBBFC. Preserve the literal override and marker-file gates.
bool PcConfirmBootMedia() {
    for (;;) {
        const bool found = gPcBootDiscRescan
            ? PcFindBootDiscDrive() != 0
            : PcDriveContainsBootData(gPcFileFallbackDriveLetter);
        gPcBootDiscRescan = found ? 0 : 1;
        if (gPcBootDiscOverride || found || bFileExists("foobar"))
            return true;
        if (MessageBoxA(0, "Please insert Disc 2", "Need For Speed Most Wanted", MB_OKCANCEL) != IDOK)
            return false;
    }
}

// PC006CB400..006CB47C. The failure path uses quick CRT _exit, not exit.
void InitPlatform(int argc, char** argv) {
    bWareInit();
    bMemoryInit();
    InitializePrintChannels();
    THREAD_init();
    TIMER_init(100);
    PcInitializeFilePaths();
    if (!PcConfirmBootMedia()) {
        _exit(0);
    }
    if (argc > 1) {
        if (bStrCmp(argv[1], "/s") == 0)
            forceGraphicsDefaults = 1;
        else if (bStrCmp(argv[1], "/n") == 0)
            limitLegacyNvidiaShaders = false;
    }
}

// PC006CBC00..006CBD12. Keep the four-scan limit, one-second retries, and
// the signed process-count threshold. The Win32 snapshot failure returns false.
bool PcIsProcessCountOverLimit(const char* executableName, int maximumCount) {
    PROCESSENTRY32 process = {};
    char filename[260];
    int count = 0;
    int retries = 3;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    while (snapshot != INVALID_HANDLE_VALUE) {
        process.dwSize = sizeof(process);
        if (Process32First(snapshot, &process)) {
            do {
                const char* separator = std::strrchr(process.szExeFile, '\\');
                std::strcpy(filename, separator ? separator + 1 : process.szExeFile);
                if (_stricmp(executableName, filename) == 0)
                    count = static_cast<int>(static_cast<unsigned int>(count) + 1u);
            } while (Process32Next(snapshot, &process));
        }
        CloseHandle(snapshot);
        --retries;
        if (count <= maximumCount || retries < 0)
            return count > maximumCount;
        Sleep(1000);
        count = 0;
        snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    }
    return false;
}
