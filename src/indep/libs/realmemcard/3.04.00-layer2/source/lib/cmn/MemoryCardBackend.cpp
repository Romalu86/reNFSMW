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
    void TrcStartGame(const StartGameInfo&)  {}
    void TrcCardExists(const CardID&)  {}
    void TrcGetCardInfo(const CardID&)  {}
    void TrcLoadFile(const CardID&,const FileInfo&)  {}
    void TrcSaveFile(const CardID&,const FileInfo&,SaveTaskType,unsigned int,unsigned int)  {}
    void TrcDeleteFile(const CardID&,const FileInfo&)  {}
    void TrcListFiles(const CardID&,const FileInfo&,ListTaskType)  {}
    void CardExists(const CardID&)  {}
    void GetCardInfo(const CardID&)  {}
    void OpenFile(const CardID&,const FileInfo&,FileOpenMode)  {}
    void CloseFile(OpenFileDescriptor*)  {}
    void DeleteFile(const CardID&,const char*,const char*)  {}
    void Read(OpenFileDescriptor*,void*,int)  {}
    void Write(OpenFileDescriptor*,void*,int)  {}
    void Seek(OpenFileDescriptor*,int,SeekFrom)  {}
    void Flush(OpenFileDescriptor*)  {}
    void SetFileAttribute(const CardID&,const char*,const char*,FileAttribute)  {}
    void FindFile(const CardID&,const char*,const char*)  {}
    Message* GetMessage(int) 
    {
        mMessage.Clear();
        return &mMessage;
    }
    void SendMessage(UserMessage,int)  {}
    bool IsBusy()  { return false; }
    const wchar_t* GetCardName(const CardID&) 
    {
        mMutex->Lock();
        std::memset(cardName,0,sizeof cardName);
        const wchar_t* name=Locale::GetString(6,0);
        if(name)std::memcpy(cardName,name,std::wcslen(name)*sizeof(wchar_t));
        mMutex->Unlock();
        return cardName;
    }
    int GetBlockSize(const CardID&)  { return 0; }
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
static_assert(sizeof(SystemInterface)==16 &&
    sizeof(MemoryCardBackend)==132,"Native PC memory-card backend representation");
}
