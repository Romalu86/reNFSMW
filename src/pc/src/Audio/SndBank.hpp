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
int ValidateBank(int handle);
int BankStorageBytes(int handle);
int MoveBankStorage(void* memory,int handle);
int AddBank(int* handle,void* memory);
const unsigned char* FindBankPatch(const BANKHDR* bank,unsigned int index);
int ReadPatchTimbre(const unsigned char*& cursor,SNDIPATCHHEADER& header);
int PlayBankPatch(int bank,int patch,SNDPLAYOPTS* options);
void NotifyPatchUserData(SNDIPATCHHEADER& patch,int voiceHandle,int type);
int RandomSoundDeviation(int amount);
unsigned int RandomSoundWord();
}
extern "C" int SNDBANK_play(int bank,int patch,SNDPLAYOPTS* options);
extern "C" int SNDBANK_remove(int handle);
extern "C" int SNDstop(int handle);
