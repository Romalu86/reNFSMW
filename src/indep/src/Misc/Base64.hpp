#pragma once

class Base64
{
    static const char encode_table[64];
    static const unsigned long decode_table[128];
public:
    static unsigned long Encode(const void* input,unsigned long inputLength,
                                void* output,unsigned long outputLength,
                                bool terminate);
    static unsigned long Decode(const void* input,unsigned long inputLength,
                                void* output,unsigned long outputLength);
};
