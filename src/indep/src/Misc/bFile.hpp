#pragma once

class bFile;
struct MemoryFileEntry;
enum bFileOpenMode
{
    BOPEN_MODE_READONLY = 1,
    BOPEN_MODE_WRITE = 6,
    BOPEN_MODE_APPEND = 2
};

void bSyncTaskRun();
void bThreadYield(int ticks);
bool bIsMainThread();
unsigned int bFileGetFilenameHash(const char* filename);
int GetRealFileOpenFlags(bFileOpenMode mode);
void AddMemoryFile(void* memory);
void RemoveMemoryFile(void* memory);
MemoryFileEntry* FindMemoryFileEntry(const char* filename);
void bFileFlushCachedFiles();
void bFileFlushCacheFile(const char* filename);
void bInitFileSystem();
void bCloseFileSystem();
void bServiceFileSystem();
void bWaitUntilAsyncDone(bFile* file);
bFile* bOpen(const char* filename, int mode, int printError);
void bClose(bFile* file);
int bFileSize(bFile* file);
int bFileSize(const char* filename);
int bFileExists(const char* filename);
int bFilePosition(bFile* file);
void bGetFilename(bFile* file, char* filename, int size);
void bReadAsync(bFile* file, void* buffer, int bytes, void (*callback)(int), int parameter);
void bRead(bFile* file, void* buffer, int bytes);
void bSeek(bFile* file, int position, int mode);
int bIsAsyncDone(bFile* file);
void bWrite(bFile* file, const void* buffer, int bytes);
void* bGetFile(const char* filename, int* size, int allocationParams);
int bFPrintf(bFile* file, const char* format, ...);
void bWriteToFile(const char* filename, void* buffer, int bytes);
void bAppendToFile(const char* filename, void* buffer, int bytes);
const char* bFileGetDisculatorOffset(int* offset, const char* filename);

// R26 complete native file/device setup boundaries.
bool bInitDisculatorDriver(const char* dir_filename, const char* data_filename);
void PcFileSearchPathChanged();
void PcInstallDefaultDisculator();
