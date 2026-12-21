#include "../eagl4anim/ClipSet.h"
#include <cstring>
namespace EAGL4Anim {
void ClipSet::GetWeightedSQT(const float* weights,float* sqtBuffer)
{
    static unsigned char indexTests[1536];
    std::memset(indexTests,0,static_cast<unsigned int>(mMaxSqtIndex));
    Clip** clips=reinterpret_cast<Clip**>(this+1);
    for(int iclip=0;iclip<mNumClips;++iclip) {
        Clip* clip=clips[iclip];
        float clipWeight;
        std::memcpy(&clipWeight,weights+iclip,sizeof(float));
        IndexValuePair* pair=clip->GetPairs();
        IndexValuePair* endPair=pair+clip->GetNumPairs();
        for(;pair<endPair;++pair) {
            const int sqtIndex=pair->mIndex;
            const bool tested=indexTests[sqtIndex]!=0;
            const long double scaledValue=static_cast<float>(clipWeight)*pair->mValue;
            if(!tested) {
                sqtBuffer[sqtIndex]=static_cast<float>(scaledValue);
                indexTests[sqtIndex]=1;
            } else {
                sqtBuffer[sqtIndex]=static_cast<float>(scaledValue+sqtBuffer[sqtIndex]);
            }
        }
    }
}
}
