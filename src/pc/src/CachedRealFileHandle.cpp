#define NFSMW_CACHED_HANDLE_ADD_PROVIDER
#include "../../indep/src/Misc/CachedRealFileHandle.hpp"

CachedRealFileHandle* CachedRealFileHandle::AddHandle(const char* filename, int file_handle, int file_size)
{
    while (NumInstances >= 4 && RemoveUnusedHandle()) {}
    CachedRealFileHandle* entry = new CachedRealFileHandle(filename, file_handle, file_size);
    HandleList.AddTail(entry);
    return entry;
}
