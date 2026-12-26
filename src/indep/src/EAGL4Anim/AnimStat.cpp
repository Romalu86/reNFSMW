#include "../eagl4anim/AnimStat.h"
#include "../eagl4anim/eagl4AnimBank.h"
#include <cstring>
namespace EAGL4 { int Print(const char* format,...); }
namespace EAGL4Anim {
BankStat::~BankStat()
{
    if (mBankFileName) EAGL4Internal::EAGL4Free(mBankFileName,std::strlen(mBankFileName)+1);
    delete[] mAnimStats;
}

void BankStat::Init(AnimBank* ab,const char* name)
{
    const unsigned int len=static_cast<unsigned int>(std::strlen(name));
    mBankFileName=static_cast<char*>(EAGL4Internal::EAGL4Malloc(len+1,"EAGL4Anim::BankStat::mBankFileName"));
    std::strcpy(mBankFileName,name);
    mNumLoads=0;
    const int numAnims=ab->GetNumAnims();
    mNumAnims=numAnims;
    mNumAnimNameLookUps=0;
    mAnimStats=new AnimStat[numAnims];
    mBank=ab;
}

bool BankStat::IsTracking(AnimBank* ab,const char* fileName) const
{
    if (fileName) {
        if (mBank) return false;
        return std::strcmp(fileName,mBankFileName)==0 && mNumAnims==ab->GetNumAnims();
    }
    return mBank==ab;
}

AnimStat* BankStat::GetAnimStat(AnimMemoryMap* a)
{
    if (mBank) {
        for (int i=0; i<mNumAnims; ++i)
            if (mBank->GetAnim(i)==a)
                return &mAnimStats[i];
    }
    return 0;
}

void BankStat::Dump() const
{
    EAGL4::Print("BankName: %s\n",mBankFileName);
    EAGL4::Print("#AnimNameLookups: %d\n",mNumAnimNameLookUps);
    EAGL4::Print("#Loads: %d\n",mNumLoads);
    EAGL4::Print("#Anims: %d\n",mNumAnims);
    EAGL4::Print("Animation     #Evals    #DeltaSums    #Frames   #Creates          #CPUCycles\n");
    for (int i=0;i<mNumAnims;++i) {
        AnimStat* stat=mAnimStats+i;
        EAGL4::Print("  %7d %10d    %10d %10d %10d %19d\n",i,stat->mNumEvals,stat->mNumDeltaSums,stat->mNumFrames,stat->mNumFnCreates,stat->mNumCycles);
    }
}

void BankStat::Reset()
{
    for (int i=0;i<mNumAnims;++i) {
        AnimStat* stat=mAnimStats+i;
        stat->mNumEvals=0;
        stat->mNumDeltaSums=0;
        stat->mNumFnCreates=0;
        stat->mNumCycles=0;
    }
}

AllStat::AllStat()
{
    mNumBanks=0;
    for (int i=0;i<100;++i) mBankStats[i]=0;
}

BankStat* AllStat::GetBankStat(AnimBank* ab,const char* fileName)
{
    const int count=mNumBanks;
    for (int i=0;i<count;++i) if (mBankStats[i]->IsTracking(ab,fileName)) return mBankStats[i];
    return 0;
}

AnimStat* AllStat::GetAnimStat(AnimMemoryMap* anim)
{
    const int count=mNumBanks;
    for (int i=0;i<count;++i) {
        BankStat* bank=mBankStats[i];
        if (bank->InMemory()) {
            AnimStat* result=bank->GetAnimStat(anim);
            if (result) return result;
        }
    }
    return 0;
}

void AllStat::TrackBank(AnimBank* ab,const char* fileName)
{
    BankStat* bs=GetBankStat(ab,fileName);
    if (!bs) {
        ++mNumBanks;
        bs=new BankStat;
        bs->Init(ab,fileName);
        mBankStats[mNumBanks-1]=bs;
    }
    bs->IncrementLoads(ab);
}

void AllStat::UnLoadBank(AnimBank* ab )
{
    for (int i=0;i<mNumBanks;++i) {
        mBankStats[i]->UnLoadBank();
        delete mBankStats[i];
        mBankStats[i]=0;
    }
    mNumBanks=0;
}

void AllStat::Dump() const
{
    EAGL4::Print("Animation Statistics: %d banks\n",mNumBanks);
    for (int i=0;i<mNumBanks;++i) mBankStats[i]->Dump();
}

void AllStat::Reset()
{
    for (int i=0;i<mNumBanks;++i) mBankStats[i]->Reset();
}

}

namespace EAGL4Anim {
AllStat::~AllStat()
{
    for (int i=0;i<mNumBanks;++i) delete mBankStats[i];
}
}
