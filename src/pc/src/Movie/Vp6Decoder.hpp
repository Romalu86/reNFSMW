#pragma once
#include <cstddef>

struct BOOL_CODER
{
    unsigned int lowvalue,range,value;
    int count;
    unsigned int pos;
    unsigned char* buffer;
    unsigned int MeasureCost,BitCounter;
};

struct FRAME_HEADER
{
    unsigned char* buffer;
    unsigned int value;
    int bits_available;
    unsigned int pos;
};

struct CONFIG_TYPE
{
    unsigned int VideoFrameWidth,VideoFrameHeight;
    int YStride,UVStride;
    unsigned int HFragPixels,VFragPixels;
    unsigned int HScale,HRatio,VScale,VRatio;
    unsigned int ScalingMode,Interlaced,ExpandedFrameWidth,ExpandedFrameHeight;
};

struct QUANTIZER
{
    unsigned int FrameQIndex,ThisFrameQuantizerValue;
    short round[8],mult[8],zbin[8];
    unsigned int LastQuantizerValue;
    unsigned int QThreshTable[64];
    const unsigned int* transIndex;
    unsigned char quant_index[64];
    short* dequant_coeffs[2];
    short* dequant_coeffsAlloc[2];
    int QuantCoeffs[2][64],QuantRound[2][64],ZeroBinSize[2][64],ZlrZbinCorrections[2][64];
};

struct YUV_BUFFER_CONFIG
{
    int YWidth,YHeight,YStride,UVWidth,UVHeight,UVStride;
    unsigned char *YBuffer,*UBuffer,*VBuffer,*YBufferStart;
};

struct MOTION_VECTOR { short x,y; };
enum CODING_MODE
{
    CODE_INTER_NO_MV,CODE_INTRA,CODE_INTER_PLUS_MV,CODE_INTER_NEAREST_MV,CODE_INTER_NEAR_MV,
    CODE_USING_GOLDEN,CODE_GOLDEN_MV,CODE_INTER_FOURMV,CODE_GOLD_NEAREST_MV,CODE_GOLD_NEAR_MV,
    DO_NOT_CODE=16
};
enum BLOCK_POSITION { TOP_LEFT_Y_BLOCK,TOP_RIGHT_Y_BLOCK,BOTTOM_LEFT_Y_BLOCK,BOTTOM_RIGHT_Y_BLOCK,U_BLOCK,V_BLOCK };

struct BLOCK_CONTEXT
{
    unsigned char Token;
    CODING_MODE Mode;
    unsigned short Frame;
    short Dc;
    unsigned char unused[3];
};

struct FRAME_CONTEXT
{
    BLOCK_CONTEXT LeftY[2],LeftU,LeftV;
    BLOCK_CONTEXT *AboveY,*AboveU,*AboveV,*AboveYAlloc,*AboveUAlloc,*AboveVAlloc;
    short LastDcY[4],LastDcU[4],LastDcV[4];
};

struct MACROBLOCK_INFO
{
    short (*CoeffsAlloc)[64];
    short (*Coeffs)[64];
    CODING_MODE Mode,BlockMode[6];
    MOTION_VECTOR Mv[6],NearestInterMVect,NearInterMVect;
    int NearestMvIndex;
    MOTION_VECTOR NearestGoldMVect,NearGoldMVect;
    int NearestGMvIndex;
    unsigned int MBrow,MBcol;
    BLOCK_POSITION bp;
    unsigned int Source,SourceY,SourceX;
    int CurrentSourceStride;
    unsigned int Recon;
    int CurrentReconStride;
    unsigned int Plane;
    int MvShift,MvModMask,FrameSourceStride,FrameReconStride;
    unsigned int SourcePtr[6],ReconPtr[6];
    BLOCK_CONTEXT *Above,*Left;
    short* LastDc;
    int Interlaced;
};

struct FRAG_INFO
{
    unsigned int FragCodingMode:4;
    int MVectorX:8,MVectorY:8;
};

