#include "QueuedFileInternal.hpp"

template __forceinline bTList<QueuedFile>::~bTList();

QueuedFile::~QueuedFile() { bFreeSharedString(Filename); }

void SortQueuedFiles(const char* filename)
{
    bTList<QueuedFile> list;
    for (QueuedFile* file = WaitingQueuedFileList.GetHead(); file != WaitingQueuedFileList.EndOfList(); )
    {
        QueuedFile* next = file->GetNext();
        if (!bStrICmp(file->GetFilename(), filename))
        {
            file->Remove();
            list.AddTail(file);
        }
        file = next;
    }
    for (QueuedFile* file = list.GetHead(); file != list.EndOfList(); file = file->GetNext()) {}
    list.Sort(QueuedFile::SortBySeekPosition);
    WaitingQueuedFileList.AddTail(&list);
}
