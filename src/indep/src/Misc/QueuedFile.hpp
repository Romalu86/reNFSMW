#pragma once

struct QueuedFileParams {
    int Priority,BlockSize;
    bool Compressed;
    int UncompressedSize;
};
extern int QueuedFileDefaultPriority;
bool IsQueuedFileJoyloggable(const char* filename);
void SetQueuedFileMinPriority(int priority);
void CheckQueuedFileCallbacks();
void StartQueuedFileReading();
void SortQueuedFiles(const char* filename);
void ServiceQueuedFiles();
bool IsQueuedFileBusy();
void BlockWhileQueuedFileBusy();
void InitQueuedFiles();
void CloseQueuedFiles();
int GetQueuedFileSize(const char* filename);
void AddQueuedFile(void* destination, const char* filename, int offset, int size,
                   void (*callback)(int, int), int parameter, QueuedFileParams* params);
void AddQueuedFile2(void* destination, const char* filename, int offset, int size,
                    void (*callback)(int, int, int), int parameter, int parameter2, QueuedFileParams* params);
void QueuedFileSetJoylogEnabled(bool enabled);

int PcGetQueuedDecompressionCount();