struct BITREADER
{
    int bitsinremainder;
    unsigned int remainder;
    unsigned char* position;
};
struct RAW_BUFFER
{
    unsigned int pos;
    int byte_bit_offset;
    unsigned int DataBlock;
    unsigned char* Buffer;
};

struct tokenorptr { unsigned int selector:1,value:7; };
struct HUFF_NODE
{
    union { char l; tokenorptr left; } leftunion;
    union { char r; tokenorptr right; } rightunion;
    unsigned char freq;
};

struct POSTPROC_INSTANCE
{
    int Vp3VersionNo,FrameType,PostProcessingLevel,FrameQIndex;
    unsigned char *LastFrameRecon,*PostProcessBuffer,*FragInfo;
    unsigned int FragInfoElementSize,FragInfoCodedMask;
    int *FragQIndex,*FragmentVariances;
    unsigned char* FragDeblockingFlag;
    int *BoundingValuePtr,*FiltBoundingValue,*DeblockValuePtr,*DeblockBoundingValue;
    CONFIG_TYPE Configuration;
    unsigned int ReconYDataOffset,ReconUDataOffset,ReconVDataOffset;
    unsigned int YPlaneFragments,UVPlaneFragments,UnitFragments,HFragments,VFragments;
    int YStride,UVStride;
    int *FiltBoundingValueAlloc,*DeblockBoundingValueAlloc,*FragQIndexAlloc,*FragmentVariancesAlloc;
    unsigned char* FragDeblockingFlagAlloc;
    unsigned int MVBorder;
    unsigned char *IntermediateBufferAlloc,*IntermediateBuffer;
    unsigned int DeInterlaceMode,AddNoiseMode;
};

