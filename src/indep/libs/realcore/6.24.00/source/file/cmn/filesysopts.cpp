#include "../../../include/common/realcore/file.h"

void MEM_clear(void* destination, int bytes);
void MEM_copy(void* destination, const void* source, int bytes);

FILESYSOPTS gFileSysOpts = {
    80, 0, 8, 128, 2, 1024, 28, 0, 0, 0,
    8192u, 128u, 0, 0, 0, 0, {0}
};
EA::TagValuePair FileAlignTvp = {2u, {128}, 0};
bool bIsFileSysInitialized = false;

bool FILE_getopts(FILESYSOPTS* options)
{
    const int bytes = options->size;
    if (bytes > 80)
        MEM_clear(options, bytes);
    MEM_copy(options, &gFileSysOpts, bytes);
    return true;
}

bool FILE_setopts(FILESYSOPTS* options)
{
    if (options->size < 80)
        MEM_clear(&gFileSysOpts, 80);
    MEM_copy(&gFileSysOpts, options, options->size);
    FileAlignTvp.mValue.mSize = options->AllocAlignBoundary;
    return true;
}
