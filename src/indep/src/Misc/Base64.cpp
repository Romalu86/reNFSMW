#include "Base64.hpp"

const char Base64::encode_table[64]={
    'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
    'Q','R','S','T','U','V','W','X','Y','Z','a','b','c','d','e','f',
    'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v',
    'w','x','y','z','0','1','2','3','4','5','6','7','8','9','+','/'
};
const unsigned long Base64::decode_table[128]={
    255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,255,255,255,255,255,62,255,255,255,63,
    52,53,54,55,56,57,58,59,60,61,255,255,255,255,255,255,
    255,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,
    15,16,17,18,19,20,21,22,23,24,25,255,255,255,255,255,
    255,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
    41,42,43,44,45,46,47,48,49,50,51,255,255,255,255,255
};

// Complete PC00653100..00653230. Preserve the native capacity comparison
// (written+3 although a complete group writes four bytes), and count all
// groups even if no destination or insufficient destination space is supplied.
unsigned long Base64::Encode(const void* input,unsigned long inputLength,
                            void* output,unsigned long outputLength,bool terminate)
{
    if (!input)
        return 0;
    const unsigned char* source=static_cast<const unsigned char*>(input);
    unsigned char* destination=static_cast<unsigned char*>(output);
    unsigned long consumed=0,written=0;
    while (consumed<inputLength)
    {
        const unsigned char first=consumed<inputLength?source[consumed]:0;
        const unsigned char second=consumed+1<inputLength?source[consumed+1]:0;
        const unsigned char third=consumed+2<inputLength?source[consumed+2]:0;
        consumed+=3;
        if (destination && outputLength>=written+3)
        {
            destination[written]=encode_table[first>>2];
            destination[written+1]=encode_table[((first&3)<<4)|(second>>4)];
            destination[written+2]=consumed==inputLength+2?'=':
                encode_table[((second&15)<<2)|(third>>6)];
            destination[written+3]=consumed>=inputLength+1?'=':
                encode_table[third&63];
        }
        written+=4;
    }
    if (terminate)
    {
        if (destination && outputLength>written)
            destination[written]=0;
        ++written;
    }
    return written;
}

// Complete PC00653230..006533A2. Signed character table indexing and the
// permissive placement of '=' are retained; this does not add a text validator.
unsigned long Base64::Decode(const void* input,unsigned long inputLength,
                            void* output,unsigned long outputLength)
{
    if (!input || (inputLength&3))
        return 0;
    const signed char* source=static_cast<const signed char*>(input);
    unsigned char* destination=static_cast<unsigned char*>(output);
    unsigned long consumed=0,written=0;
    while (consumed<inputLength)
    {
        const int first=source[consumed],second=source[consumed+1],
                  third=source[consumed+2],fourth=source[consumed+3];
        consumed+=4;
        if ((decode_table[first]==255 && first!='=') ||
            (decode_table[second]==255 && second!='=') ||
            (decode_table[third]==255 && third!='=') ||
            (decode_table[fourth]==255 && fourth!='='))
            return 0;
        const unsigned long count=third=='='?1:fourth=='='?2:3;
        if (destination && outputLength>=written+2)
        {
            destination[written]=static_cast<unsigned char>(
                (decode_table[first]<<2)|(decode_table[second]>>4));
            if (count>=2)
                destination[written+1]=static_cast<unsigned char>(
                    (decode_table[second]<<4)|(decode_table[third]>>2));
            if (count>=3)
                destination[written+2]=static_cast<unsigned char>(
                    (decode_table[third]<<6)|decode_table[fourth]);
        }
        written+=count;
    }
    return written;
}
