#include "Vp6Decoder.hpp"
#include <cstring>

void VP6_ReconstructBlock(PB_INSTANCE* pbi,int block);
extern const int VP6_Mode2Frame[16];

namespace {
struct sortnode
{
    int next;
    int freq;
    tokenorptr value;
};

void InsertSorted(sortnode* sn,int node,int* startnode)
{
    while (*startnode != -1 && sn[node].freq > sn[*startnode].freq)
        startnode = &sn[*startnode].next;
    sn[node].next = *startnode;
    *startnode = node;
}

void VP6_BuildHuffTree(HUFF_NODE* hn,unsigned int* counts,int values)
{
    sortnode sn[64];
    int startnode = 0;
    for (int i=0; i<values; ++i)
    {
        if (!counts[i]) counts[i] = 1;
        sn[i].value.selector = 1;
        sn[i].value.value = i;
        sn[i].freq = counts[i];
        sn[i].next = -1;
    }
    for (int i=1; i<values; ++i) InsertSorted(sn,i,&startnode);

    int sncount = values;
    int huffptr = values-1;
    while (sn[startnode].next != -1)
    {
        const sortnode& first = sn[startnode];
        const sortnode& second = sn[first.next];
        int sumfreq = first.freq + second.freq;
        HUFF_NODE& parent = hn[--huffptr];
        parent.leftunion.left = first.value;
        parent.rightunion.right = second.value;
        parent.freq = static_cast<unsigned char>((first.freq << 8)/sumfreq);
        sn[sncount].value.selector = 0;
        sn[sncount].value.value = huffptr;
        sn[sncount].freq = sumfreq;
        startnode = second.next;
        InsertSorted(sn,sncount++,&startnode);
    }
}

void VP6_BuildHuffLookupTable(const HUFF_NODE* HuffTreeRoot,unsigned short* HuffTable)
{
    for (unsigned int prefix=0; prefix<64; ++prefix)
    {
        tokenorptr branch = {};
        unsigned int length = 0;
        do
        {
            const HUFF_NODE& node = HuffTreeRoot[branch.value];
            ++length;
            branch = ((prefix >> (6-length)) & 1) ? node.rightunion.right : node.leftunion.left;
        }
        while (!branch.selector && length < 6);
        HuffTable[prefix] = static_cast<unsigned short>((length << 12) | (branch.value << 1) | branch.selector);
    }
}

void VP6_CreateCodeArray(const HUFF_NODE* hn,int node,unsigned int* codearray,
                         unsigned char* lengtharray,unsigned int codevalue,int codelength)
{
    for (unsigned int bit=0; bit<2; ++bit)
    {
        const tokenorptr branch = bit ? hn[node].rightunion.right : hn[node].leftunion.left;
        const unsigned int code = (codevalue << 1) | bit;
        if (branch.selector)
        {
            codearray[branch.value] = code;
            lengtharray[branch.value] = static_cast<unsigned char>(codelength+1);
        }
        else
        {
            VP6_CreateCodeArray(hn,branch.value,codearray,lengtharray,code,codelength+1);
        }
    }
}

void BoolTreeToHuffCodes(const unsigned char* p,unsigned int* f)
{
    f[11] = (p[0]*p[1]) >> 8;
    f[0] = (p[0]*(255-p[1])) >> 8;
    f[1] = ((255-p[0])*p[2]) >> 8;
    unsigned int prob = ((255-p[0])*(255-p[2])) >> 8;
    unsigned int small = (prob*p[3]) >> 8;
    f[2] = (small*p[4]) >> 8;
    small = (small*(255-p[4])) >> 8;
    f[3] = (small*p[5]) >> 8;
    f[4] = (small*(255-p[5])) >> 8;

    prob = (prob*(255-p[3])) >> 8;
    unsigned int pair = (prob*p[6]) >> 8;
    f[5] = (pair*p[7]) >> 8;
    f[6] = (pair*(255-p[7])) >> 8;
    prob = (prob*(255-p[6])) >> 8;
    pair = (prob*p[8]) >> 8;
    f[7] = (pair*p[9]) >> 8;
    f[8] = (pair*(255-p[9])) >> 8;
    pair = (prob*(255-p[8])) >> 8;
    f[9] = (pair*p[10]) >> 8;
    f[10] = (pair*(255-p[10])) >> 8;
}

void ZerosBoolTreeToHuffCodes(const unsigned char* p,unsigned int* f)
{
    unsigned int pair = (p[0]*p[1]) >> 8;
    f[0] = (pair*p[2]) >> 8;
    f[1] = (pair*(255-p[2])) >> 8;
    pair = (p[0]*(255-p[1])) >> 8;
    f[2] = (pair*p[3]) >> 8;
    f[3] = (pair*(255-p[3])) >> 8;
    unsigned int prob = ((255-p[0])*p[4]) >> 8;
    pair = (prob*p[5]) >> 8;
    f[4] = (pair*p[6]) >> 8;
    f[5] = (pair*(255-p[6])) >> 8;
    pair = (prob*(255-p[5])) >> 8;
    f[6] = (pair*p[7]) >> 8;
    f[7] = (pair*(255-p[7])) >> 8;
    f[8] = ((255-p[0])*(255-p[4])) >> 8;
}
}

