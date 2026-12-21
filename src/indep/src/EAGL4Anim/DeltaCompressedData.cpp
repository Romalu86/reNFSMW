#include "../eagl4anim/DeltaCompressedData.h"
#include <cstring>
namespace EAGL4Anim {

void DeltaCompressedData::DecompressValues(int startDof,int numDofs,int prevFrame,int currFrame,const float* prevValues,float* currValues) const
{
    if(currFrame==prevFrame)return;
    const unsigned char* dataBlock=GetDataBlock();
    const DofInfo* dofInfoStart=reinterpret_cast<const DofInfo*>(dataBlock)+startDof;
    if(currFrame<prevFrame || currFrame==0 || prevFrame==-1) {
        const DofInfo* dofInfo=dofInfoStart;
        for(int idof=0;idof<numDofs;++idof,++dofInfo)
            currValues[idof]=dofInfo->mStartValue;
        prevFrame=0;
    } else if(currValues!=prevValues) {
        // VC7.1 expands this to the native forward REP MOVSD.
        std::memcpy(currValues,prevValues,numDofs*sizeof(float));
    }
    if(currFrame==0)return;
    const int totalDofs=mNumDofs;
    const unsigned char* deltaBlock=dataBlock+totalDofs*sizeof(DofInfo);
    switch(mNumQuantBits) {
    case 16: {
        const unsigned short* delta16=reinterpret_cast<const unsigned short*>(deltaBlock)+prevFrame*totalDofs+startDof;
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            const DofInfo* dofInfo=dofInfoStart;
            for(int idof=0;idof<numDofs;++idof,++dofInfo) {
                const float quant=static_cast<float>(*delta16++);
                currValues[idof] += static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin;
            }
        }
        break;
    }
    case 8: {
        const unsigned char* delta8=deltaBlock+prevFrame*totalDofs+startDof;
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            const DofInfo* dofInfo=dofInfoStart;
            for(int idof=0;idof<numDofs;++idof,++dofInfo) {
                const float quant=static_cast<float>(*delta8++);
                const float minimum=dofInfo->mQuantMin;
                currValues[idof] += static_cast<long double>(quant)*dofInfo->mQuantRange+minimum;
            }
        }
        break;
    }
    case 4: {
        // The native startDof addition is a byte offset, including on the odd-start branch.
        const unsigned char* delta4=deltaBlock+prevFrame*((totalDofs+1)>>1)+startDof;
        const int endDof=numDofs-1;
        if((startDof&1)==0) {
            for(int iframe=prevFrame;iframe<currFrame;++iframe) {
                int idof=0;
                const DofInfo* dofInfo=dofInfoStart;
                while(idof<endDof) {
                    const unsigned char quant=*delta4++;
                    currValues[idof] = (static_cast<float>(quant&15)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                    ++idof;++dofInfo;
                    currValues[idof] = (static_cast<float>(quant>>4)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                    ++idof;++dofInfo;
                }
                if(numDofs&1) {
                    const unsigned char quant=*delta4++;
                    currValues[idof] = (static_cast<float>(quant&15)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                }
            }
        } else {
            for(int iframe=prevFrame;iframe<currFrame;++iframe) {
                int idof=0;
                const DofInfo* dofInfo=dofInfoStart;
                if(idof<endDof) {
                    const unsigned char quant=*delta4++;
                    currValues[idof] = (static_cast<float>(quant>>4)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                    ++idof;++dofInfo;
                }
                while(idof<endDof) {
                    const unsigned char quant=*delta4++;
                    currValues[idof] = (static_cast<float>(quant&15)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                    ++idof;++dofInfo;
                    currValues[idof] = (static_cast<float>(quant>>4)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                    ++idof;++dofInfo;
                }
                if(endDof&1) {
                    const unsigned char quant=*delta4++;
                    currValues[idof] = (static_cast<float>(quant&15)*dofInfo->mQuantRange+currValues[idof])+dofInfo->mQuantMin;
                }
            }
        }
        break;
    }
    }
}

void DeltaCompressedData::DecompressValuesIndexed(int startDof,int numDofs,int prevFrame,int currFrame,const float* prevValues,float* currValues,int valuesPerIndex,unsigned short* indices,float scale) const
{
    if(currFrame==prevFrame)return;
    const unsigned char* dataBlock=GetDataBlock();
    const DofInfo* dofInfoStart=reinterpret_cast<const DofInfo*>(dataBlock)+startDof;
    const int numStrides=numDofs/valuesPerIndex;
    if(currFrame==0 || prevFrame==-1 || currFrame<prevFrame) {
        const DofInfo* dofInfo=dofInfoStart;
        for(int istride=0;istride<numStrides;++istride) {
            const int index=indices[istride];
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo)
                std::memcpy(currValues+index+ioffset,&dofInfo->mStartValue,sizeof(float));
        }
        prevFrame=0;
    } else {
        int idof=0;
        for(int istride=0;istride<numStrides;++istride) {
            const int index=indices[istride];
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++idof)
                std::memcpy(currValues+index+ioffset,prevValues+idof,sizeof(float));
        }
    }
    if(currFrame==0)return;
    const int totalDofs=mNumDofs;
    const unsigned char* deltaBlock=dataBlock+totalDofs*sizeof(DofInfo);
    switch(mNumQuantBits) {
    case 16: {
        const unsigned short* delta16=reinterpret_cast<const unsigned short*>(deltaBlock)+prevFrame*totalDofs;
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            const DofInfo* dofInfo=dofInfoStart;
            for(int istride=0;istride<numStrides;++istride) {
                const int index=indices[istride];
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned short quant=*delta16++;
                    currValues[index+ioffset]=static_cast<float>(((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)*scale)+currValues[index+ioffset]);
                }
            }
        }
        break;
    }
    case 8: {
        const unsigned char* delta8=deltaBlock+prevFrame*totalDofs;
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            const DofInfo* dofInfo=dofInfoStart;
            for(int istride=0;istride<numStrides;++istride) {
                const int index=indices[istride];
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned char quant=*delta8++;
                    currValues[index+ioffset]=static_cast<float>(((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)*scale)+currValues[index+ioffset]);
                }
            }
        }
        break;
    }
    case 4: {
        const unsigned char* delta4=deltaBlock+prevFrame*((totalDofs+1)/2);
        // Native AND 0xFFFFFFFE / NEG / SBB / INC tests all bits above bit zero.
        bool dofEven=(static_cast<unsigned int>(startDof)&0xFFFFFFFEu)==0;
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            const DofInfo* dofInfo=dofInfoStart;
            for(int istride=0;istride<numStrides;++istride) {
                const int index=indices[istride];
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    unsigned char quant=*delta4;
                    if(dofEven)quant&=15;
                    else {quant>>=4;++delta4;}
                    dofEven=!dofEven;
                    currValues[index+ioffset]=static_cast<float>(((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)*scale)+currValues[index+ioffset]);
                }
            }
            if(!dofEven) {++delta4;dofEven=true;}
        }
        break;
    }
    }
}

