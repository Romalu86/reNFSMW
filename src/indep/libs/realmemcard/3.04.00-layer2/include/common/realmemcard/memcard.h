#pragma once
#include "memcard_system.h"
#include <cstdint>

namespace Realmc {
struct CardID;
struct FileInfo { std::uint32_t objectRepresentation[2]; };

struct StartGameInfo { std::uint32_t objectRepresentation[4]; };
struct OpenFileDescriptor;
struct BlockCalculator;
enum SaveTaskType;
enum ListTaskType;
enum FileOpenMode;
enum SeekFrom;
enum FileAttribute;
enum UserMessage { UMSG_NONE=0,UMSG_WRITE_COMPLETE=1,UMSG_READ_COMPLETE=2,UMSG_YES=3,UMSG_NO=4,UMSG_OK=5,UMSG_DATA_OK=6,UMSG_DATA_CORRUPT=7,UMSG_EXPIRE_DELAY=8,UMSG_SHOW_CARD_CHECKING_MSG=9,UMSG_OPTION1=10,UMSG_OPTION2=11,UMSG_OPTION3=12,UMSG_OPTION4=13,UMSG_TOTAL=14 };
enum LibMessage { LMSG_NONE=0,LMSG_TRC_STARTGAME_DONE=1,LMSG_TRC_CARDEXISTS_DONE=2,LMSG_TRC_GETCARDINFO_DONE=3,LMSG_TRC_LOADFILE_DONE=4,LMSG_TRC_SAVECHECK_DONE=5,LMSG_TRC_SAVEFILE_DONE=6,LMSG_TRC_DELETEFILE_DONE=7,LMSG_TRC_LISTFILES_DONE=8,LMSG_TRC_LIST_DONE=9,LMSG_CARD_EXISTS_DONE=10,LMSG_CARD_INFO_DONE=11,LMSG_CREATE_DIRECTORY_DONE=12,LMSG_DELETE_DIRECTORY_DONE=13,LMSG_FIND_FILE_DONE=14,LMSG_OPEN_FILE_DONE=15,LMSG_CLOSE_FILE_DONE=16,LMSG_DELETE_FILE_DONE=17,LMSG_SET_ATTRIBUTE_DONE=18,LMSG_SEEK_DONE=19,LMSG_READ_DONE=20,LMSG_WRITE_DONE=21,LMSG_FLUSH_DONE=22,LMSG_MOUNT_DONE=23,LMSG_UNMOUNT_DONE=24,LMSG_IS_IT_YOUR_DIRECTORY=25,LMSG_IS_IT_YOUR_FILE=26,LMSG_TRC=27,LMSG_FILE_INFO=28,LMSG_READ_READY=29,LMSG_WRITE_READY=30,LMSG_CHECK_DATA_INTEGRITY=31,LMSG_FORMAT_DONE=32,LMSG_TASK_UNKNOWN=33 };
enum TaskResult { RESULT_SUCCESS=0,RESULT_FAILED=1,RESULT_CANCELLED=2,RESULT_RETRY=3,RESULT_UNKNOWN=4 };
enum CardStatus { STATUS_OK=0,STATUS_NO_CARD=1,STATUS_CARD_CHANGED=2,STATUS_CARD_UNFORMATTED=3,STATUS_CARD_DAMAGED=4,STATUS_WRONG_DEVICE=5,STATUS_CARD_FULL=6,STATUS_ACCESS_DENIED=7,STATUS_INSUFFICIENT_SPACE=8,STATUS_FILE_NOT_FOUND=9,STATUS_ENTRY_NOT_FOUND=10,STATUS_ENTRY_ALREADY_EXISTS=11,STATUS_FILE_NOT_OPENED=12,STATUS_FILE_CORRUPTED=13,STATUS_DIRECTORY_NOT_FOUND=14,STATUS_DIRECTORY_NOT_EMPTY=15,STATUS_TOO_MANY_OPENED_FILES=16,STATUS_CANNOTMOUNT=17,STATUS_FILE_DELETED=18,STATUS_RANGE_ERROR=19,STATUS_CARD_REMOVED=20,STATUS_INACCESSIBLE_CARD=21,STATUS_EXIT_TO_CARD_MANAGER=22,STATUS_FAILED=23,STATUS_UNKNOWN=4294967295 };
struct Message
{
    LibMessage mMsg;
    TaskResult mTaskResult;
    CardStatus mCardStatus;
    union DetailInfo
    {
        struct Trc
        {
            int mMsgId;const wchar_t* mMsg;unsigned int mNumOptions;
            struct Option { int mMsgId;const wchar_t* mMsg; } mOptions[4];
        } trc;

        std::uint32_t objectRepresentation[22];
    } info;
    Message() : mMsg(LMSG_NONE),mTaskResult(RESULT_UNKNOWN),mCardStatus(STATUS_UNKNOWN) {}
};
class BaseInterface
{
public:
    virtual int AddRef()=0;
    virtual int Release()=0;
    virtual void TrcStartGame(const StartGameInfo& info)=0;
    virtual void TrcCardExists(const CardID& cardID)=0;
    virtual void TrcGetCardInfo(const CardID& cardID)=0;
    virtual void TrcLoadFile(const CardID& cardID,const FileInfo& fileInfo)=0;
    virtual void TrcSaveFile(const CardID& cardId,const FileInfo& fileInfo,SaveTaskType saveTaskType,unsigned int firstUnusedSaveOption,unsigned int secondUnusedSaveOption)=0;
    virtual void TrcDeleteFile(const CardID& cardID,const FileInfo& fileInfo)=0;
    virtual void TrcListFiles(const CardID& cardID,const FileInfo& fileInfo,ListTaskType listType)=0;
    virtual void CardExists(const CardID& cardID)=0;
    virtual void GetCardInfo(const CardID& cardID)=0;
    virtual void OpenFile(const CardID& cardID,const FileInfo& fileInfo,FileOpenMode mode)=0;
    virtual void CloseFile(OpenFileDescriptor* fileHandle)=0;
    virtual void DeleteFile(const CardID& cardID,const char* directoryName,const char* fileName)=0;
    virtual void Read(OpenFileDescriptor* fileHandle,void* buffer,int bufferSize)=0;
    virtual void Write(OpenFileDescriptor* fileHandle,void* buffer,int bufferSize)=0;
    virtual void Seek(OpenFileDescriptor* fileHandle,int offset,SeekFrom seekFrom)=0;
    virtual void Flush(OpenFileDescriptor* openFileDescriptor)=0;
    virtual void SetFileAttribute(const CardID& cardID,const char* directoryName,const char* fileName,FileAttribute attribute)=0;
    virtual void FindFile(const CardID& cardID,const char* directoryName,const char* fileName)=0;
    virtual Message* GetMessage(int elapsedTime)=0;
    virtual void SendMessage(UserMessage msg,int value)=0;
    virtual bool IsBusy()=0;
    virtual const wchar_t* GetCardName(const CardID& cardId)=0;
    virtual int GetBlockSize(const CardID& cardId)=0;
    virtual BlockCalculator* GetBlockCalculator()=0;
    virtual ~BaseInterface() {}
};
class Interface : public BaseInterface
{
public:
    static Interface* CreateInstance(const SystemInterface& system);
};
}
