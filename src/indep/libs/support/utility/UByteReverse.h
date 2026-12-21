#pragma once

// Original APIs: FDR15 procedure records 010624DC / 01062860.
void PrepareBitField(void* data, int count, ...);
void UnprepareBitField(void* data, int count, ...);

// Reconstructed PC operations; original spellings are not established.
template<class T>
T ReverseLowBits(T value, int count)
{
    T result = 0;
    for (int bit = 0; bit < count; ++bit)
        result = static_cast<T>((static_cast<unsigned int>(result) << 1) |
                                ((static_cast<unsigned int>(value) >>
                                  (static_cast<unsigned int>(bit) & 31u)) & 1u));
    return result;
}

void ReverseFourBytes(void* value);