void ConvertBoolTrees(PB_INSTANCE* pbi)
{
    for (int plane=0; plane<2; ++plane)
    {
        HUFF_NODE* tree = pbi->DcHuffTree[plane];
        unsigned int* counts = pbi->DcHuffProbs[plane];
        BoolTreeToHuffCodes(pbi->DcProbs + plane*11,counts);
        VP6_BuildHuffTree(tree,counts,12);
        VP6_BuildHuffLookupTable(tree,pbi->DcHuffLUT[plane]);
        VP6_CreateCodeArray(tree,0,pbi->DcHuffCode[plane],pbi->DcHuffLength[plane],0,0);
    }
    for (int band=0; band<2; ++band)
    {
        HUFF_NODE* tree = pbi->ZeroHuffTree[band];
        unsigned int* counts = pbi->ZeroHuffProbs[band];
        ZerosBoolTreeToHuffCodes(pbi->ZeroRunProbs[band],counts);
        VP6_BuildHuffTree(tree,counts,9);
        VP6_BuildHuffLookupTable(tree,pbi->ZeroHuffLUT[band]);
        VP6_CreateCodeArray(tree,0,pbi->ZeroHuffCode[band],pbi->ZeroHuffLength[band],0,0);
    }
    for (int prec=0; prec<3; ++prec)
    {
        for (int plane=0; plane<2; ++plane)
        {
            for (int band=0; band<6; ++band)
            {
                HUFF_NODE* tree = pbi->AcHuffTree[prec][plane][band];
                unsigned int* counts = pbi->AcHuffProbs[prec][plane][band];
                BoolTreeToHuffCodes(pbi->AcProbs + ((plane*3+prec)*6+band)*11,counts);
                VP6_BuildHuffTree(tree,counts,12);
                VP6_BuildHuffLookupTable(tree,pbi->AcHuffLUT[prec][plane][band]);
                VP6_CreateCodeArray(tree,0,pbi->AcHuffCode[prec][plane][band],
                                    pbi->AcHuffLength[prec][plane][band],0,0);
            }
        }
    }
}

