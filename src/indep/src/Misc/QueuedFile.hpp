#pragma once

// Original Priority/BlockSize from FDR29@01750A54. PC extensions are typed
// by LoadSection0072DAC0 and QueuedFile consumers; their names are provisional.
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

int PcGetQueuedDecompressionCount(); // R26 actual standalone PC queue-count boundary.
