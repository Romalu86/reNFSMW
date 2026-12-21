#include "Vp6Decoder.hpp"

namespace {
const unsigned int C1S7 = 64277;
const unsigned int C2S6 = 60547;
const unsigned int C3S5 = 54491;
const unsigned int C4S4 = 46341;
const unsigned int C5S3 = 36410;
const unsigned int C6S2 = 25080;
const unsigned int C7S1 = 12785;

int FixedProduct(unsigned int scale,unsigned int value)
{
    return static_cast<int>(scale*value) >> 16;
}

template<int extent>
void InverseLine(const int* input,int stride,int* output)
{
    const int x0 = input[0];
    const int x1 = input[stride];
    const int x2 = input[2*stride];
    const int x3 = input[3*stride];
    const int x4 = extent == 8 ? input[4*stride] : 0;
    const int x5 = extent == 8 ? input[5*stride] : 0;
    const int x6 = extent == 8 ? input[6*stride] : 0;
    const int x7 = extent == 8 ? input[7*stride] : 0;

    const int a = FixedProduct(C1S7,x1) + FixedProduct(C7S1,x7);
    const int b = FixedProduct(C7S1,x1) - FixedProduct(C1S7,x7);
    const int c = FixedProduct(C3S5,x3) + FixedProduct(C5S3,x5);
    const int d = FixedProduct(C3S5,x5) - FixedProduct(C5S3,x3);
    const int e = FixedProduct(C4S4,static_cast<unsigned int>(x0)+x4);
    const int f = FixedProduct(C4S4,static_cast<unsigned int>(x0)-x4);
    const int g = FixedProduct(C2S6,x2) + FixedProduct(C6S2,x6);
    const int h = FixedProduct(C6S2,x2) - FixedProduct(C2S6,x6);

    const int ad = FixedProduct(C4S4,a-c);
    const int bd = FixedProduct(C4S4,b-d);
    const int cd = a+c;
    const int dd = b+d;

    output[0] = (e+g)+cd;
    output[7] = (e+g)-cd;
    output[1] = (f+ad)+(bd+h);
    output[2] = (f+ad)-(bd+h);
    output[3] = (e-g)+dd;
    output[4] = (e-g)-dd;
    output[5] = (f-ad)+(bd-h);
    output[6] = (f-ad)-(bd-h);
}

template<int extent>
void InverseTransform(int* coefficients,short* OutputData)
{
    int result[8];
    for (int row=0; row<extent; ++row)
    {
        int* line = coefficients + row*8;
        int nonzero = 0;
        for (int i=0; i<extent; ++i) nonzero |= line[i];
        if (!nonzero) continue;
        InverseLine<extent>(line,1,result);
        for (int i=0; i<8; ++i) line[i] = static_cast<short>(result[i]);
    }
    for (int col=0; col<8; ++col)
    {
        const int* line = coefficients+col;
        int nonzero = 0;
        for (int i=0; i<extent; ++i) nonzero |= line[i*8];
        if (nonzero)
        {
            InverseLine<extent>(line,8,result);
            for (int i=0; i<8; ++i)
                OutputData[col+i*8] = static_cast<short>((result[i]+8) >> 4);
        }
        else
        {
            for (int i=0; i<8; ++i) OutputData[col+i*8] = 0;
        }
    }
}
}

void IDct64_C(short* InputData,short* QuantMatrix,short* OutputData)
{
    int coefficients[64];
    for (int i=0; i<64; ++i)
        coefficients[dequant_index[i]] = InputData[i]*QuantMatrix[i];
    InverseTransform<8>(coefficients,OutputData);
}

void IDct10_C(short* InputData,short* QuantMatrix,short* OutputData)
{
    int coefficients[64];
    for (int i=0; i<32; ++i) coefficients[i] = 0;
    for (int i=0; i<11; ++i)
        coefficients[dequant_index[i]] = InputData[i]*QuantMatrix[i];
    InverseTransform<4>(coefficients,OutputData);
}

void IDct1_C(short* InputData,short* QuantMatrix,short* OutputData)
{
    short value = static_cast<short>((InputData[0]*QuantMatrix[0]+15) >> 5);
    for (int i=0; i<64; ++i) OutputData[i] = value;
}