void DeltaCompressedData::DecompressValues(int valuesPerIndex,int prevFrame,int currFrame,const float* prevValues,float* currValues,int numDofMask,const unsigned short* dofMask) const
{
    if(currFrame==prevFrame)return;
    const unsigned char* dataBlock=GetDataBlock();
    if(currFrame<prevFrame || currFrame==0 || prevFrame==-1) {
        for(int idof=0;idof<numDofMask;++idof) {
            const int index=dofMask[idof]*valuesPerIndex;
            const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+index;
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo)
                std::memcpy(currValues+index+ioffset,&dofInfo->mStartValue,sizeof(float));
        }
        prevFrame=0;
    } else if(currValues!=prevValues) {
        for(int idof=0;idof<numDofMask;++idof) {
            const int index=dofMask[idof]*valuesPerIndex;
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset)
                std::memcpy(currValues+index+ioffset,prevValues+index+ioffset,sizeof(float));
        }
    }
    if(currFrame==0)return;
    const unsigned char* deltaBlock=dataBlock+GetDeltaDataOffset();
    switch(mNumQuantBits) {
    case 16:
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            for(int idof=0;idof<numDofMask;++idof) {
                const int index=dofMask[idof]*valuesPerIndex;
                const unsigned short* delta16=reinterpret_cast<const unsigned short*>(deltaBlock)+iframe*mNumDofs+index;
                const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+index;
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned short quant=*delta16++;
                    currValues[index+ioffset]=static_cast<float>((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)+currValues[index+ioffset]);
                }
            }
        }
        break;
    case 8:
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            for(int idof=0;idof<numDofMask;++idof) {
                const int index=dofMask[idof]*valuesPerIndex;
                const unsigned char* delta8=deltaBlock+iframe*mNumDofs+index;
                const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+index;
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned char quant=*delta8++;
                    if(ioffset<(valuesPerIndex&~3))
                        currValues[index+ioffset]=static_cast<float>((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)+currValues[index+ioffset]);
                    else
                        currValues[index+ioffset]=static_cast<float>((static_cast<long double>(quant)*dofInfo->mQuantRange+currValues[index+ioffset])+dofInfo->mQuantMin);
                }
            }
        }
        break;
    }
}

