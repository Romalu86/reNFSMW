#pragma once
#include "SndRuntime.hpp"
struct BANKHDR {
    int id;
    unsigned char ver,resolved;
    unsigned short numpatches;
    int hdrsize,spusize,iopcpusize;
};
struct BANKLIST { BANKHDR* phdr;signed char locked; };
struct SNDIPATCHHEADER {
    short masterranddetune;
    signed char platformver,numchan;
    short detune,randdetune;
    signed char velmin,velmax,keymin,keymax,priority,basekey,releaseenvelope,numenvelopes,bendrange,pan,randpan;
    unsigned char samplerep;
    signed char vol,randvol,fxlevel0,numuserdata;
    unsigned short rendermode;
    signed char initialenvvol;
    unsigned char lfovollength;
    signed char lfovolrand;
    unsigned char lfopitchlength,lfopitchrand;
    signed char panmult;
    SCALINGTABLE *pvoltable,*pbendtable;
    ENVELOPE* penvelope;
    SCALINGTABLE *plfovol,*plfopitch;
    void* puserdata[4];int userdatasize[4];
    short lfopitchdepth;unsigned short samplerate;
    int totalframes,sustainstart,sustainend;
    int* paudioramaddr;
    int sampleoffset[6],loopoffset[6];
    void* ptimestretchdata[6];
    unsigned short timestretchsize[6],azimuth[6];
    void* ptimbre;
};
namespace SndRuntime {
int ValidateBank(int);
int BankStorageBytes(int);
int MoveBankStorage(void*,int);
int AddBank(int*,void*);
const unsigned char* FindBankPatch(const BANKHDR*,unsigned int);
int ReadPatchTimbre(const unsigned char*&,SNDIPATCHHEADER&);
int PlayBankPatch(int,int,SNDPLAYOPTS*);
void NotifyPatchUserData(SNDIPATCHHEADER&,int,int);
int RandomSoundDeviation(int);
unsigned int RandomSoundWord();
}
extern "C" int SNDBANK_play(int,int,SNDPLAYOPTS*);
extern "C" int SNDBANK_remove(int);
extern "C" int SNDstop(int);
#if defined(_M_IX86)
static_assert(sizeof(BANKHDR)==20 && sizeof(BANKLIST)==8,"Sound bank records");
static_assert(sizeof(SNDIPATCHHEADER)==204,"Sound patch header");
#endif