namespace {
int SaturateWord(int value)
{
    if (value > 32767) return 32767;
    if (value < -32768) return -32768;
    return value;
}

struct Butterfly
{
    int difference;
    int sum;

    Butterfly(int a,int b,int bias=0)
    {
        difference = SaturateWord(SaturateWord(a-b)+bias);
        sum = SaturateWord(SaturateWord(b+b)+difference);
    }
};

void PackedInverseLine(const int* input,int* output,int bias)
{
    const int a = SaturateWord(FixedProduct(C1S7,input[1]) + FixedProduct(C7S1,input[7]));
    const int b = SaturateWord(FixedProduct(C7S1,input[1]) - FixedProduct(C1S7,input[7]));
    const int c = SaturateWord(FixedProduct(C3S5,input[3]) + FixedProduct(C5S3,input[5]));
    const int d = SaturateWord(FixedProduct(C3S5,input[5]) - FixedProduct(C5S3,input[3]));
    const int g = SaturateWord(FixedProduct(C2S6,input[2]) + FixedProduct(C6S2,input[6]));
    const int h = SaturateWord(FixedProduct(C6S2,input[2]) - FixedProduct(C2S6,input[6]));

    const Butterfly ac(a,c);
    const Butterfly bd(b,d);
    const Butterfly even(input[0],input[4]);
    const Butterfly outer(FixedProduct(C4S4,even.sum),g);
    const Butterfly inner(FixedProduct(C4S4,even.difference),FixedProduct(C4S4,ac.difference));
    const Butterfly odd(FixedProduct(C4S4,bd.difference),h);

    const Butterfly first(outer.sum,ac.sum,bias);
    const Butterfly second(inner.sum,odd.sum,bias);
    const Butterfly third(outer.difference,bd.sum,bias);
    const Butterfly fourth(inner.difference,odd.difference,bias);
    output[0] = first.sum;
    output[7] = first.difference;
    output[1] = second.sum;
    output[2] = second.difference;
    output[3] = third.sum;
    output[4] = third.difference;
    output[5] = fourth.sum;
    output[6] = fourth.difference;
}

template<int lanes,int extent>
void PackedInverseTransform(const short* InputData,const short* QuantMatrix,short* OutputData)
{
    int rows[extent][8];
    int input[8] = {};
    int output[8];
    for (int y=0; y<extent; ++y)
    {
        for (int x=0; x<extent; ++x)
        {
            const int index = (y/lanes)*8*lanes + (x%lanes)*8 + (x/lanes)*lanes + y%lanes;
            input[x] = static_cast<short>(InputData[index]*QuantMatrix[index]);
        }
        PackedInverseLine(input,rows[y],0);
    }
    for (int x=0; x<8; ++x)
    {
        for (int y=0; y<extent; ++y) input[y] = rows[y][x];
        PackedInverseLine(input,output,8);
        for (int y=0; y<8; ++y) OutputData[y*8+x] = static_cast<short>(output[y] >> 4);
    }
}
}

void IDct64_SSE2(short* InputData,short* QuantMatrix,short* OutputData)
{
    PackedInverseTransform<8,8>(InputData,QuantMatrix,OutputData);
}

void IDct10_SSE2(short* InputData,short* QuantMatrix,short* OutputData)
{
    PackedInverseTransform<8,4>(InputData,QuantMatrix,OutputData);
}

void IDct1_SSE2(short* InputData,short* QuantMatrix,short* OutputData)
{
    short value = static_cast<short>(InputData[0]*QuantMatrix[0]+15) >> 5;
    for (int i=0; i<64; ++i) OutputData[i] = value;
}

void IDct64_MMX(short* InputData,short* QuantMatrix,short* OutputData)
{
    PackedInverseTransform<4,8>(InputData,QuantMatrix,OutputData);
}

void IDct10_MMX(short* InputData,short* QuantMatrix,short* OutputData)
{
    PackedInverseTransform<4,4>(InputData,QuantMatrix,OutputData);
}

void IDct1_MMX(short* InputData,short* QuantMatrix,short* OutputData)
{
    if (!InputData[0])
    {
        for (int i=0; i<64; ++i) OutputData[i] = 0;
        return;
    }
    short value = static_cast<short>((InputData[0]*QuantMatrix[0]+15) >> 5);
    for (int row=0; row<8; ++row)
        for (int col=0; col<8; ++col) OutputData[row*8+col] = value;
}
