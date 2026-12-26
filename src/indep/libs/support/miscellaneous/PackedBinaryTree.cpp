#include "PackedBinaryTree.h"

__declspec(noinline) unsigned int PcPackedTreeLeftCount(unsigned int count)
{
    if (count <= 1u)
        return 0u;

    unsigned int height = 1u;
    while (LowBitMask(height) < count)
        ++height;

    unsigned int partial = 1u << (height - 2u);
    unsigned int missing = LowBitMask(height) - count;
    if (partial >= missing)
        partial = missing;
    return LowBitMask(height - 1u) - missing + partial;
}

void PcGenerateSubTreeOrdering(unsigned int* ordering,
                                       unsigned int count,
                                       unsigned int first,
                                       unsigned int index)
{
    while (count > 0u)
    {
        if (count == 1u)
        {
            ordering[index] = first;
            return;
        }

        unsigned int leftCount = PcPackedTreeLeftCount(count);
        unsigned int root = first + leftCount;
        ordering[index] = root;
        PcGenerateSubTreeOrdering(ordering, leftCount, first, index * 2u + 1u);
        index = index * 2u + 2u;
        first = root + 1u;
        count -= leftCount + 1u;
    }
}

void PcGeneratePackedBinaryTreeOrdering(unsigned int* ordering,
                                         unsigned int count)
{
    PcGenerateSubTreeOrdering(ordering, count, 0u, 0u);
}
