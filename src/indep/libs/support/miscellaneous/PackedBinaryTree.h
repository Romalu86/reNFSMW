#pragma once

inline unsigned int LowBitMask(unsigned int bitCount)
{
    return (1u << bitCount) - 1u;
}

void PcGeneratePackedBinaryTreeOrdering(unsigned int* ordering, unsigned int count);

template<class T, class KEY>
unsigned int SearchPackedBinaryTree(unsigned int count, T* data, KEY key)
{
    unsigned int index = 0;
    while (index < count && !(data[index] == key))
        index = index * 2 + (data[index] < key ? 2 : 1);
    return index;
}
