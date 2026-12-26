#include "../../../include/common/realmemcard/memcard.h"
#include "interfaceimp.h"
#include "MemoryCardMessage.hpp"
#include <cstring>
#include <cwchar>
#include <new>

namespace Realmc {
class MemoryCardBackend;
static wchar_t cardName[64];

class MemoryCardBackend : public InterfaceImp
{
    MemoryCardMessage mMessage;
public:
    explicit MemoryCardBackend(SystemInterface* system)
        : InterfaceImp(*system),mMessage() {}
    ~MemoryCardBackend()  {}
    void TrcStartGame(const StartGameInfo& info)  {}
    void TrcCardExists(const CardID& cardID)  {}
    void TrcGetCardInfo(const CardID& cardID)  {}
    void TrcLoadFile(const CardID& cardID,const FileInfo& fileInfo)  {}
    void TrcSaveFile(const CardID& cardId,const FileInfo& fileInfo,SaveTaskType saveTaskType,unsigned int firstUnusedSaveOption,unsigned int secondUnusedSaveOption)  {}
    void TrcDeleteFile(const CardID& cardID,const FileInfo& fileInfo)  {}
    void TrcListFiles(const CardID& cardID,const FileInfo& fileInfo,ListTaskType listType)  {}
    void CardExists(const CardID& cardID)  {}
    void GetCardInfo(const CardID& cardID)  {}
    void OpenFile(const CardID& cardID,const FileInfo& fileInfo,FileOpenMode mode)  {}
    void CloseFile(OpenFileDescriptor* fileHandle)  {}
    void DeleteFile(const CardID& cardID,const char* directoryName,const char* fileName)  {}
    void Read(OpenFileDescriptor* fileHandle,void* buffer,int bufferSize)  {}
    void Write(OpenFileDescriptor* fileHandle,void* buffer,int bufferSize)  {}
    void Seek(OpenFileDescriptor* fileHandle,int offset,SeekFrom seekFrom)  {}
    void Flush(OpenFileDescriptor* openFileDescriptor)  {}
    void SetFileAttribute(const CardID& cardID,const char* directoryName,const char* fileName,FileAttribute attribute)  {}
    void FindFile(const CardID& cardID,const char* directoryName,const char* fileName)  {}
    Message* GetMessage(int elapsedTime)
    {
        mMessage.Clear();
        return &mMessage;
    }
    void SendMessage(UserMessage msg,int value)  {}
    bool IsBusy()  { return false; }
    const wchar_t* GetCardName(const CardID& cardId)
    {
        mMutex->Lock();
        std::memset(cardName,0,sizeof cardName);
        const wchar_t* name=Locale::GetString(6,0);
        if(name)std::memcpy(cardName,name,std::wcslen(name)*sizeof(wchar_t));
        mMutex->Unlock();
        return cardName;
    }
    int GetBlockSize(const CardID& cardId)  { return 0; }
    BlockCalculator* GetBlockCalculator()  { return 0; }
    void ClearTask()  {}
};

Interface* Interface::CreateInstance(const SystemInterface& system)
{
    SetMemAllocator(system.mAllocator);
    if(!backendInstance)
    {
        void* memory=AllocateMemSize(0,sizeof(MemoryCardBackend),0,0,0);
        backendInstance=memory ? ::new(memory) MemoryCardBackend(const_cast<SystemInterface*>(&system)) : 0;
    }
    else backendInstance->AddRef();
    return backendInstance;
}

}
