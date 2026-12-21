#pragma once

// Original inline owner: PackedBinaryTree.h. Function spelling is unconfirmed.
inline unsigned int LowBitMask(unsigned int bitCount)
{
    return (1u << bitCount) - 1u;
}

// R26 provisional native entry; original name binding remains unconfirmed.
void PcGeneratePackedBinaryTreeOrdering(unsigned int* ordering, unsigned int count);

// Original template: PS2 FDR19 procedure0x0127E17C, PackedBinaryTree.h.
// PC inline instance634039..63405C in StimulusFilterLookup.
template<class T, class KEY>
unsigned int SearchPackedBinaryTree(unsigned int count, T* data, KEY key)
{
    unsigned int index = 0;
    while (index < count && !(data[index] == key))
        index = index * 2 + (data[index] < key ? 2 : 1);
    return index;
}
