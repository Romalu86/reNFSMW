#include <C99Format.h>
// R26 provisional PC file placement: exact original owner is not established.
#include "../../indep/bware/inc/bware.hpp"
#include "../../indep/src/misc/bFile.hpp"
#include <cstdio>
#include <cstring>
#include <new>

#if defined(_MSC_VER)
extern "C" unsigned long __stdcall GetLogicalDrives();
extern "C" unsigned int __stdcall GetDriveTypeA(const char* root);
#else
extern "C" unsigned long __attribute__((stdcall)) GetLogicalDrives();
extern "C" unsigned int __attribute__((stdcall)) GetDriveTypeA(const char* root);
#endif
extern char gPcFileFallbackDriveLetter;
extern int gPcBootDiscRescan;
extern int gPcBootDiscOverride;
extern char gPcDiscFileRoot[];
// Real no-argument backend boundary. Its SDK parameter geometry remains pending.
void PcApplyDiscFileRoot();

void PcSetDiscFileRoot(char drive)
{
    gPcDiscFileRoot[0]=drive;
    gPcDiscFileRoot[1]=':';
    gPcDiscFileRoot[2]='\\';
    gPcDiscFileRoot[3]=0;
}

bool PcDriveContainsBootData(char drive)
{
    char* path = static_cast<char*>(::operator new[](1024));
    if (!path) return false;
    char previous_drive=gPcFileFallbackDriveLetter;
    gPcFileFallbackDriveLetter=0;
    path[0]=drive;path[1]=':';path[2]='\\';path[3]=0;
    std::strcat(path, "bin.dat");
    bool found=bFileExists(path)!=0;
    gPcFileFallbackDriveLetter=previous_drive;
    ::operator delete(path);
    return found;
}

char PcFindBootDiscDrive()
{
    char drive='A';
    unsigned int mask=1;
    unsigned long drives=GetLogicalDrives();
    bool found=false;
    char* path=new char[1024];
    gPcFileFallbackDriveLetter=0;
    if (!path) return 0;
    for (int index=0;index<32;++index)
    {
        if ((drives&mask)!=0)
        {
            C99Format::Print(path,1024,"%c:\\",static_cast<int>(drive));
            unsigned int type=GetDriveTypeA(path);
            if ((type==5 || gPcBootDiscOverride!=0) && type!=4 && PcDriveContainsBootData(drive))
            {
                found=true;
                break;
            }
        }
        drive=static_cast<char>(static_cast<unsigned char>(drive)+1u);
        mask<<=1;
    }
    delete[] path;
    if (found)
    {
        gPcFileFallbackDriveLetter=drive;
        PcSetDiscFileRoot(drive);
        PcApplyDiscFileRoot();
        return drive;
    }
    gPcFileFallbackDriveLetter=0;
    return 0;
}

bool PcCheckBootDisc()
{
    bool found;
    if (gPcBootDiscRescan!=0) found=PcFindBootDiscDrive()!=0;
    else found=PcDriveContainsBootData(gPcFileFallbackDriveLetter);
    gPcBootDiscRescan=found?0:1;
    if (gPcBootDiscOverride!=0) found=true;
    return found;
}
