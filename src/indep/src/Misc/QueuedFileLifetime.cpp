#include "QueuedFileInternal.hpp"

// Expand the original generic list destructor in the normal Sort path.
// QueuedFile.cpp supplies its native separate unwind-body provider; the linker
// keeps that earlier provider when resolving this shared COMDAT instantiation.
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
