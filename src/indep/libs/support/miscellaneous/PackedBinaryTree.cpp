#include "PackedBinaryTree.h"

// R26: complete native operations. The descriptive names are provisional;
// the original PackedBinaryTree.cpp owner is present in the PS2 source tree.
// PC 005CD0D0..005CD126. Keep x86's masked shift counts, including the
// nonterminating behavior for counts exceeding a representable full tree.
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

// PC 005CD130..005CD1A0. The left subtree is recursive; the native right
// subtree traversal updates the arguments and repeats without another call.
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

// PC 005CD1A0..005CD1B7. This is the complete standalone entry boundary.
void PcGeneratePackedBinaryTreeOrdering(unsigned int* ordering,
                                         unsigned int count)
{
    PcGenerateSubTreeOrdering(ordering, count, 0u, 0u);
}