typedef void (*Vp6InverseTransform)(short*,short*,short*);
struct PB_INSTANCE
{
    MACROBLOCK_INFO mbi;
    FRAME_CONTEXT fc;
    QUANTIZER* quantizer;
    int CodedBlockIndex;
    unsigned char* DataOutputInPtr;
    FRAG_INFO *FragInfo,*FragInfoAlloc;
    BOOL_CODER br,br2;
    BITREADER br3;
    unsigned char Vp3VersionNo,VpProfile;
    unsigned int PostProcessingLevel,ProcessorFrequency,CPUFree;
    unsigned char FrameType;
    CONFIG_TYPE Configuration;
    unsigned int CurrentFrameSize,YPlaneSize,UVPlaneSize,VFragments,HFragments;
    unsigned int UnitFragments,YPlaneFragments,UVPlaneFragments,ReconYPlaneSize,ReconUVPlaneSize;
    unsigned int YDataOffset,UDataOffset,VDataOffset,ReconYDataOffset,ReconUDataOffset,ReconVDataOffset;
    unsigned int MacroBlocks,MBRows,MBCols,ScaleWidth,ScaleHeight,OutputWidth,OutputHeight;
    unsigned char *ThisFrameRecon,*ThisFrameReconAlloc,*GoldenFrame,*GoldenFrameAlloc;
    unsigned char *LastFrameRecon,*LastFrameReconAlloc,*PostProcessBuffer,*PostProcessBufferAlloc;
    unsigned char *ScaleBuffer,*ScaleBufferAlloc,*SpareFrame;
    short *quantized_list,*ReconDataBuffer,*ReconDataBufferAlloc;
    unsigned char FragCoefEOB;
    short *TmpReconBuffer,*TmpReconBufferAlloc,*TmpDataBuffer,*TmpDataBufferAlloc;
    unsigned char *LoopFilteredBlockAlloc,*LoopFilteredBlock;
    Vp6InverseTransform* idct;
    POSTPROC_INSTANCE* postproc;
    unsigned char LastToken[256];
    CODING_MODE LastMode;
    unsigned char DcProbs[22],AcProbs[396],DcNodeContexts[2][3][5],ZeroRunProbs[2][14];
    unsigned char MergedScanOrder[64],ModifiedScanOrder[64],EobOffsetTable[64],ScanBands[64];
    unsigned char MBModeProb[11],BModeProb[11],PredictionFilterMode,PredictionFilterMvSizeThresh;
    unsigned int PredictionFilterVarThresh;
    int RefreshGoldenFrame;
    unsigned char Inter00Prob;
    unsigned int AvgFrameQIndex;
    int testMode;
    unsigned int mvNearOffset[16];
    int probInterlaced;
    unsigned char *MBInterlaced,*predictionMode;
    MOTION_VECTOR* MBMotionVector;
    unsigned char *MBInterlacedAlloc,*predictionModeAlloc;
    MOTION_VECTOR* MBMotionVectorAlloc;
    unsigned char MvSignProbs[2],IsMvShortProb[2],MvShortProbs[2][7],MvQPelProbs[2],MvHalfPixelProbs[2];
    unsigned char MvLowBitProbs[2],MvSizeProbs[2][8];
    unsigned char probXmitted[4][2][10],probModeSame[4][10],probMode[4][10][9];
    unsigned int maxTimePerFrame,thisDecodeTime,avgDecodeTime,avgPPTime[10],avgBlitTime;
    int MultiStream;
    unsigned int DcHuffCode[2][12];
    unsigned char DcHuffLength[2][12];
    unsigned int DcHuffProbs[2][12];
    HUFF_NODE DcHuffTree[2][12];
    unsigned int AcHuffCode[3][2][6][12];
    unsigned char AcHuffLength[3][2][6][12];
    unsigned int AcHuffProbs[3][2][6][12];
    HUFF_NODE AcHuffTree[3][2][6][12];
    unsigned int ZeroHuffCode[2][14];
    unsigned char ZeroHuffLength[2][14];
    unsigned int ZeroHuffProbs[2][14];
    HUFF_NODE ZeroHuffTree[2][14];
    unsigned short DcHuffLUT[2][64],AcHuffLUT[3][2][6][64],ZeroHuffLUT[2][64];
    RAW_BUFFER HuffBuffer;
    FRAME_HEADER Header;
    unsigned int Buff2Offset;
    int UseHuffman,CurrentDcRunLen[2],CurrentAc1RunLen[2];
    unsigned char UseLoopFilter;
    unsigned int DrCutOff,DrThresh[256],BlackClamp,WhiteClamp,DeInterlaceMode,AddNoiseMode;
    unsigned char *ScratchpadStart,*ScratchpadEnd;
};

void VP6_StartDecode(BOOL_CODER* bc,unsigned char* buffer);
void InitHeaderBuffer(FRAME_HEADER* Header,unsigned char* Buffer);
int VP6_LoadFrame(PB_INSTANCE* pbi);
void VP6_UpdateQ(QUANTIZER* qi,unsigned int version);
int VP6_InitFrameDetails(PB_INSTANCE* pbi);
int VP6_DecodeBool(BOOL_CODER* br,int probability);
int VP6_DecodeBool128(BOOL_CODER* br);
int VP6_DecodeValue(BOOL_CODER* bc,int bits);
unsigned int VP6_bitread(BOOL_CODER* br,int bits);
unsigned int VP6_bitread1(BOOL_CODER* br);
void VP6_StopDecode(BOOL_CODER* bc);
unsigned int ReadHeaderBits(FRAME_HEADER* Header,unsigned int BitsRequired);
void VP6_SetFrameType(PB_INSTANCE* pbi,unsigned char FrType);
unsigned char VP6_GetFrameType(PB_INSTANCE* pbi);

namespace EA { namespace Allocator { class IAllocator; } }
namespace Vp6
{
    void SetAllocator(EA::Allocator::IAllocator* allocator);
    void* Alloc(int size);
    void Free(void* memory);
}