void DeltaCompressedData::DecompressValuesIndexed(int prevFrame,int currFrame,const float* prevValues,float* currValues,int valuesPerIndex,unsigned short* indices,float scale,int numDofMask,const unsigned short* dofMask) const
{
    if(currFrame==prevFrame)return;
    const unsigned char* dataBlock=GetDataBlock();
    if(currFrame==0 || prevFrame==-1 || currFrame<prevFrame) {
        for(int idof=0;idof<numDofMask;++idof) {
            const unsigned short bone=dofMask[idof];
            const int index=indices[bone];
            const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+bone*valuesPerIndex;
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo)
                std::memcpy(currValues+index+ioffset,&dofInfo->mStartValue,sizeof(float));
        }
        prevFrame=0;
    } else {
        for(int idof=0;idof<numDofMask;++idof) {
            const int index=indices[dofMask[idof]];
            for(int ioffset=0;ioffset<valuesPerIndex;++ioffset)
                std::memcpy(currValues+index+ioffset,prevValues+dofMask[idof]*valuesPerIndex+ioffset,sizeof(float));
        }
    }
    if(currFrame==0)return;
    const unsigned char* deltaBlock=dataBlock+GetDeltaDataOffset();
    switch(mNumQuantBits) {
    case 16:
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            for(int idof=0;idof<numDofMask;++idof) {
                const unsigned short bone=dofMask[idof];
                const int index=bone*valuesPerIndex;
                const unsigned short* delta16=reinterpret_cast<const unsigned short*>(deltaBlock)+iframe*mNumDofs+index;
                const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+index;
                const int destination=indices[bone];
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned short quant=*delta16++;
                    currValues[destination+ioffset]=static_cast<float>(((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)*scale)+currValues[destination+ioffset]);
                }
            }
        }
        break;
    case 8:
        for(int iframe=prevFrame;iframe<currFrame;++iframe) {
            for(int idof=0;idof<numDofMask;++idof) {
                const unsigned short bone=dofMask[idof];
                const int index=bone*valuesPerIndex;
                const unsigned char* delta8=deltaBlock+iframe*mNumDofs+index;
                const DofInfo* dofInfo=reinterpret_cast<const DofInfo*>(dataBlock)+index;
                const int destination=indices[bone];
                for(int ioffset=0;ioffset<valuesPerIndex;++ioffset,++dofInfo) {
                    const unsigned char quant=*delta8++;
                    currValues[destination+ioffset]=static_cast<float>(((static_cast<long double>(quant)*dofInfo->mQuantRange+dofInfo->mQuantMin)*scale)+currValues[destination+ioffset]);
                }
            }
        }
        break;
    }
}
}