namespace {
struct TOKENEXTRABITS
{
    unsigned short MinVal;
    short Length;
    unsigned char Probs[11];
};

const TOKENEXTRABITS VP6_TokenExtraBits2[12] = {
    {0,-1,{}},{1,0,{}},{2,0,{}},{3,0,{}},{4,0,{}},
    {5,0,{159}},
    {7,1,{145,165}},
    {11,2,{140,148,173}},
    {19,3,{135,140,155,176}},
    {35,4,{130,134,141,157,180}},
    {67,10,{129,130,133,140,153,177,196,230,243,254,254}},
    {0,-1,{}}
};
const int VP6_CoeffToBand[65] = {
    -1,0,1,1,1,2,2,2,2,2,2,3,3,3,3,3,
     3,3,3,3,3,3,4,4,4,4,4,4,4,4,4,4,
     4,4,4,4,4,5,5,5,5,5,5,5,5,5,5,5,
     5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
     7
};
const int VP6_CoeffToHuffBand[65] = {
    -1,0,1,1,1,2,2,2,2,2,2,3,3,3,3,3,
     3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
     3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
     3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
     3
};
const unsigned int VP6_HuffTokenMinVal[12] = {0,1,2,3,4,5,7,11,19,35,67,0};
const unsigned char blockPlane[6] = {0,0,0,0,1,1};

void RefillBits(BITREADER* br)
{
    const unsigned char* data = br->position;
    br->remainder = (static_cast<unsigned int>(data[0]) << 24) | (data[1] << 16) |
                    (data[2] << 8) | data[3];
    br->position += 4;
    br->bitsinremainder += 32;
}

unsigned int bitread(BITREADER* br,int bits)
{
    if (br->bitsinremainder != 32)
        br->remainder &= (1u << br->bitsinremainder)-1;
    unsigned int high = 0;
    br->bitsinremainder -= bits;
    if (br->bitsinremainder < 0)
    {
        high = br->remainder << -br->bitsinremainder;
        RefillBits(br);
    }
    return high | (br->remainder >> br->bitsinremainder);
}

unsigned int bitread1(BITREADER* br)
{
    if (!br->bitsinremainder) RefillBits(br);
    return (br->remainder >> --br->bitsinremainder) & 1;
}

unsigned int ReadHuffToken(BITREADER* br,const HUFF_NODE* tree,const unsigned short* lut)
{
    int bits = br->bitsinremainder;
    unsigned int prefix = br->remainder & ((1u << (bits & 31))-1);
    if (bits < 6)
    {
        prefix = (prefix << 8) | *br->position;
        bits += 8;
    }
    const unsigned short entry = lut[prefix >> (bits-6)];
    br->bitsinremainder -= entry >> 12;
    if (br->bitsinremainder < 0) RefillBits(br);
    unsigned int value = (entry >> 1) & 31;
    if (entry & 1) return value;

    tokenorptr branch;
    do
    {
        const HUFF_NODE& node = tree[value];
        branch = bitread1(br) ? node.rightunion.right : node.leftunion.left;
        value = branch.value;
    }
    while (!branch.selector);
    return value;
}

int ReadHuffRun(BITREADER* br)
{
    const int run = 1+bitread(br,2);
    if (run == 3) return 3+bitread(br,2);
    if (run == 4) return bitread1(br) ? 11+bitread(br,6) : 7+bitread(br,2);
    return run;
}

int ReadHuffCoefficient(BITREADER* br,unsigned int token,short& coefficient)
{
    unsigned int value = VP6_HuffTokenMinVal[token];
    if (token > 4) value += bitread(br,token > 9 ? 11 : token-4);
    coefficient = static_cast<short>(bitread1(br) ? -static_cast<int>(value) : static_cast<int>(value));
    return value > 1 ? 2 : 1;
}

unsigned char ReadHuffTokensPredictA(PB_INSTANCE* pbi,short* CoeffData,int plane)
{
    BITREADER* br = &pbi->br3;
    int encoded = 1;
    int prec = 0;
    int& dcRun = pbi->CurrentDcRunLen[plane];
    if (dcRun > 0)
    {
        --dcRun;
    }
    else
    {
        const unsigned int token = ReadHuffToken(br,pbi->DcHuffTree[plane],pbi->DcHuffLUT[plane]);
        if (token == 11) return pbi->EobOffsetTable[0];
        if (token == 0)
            dcRun = ReadHuffRun(br)-1;
        else
            prec = ReadHuffCoefficient(br,token,CoeffData[0]);
    }

    int& acRun = pbi->CurrentAc1RunLen[plane];
    if (acRun > 0)
    {
        --acRun;
        return pbi->EobOffsetTable[0];
    }
    while (encoded < 64)
    {
        const int band = VP6_CoeffToHuffBand[encoded];
        const unsigned int token = ReadHuffToken(br,pbi->AcHuffTree[prec][plane][band],
                                               pbi->AcHuffLUT[prec][plane][band]);
        if (!token)
        {
            const int zeroBand = encoded >= 6;
            const unsigned int run = ReadHuffToken(br,pbi->ZeroHuffTree[zeroBand],pbi->ZeroHuffLUT[zeroBand]);
            encoded += run < 8 ? run : 8 + bitread(br,6);
            prec = 0;
        }
        else if (token == 11)
        {
            if (encoded == 1) acRun = ReadHuffRun(br)-1;
            break;
        }
        else
        {
            prec = ReadHuffCoefficient(br,token,CoeffData[pbi->MergedScanOrder[encoded]]);
        }
        ++encoded;
    }
    return pbi->EobOffsetTable[encoded-1];
}

int ReadBoolCoefficient(BOOL_CODER* br,const unsigned char* context,
                        const unsigned char* baseline,short& coefficient)
{
    int value;
    if (!VP6_DecodeBool(br,context[2]))
    {
        value = 1;
    }
    else if (!VP6_DecodeBool(br,context[3]))
    {
        value = VP6_DecodeBool(br,context[4]) ? 3+VP6_DecodeBool(br,baseline[5]) : 2;
    }
    else
    {
        int token;
        if (!VP6_DecodeBool(br,baseline[6]))
            token = 5+VP6_DecodeBool(br,baseline[7]);
        else if (!VP6_DecodeBool(br,baseline[8]))
            token = 7+VP6_DecodeBool(br,baseline[9]);
        else
            token = 9+VP6_DecodeBool(br,baseline[10]);
        const TOKENEXTRABITS& extra = VP6_TokenExtraBits2[token];
        value = extra.MinVal;
        for (int i=extra.Length; i>=0; --i)
            value += VP6_DecodeBool(br,extra.Probs[i]) << i;
    }
    coefficient = static_cast<short>(VP6_DecodeBool128(br) ? -value : value);
    return value > 1 ? 2 : 1;
}

int ReadZeroRun(BOOL_CODER* br,const unsigned char* p)
{
    if (!VP6_DecodeBool(br,p[0]))
    {
        if (!VP6_DecodeBool(br,p[1])) return 1+VP6_DecodeBool(br,p[2]);
        return 3+VP6_DecodeBool(br,p[3]);
    }
    if (!VP6_DecodeBool(br,p[4]))
    {
        if (!VP6_DecodeBool(br,p[5])) return 5+VP6_DecodeBool(br,p[6]);
        return 7+VP6_DecodeBool(br,p[7]);
    }
    int count = 9;
    for (int bit=0; bit<6; ++bit)
        count += VP6_DecodeBool(br,p[8+bit]) << bit;
    return count;
}

unsigned char VP6_ReadTokensPredictA(PB_INSTANCE* pbi,short* CoeffData,int plane,
                                     BLOCK_CONTEXT* Above,BLOCK_CONTEXT* Left)
{
    const unsigned char* ac = pbi->AcProbs+plane*3*6*11;
    const unsigned int* transIndex = pbi->quantizer->transIndex;
    BOOL_CODER* br = pbi->MultiStream || !pbi->VpProfile ? &pbi->br2 : &pbi->br;
    const unsigned char* baseline = pbi->DcProbs+plane*11;
    const unsigned char* context = pbi->DcNodeContexts[plane][Above->Token+Left->Token];
    int prec = 0;
    if (!VP6_DecodeBool(br,context[0]))
    {
        Left->Token = Above->Token = 0;
    }
    else
    {
        Left->Token = Above->Token = 1;
        prec = ReadBoolCoefficient(br,context,baseline,CoeffData[0]);
    }

    int encoded = 1;
    while (encoded < 64)
    {
        const unsigned char* p = ac+(prec*6+VP6_CoeffToBand[encoded])*11;
        if ((encoded == 1 || prec != 0) && !VP6_DecodeBool(br,p[0]))
        {
            if (!VP6_DecodeBool(br,p[1])) return pbi->EobOffsetTable[encoded];
            prec = 0;
            encoded += ReadZeroRun(br,pbi->ZeroRunProbs[encoded >= 6]);
        }
        else
        {
            const unsigned int index = transIndex[pbi->ModifiedScanOrder[encoded]];
            prec = ReadBoolCoefficient(br,p,p,CoeffData[index]);
            ++encoded;
        }
    }
    return pbi->EobOffsetTable[encoded-1];
}

void VP6_PredictDC(PB_INSTANCE* pbi,int block,short* LastDC,
                   const BLOCK_CONTEXT* Above,const BLOCK_CONTEXT* Left)
{
    int frame = VP6_Mode2Frame[pbi->mbi.Mode];
    int count = 0;
    int avg = 0;
    if (Left->Frame == frame)
    {
        avg = Left->Dc;
        ++count;
    }
    if (Above->Frame == frame)
    {
        avg += Above->Dc;
        ++count;
    }
    if (!count) avg = LastDC[frame];
    if (count == 2) avg = (avg+(static_cast<unsigned short>(avg)>>15)) >> 1;
    short& dc = pbi->mbi.Coeffs[block][0];
    dc = static_cast<short>(dc+avg);
    LastDC[frame] = dc;
}
}