void VP6_InitQTables(QUANTIZER* qi,unsigned char Vp3VersionNo);
QUANTIZER* VP6_CreateQuantizer();
void VP6_DeleteQuantizer(QUANTIZER** qi);
void SetPPInterlacedMode(POSTPROC_INSTANCE* ppi,int mode);
void SetDeInterlaceMode(POSTPROC_INSTANCE* ppi,int mode);
void SetAddNoiseMode(POSTPROC_INSTANCE* ppi,int mode);
void VP6_DecodeFrameMbs(PB_INSTANCE* pbi);

enum PB_COMMAND_TYPE
{
    PBC_SET_POSTPROC,PBC_SET_CPUFREE,PBC_MAX_PARAM,PBC_SET_TESTMODE,PBC_SET_PBSTRUCT,
    PBC_SET_BLACKCLAMP,PBC_SET_WHITECLAMP,PBC_SET_REFERENCEFRAME,PBC_SET_DEINTERLACEMODE,PBC_SET_ADDNOISE
};

void VP6_VPInitLibrary();
void VP6_VPDeInitLibrary();
int VP6_StartDecoder(PB_INSTANCE** instance,unsigned int width,unsigned int height);
void VP6_SetPbParam(PB_INSTANCE* pbi,PB_COMMAND_TYPE command,unsigned int parameter);
void VP6_GetYUVConfig(PB_INSTANCE* pbi,YUV_BUFFER_CONFIG* yuv);
int VP6_DecodeFrameToYUV(PB_INSTANCE* pbi,unsigned char* buffer,unsigned int bytes,int ImageWidth,int ImageHeight);
int VP6_StopDecoder(PB_INSTANCE** instance);

extern Vp6InverseTransform VP6_idct[65];
extern const unsigned int dequant_index[64],transIndexMmx[64],transIndexSse2[64];
extern const short VP6_DcQuant[64];
void VP6_DMachineSpecificConfig();
void IDct1_C(short* InputData,short* QuantMatrix,short* OutputData);
void IDct10_C(short* InputData,short* QuantMatrix,short* OutputData);
void IDct64_C(short* InputData,short* QuantMatrix,short* OutputData);
void FilterBlock_C(unsigned char* first,unsigned char* second,short* dest,unsigned int stride,int x,int y,int bicubic);
void UnpackBlock_C(unsigned char* source,short* output,unsigned int stride);
unsigned int GetBlockVariance(unsigned char* source,int stride);
void GetLoopFilteredBlock(PB_INSTANCE* pbi,unsigned char* src,int x,int y);
bool HasSse2Transform();
void FilterBlockBil_8_C(unsigned char* first,unsigned char* second,unsigned char* dest,unsigned int stride,int x,int y);
void UpdateUMVBorder(POSTPROC_INSTANCE* ppi,unsigned char* dest);
void CopyFrame(POSTPROC_INSTANCE* ppi,const YUV_BUFFER_CONFIG* b,unsigned char* dest);
void VP6_GetPbParam(PB_INSTANCE* pbi,PB_COMMAND_TYPE command,unsigned int* parameter);

extern unsigned char LimitVal_VP31[768];
extern unsigned int *DCQuantScaleV2,*DCQuantScaleUV,*DCQuantScaleV1;
extern unsigned int DeringModifierV1[64];
extern const unsigned int *LoopFilterLimitValuesV2,*DeblockLimitValues;
void PostProcess(POSTPROC_INSTANCE* ppi,int Vp3VersionNo,int FrameType,int PostProcessingLevel,int FrameQIndex,unsigned char* LastFrameRecon,unsigned char* PostProcessBuffer,unsigned char* FragInfo,unsigned int FragInfoElementSize,unsigned int FragInfoCodedMask);
void IDct1_SSE2(short* InputData,short* QuantMatrix,short* OutputData);
void IDct10_SSE2(short* InputData,short* QuantMatrix,short* OutputData);
void IDct64_SSE2(short* InputData,short* QuantMatrix,short* OutputData);
void IDct10_MMX(short* InputData,short* QuantMatrix,short* OutputData);
void IDct64_MMX(short* InputData,short* QuantMatrix,short* OutputData);
void IDct1_MMX(short* InputData,short* QuantMatrix,short* OutputData);
