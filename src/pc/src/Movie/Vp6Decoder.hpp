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

static_assert(sizeof(BOOL_CODER)==32 && sizeof(FRAME_HEADER)==16 && sizeof(CONFIG_TYPE)==56, "VP6 Win32 layout");
static_assert(sizeof(QUANTIZER)==2448 && sizeof(FRAG_INFO)==4 && sizeof(YUV_BUFFER_CONFIG)==40, "VP6 Win32 layout");
static_assert(sizeof(MACROBLOCK_INFO)==204 && sizeof(FRAME_CONTEXT)==112 && sizeof(POSTPROC_INSTANCE)==200, "VP6 Win32 layout");
static_assert(offsetof(PB_INSTANCE,br)==336 && offsetof(PB_INSTANCE,Configuration)==432, "VP6 Win32 layout");
static_assert(offsetof(PB_INSTANCE,ThisFrameRecon)==580 && offsetof(PB_INSTANCE,SpareFrame)==620, "VP6 Win32 layout");
static_assert(offsetof(PB_INSTANCE,postproc)==668 && offsetof(PB_INSTANCE,RefreshGoldenFrame)==1692, "VP6 Win32 layout");
static_assert(offsetof(PB_INSTANCE,Header)==17680 && sizeof(PB_INSTANCE)==18776, "VP6 Win32 layout");

void VP6_StartDecode(BOOL_CODER*,unsigned char*);
void InitHeaderBuffer(FRAME_HEADER*,unsigned char*);
int VP6_LoadFrame(PB_INSTANCE*);
void VP6_UpdateQ(QUANTIZER*,unsigned int);
int VP6_InitFrameDetails(PB_INSTANCE*);
int VP6_DecodeBool(BOOL_CODER*,int);
int VP6_DecodeBool128(BOOL_CODER*);
int VP6_DecodeValue(BOOL_CODER*,int);
unsigned int VP6_bitread(BOOL_CODER*,int);
unsigned int VP6_bitread1(BOOL_CODER*);
void VP6_StopDecode(BOOL_CODER*);
unsigned int ReadHeaderBits(FRAME_HEADER*,unsigned int);
void VP6_SetFrameType(PB_INSTANCE*,unsigned char);
unsigned char VP6_GetFrameType(PB_INSTANCE*);

namespace EA { namespace Allocator { class IAllocator; } }
namespace Vp6
{
    void SetAllocator(EA::Allocator::IAllocator*);
    void* Alloc(int);
    void Free(void*);
}

void VP6_InitQTables(QUANTIZER*,unsigned char);
QUANTIZER* VP6_CreateQuantizer();
void VP6_DeleteQuantizer(QUANTIZER**);
void SetPPInterlacedMode(POSTPROC_INSTANCE*,int);
void SetDeInterlaceMode(POSTPROC_INSTANCE*,int);
void SetAddNoiseMode(POSTPROC_INSTANCE*,int);
void VP6_DecodeFrameMbs(PB_INSTANCE*);

enum PB_COMMAND_TYPE
{
    PBC_SET_POSTPROC,PBC_SET_CPUFREE,PBC_MAX_PARAM,PBC_SET_TESTMODE,PBC_SET_PBSTRUCT,
    PBC_SET_BLACKCLAMP,PBC_SET_WHITECLAMP,PBC_SET_REFERENCEFRAME,PBC_SET_DEINTERLACEMODE,PBC_SET_ADDNOISE
};

void VP6_VPInitLibrary();
void VP6_VPDeInitLibrary();
int VP6_StartDecoder(PB_INSTANCE**,unsigned int,unsigned int);
void VP6_SetPbParam(PB_INSTANCE*,PB_COMMAND_TYPE,unsigned int);
void VP6_GetYUVConfig(PB_INSTANCE*,YUV_BUFFER_CONFIG*);
int VP6_DecodeFrameToYUV(PB_INSTANCE*,unsigned char*,unsigned int,int,int);
int VP6_StopDecoder(PB_INSTANCE**);

extern Vp6InverseTransform VP6_idct[65];
extern const unsigned int dequant_index[64],transIndexMmx[64],transIndexSse2[64];
extern const short VP6_DcQuant[64];
void VP6_DMachineSpecificConfig();
void IDct1_C(short*,short*,short*);
void IDct10_C(short*,short*,short*);
void IDct64_C(short*,short*,short*);
void FilterBlock_C(unsigned char*,unsigned char*,short*,unsigned int,int,int,int);
void UnpackBlock_C(unsigned char*,short*,unsigned int);
unsigned int GetBlockVariance(unsigned char*,int);
void GetLoopFilteredBlock(PB_INSTANCE*,unsigned char*,int,int);
bool HasSse2Transform();
void FilterBlockBil_8_C(unsigned char*,unsigned char*,unsigned char*,unsigned int,int,int);
void UpdateUMVBorder(POSTPROC_INSTANCE*,unsigned char*);
void CopyFrame(POSTPROC_INSTANCE*,const YUV_BUFFER_CONFIG*,unsigned char*);
void VP6_GetPbParam(PB_INSTANCE*,PB_COMMAND_TYPE,unsigned int*);

extern unsigned char LimitVal_VP31[768];
extern unsigned int *DCQuantScaleV2,*DCQuantScaleUV,*DCQuantScaleV1;
extern unsigned int DeringModifierV1[64];
extern const unsigned int *LoopFilterLimitValuesV2,*DeblockLimitValues;
void PostProcess(POSTPROC_INSTANCE*,int,int,int,int,unsigned char*,unsigned char*,unsigned char*,unsigned int,unsigned int);
void IDct1_SSE2(short*,short*,short*);
void IDct10_SSE2(short*,short*,short*);
void IDct64_SSE2(short*,short*,short*);
void IDct10_MMX(short*,short*,short*);
void IDct64_MMX(short*,short*,short*);
void IDct1_MMX(short*,short*,short*);