void VP6_DecodeBlock(PB_INSTANCE* pbi,int block)
{
    MACROBLOCK_INFO& mbi = pbi->mbi;
    short* coeffs = mbi.Coeffs[block];
    const int plane = mbi.Plane != 0;
    int eob;
    if (pbi->UseHuffman)
        eob = ReadHuffTokensPredictA(pbi,coeffs,plane);
    else
        eob = VP6_ReadTokensPredictA(pbi,coeffs,plane,mbi.Above,mbi.Left);
    VP6_PredictDC(pbi,block,mbi.LastDc,mbi.Above,mbi.Left);
    mbi.Above->Mode = mbi.Left->Mode = mbi.BlockMode[block];
    mbi.Above->Dc = mbi.Left->Dc = coeffs[0];
    mbi.Above->Frame = mbi.Left->Frame = static_cast<unsigned short>(VP6_Mode2Frame[mbi.Mode]);

    short* dequant = pbi->quantizer->dequant_coeffs[blockPlane[block]];
    if (eob <= 1)
    {
        VP6_idct[1](coeffs,dequant,pbi->ReconDataBuffer);
        coeffs[0] = 0;
    }
    else if (eob <= 10)
    {
        VP6_idct[9](coeffs,dequant,pbi->ReconDataBuffer);
        std::memset(coeffs,0,8*sizeof(short));
        for (int row=1; row<4; ++row)
            std::memset(coeffs+row*8,0,4*sizeof(short));
        coeffs[32] = 0;
    }
    else
    {
        VP6_idct[63](coeffs,dequant,pbi->ReconDataBuffer);
        std::memset(coeffs,0,64*sizeof(short));
    }
    VP6_ReconstructBlock(pbi,block);
}
