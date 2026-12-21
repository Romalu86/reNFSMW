#pragma once

// Original class and static APIs: raw PS2 type0132FDF4. The header's original
// path is not available; this descriptive declaration file is provisional.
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
