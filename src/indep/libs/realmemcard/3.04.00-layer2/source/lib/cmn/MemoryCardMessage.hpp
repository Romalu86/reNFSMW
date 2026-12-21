#pragma once
#include "../../../include/common/realmemcard/memcard.h"
#include <cstring>
namespace Realmc {
// Original PC concrete name is unknown. The complete104-byte SDK object and
// every accessed Message/TRC field are independently established by native code.
class MemoryCardMessage : public Message
{
public:
    MemoryCardMessage() { Init(); }
    virtual ~MemoryCardMessage() {}
    void Init() { std::memset(static_cast<void*>(this),0,sizeof *this); }
    void Clear() { Init(); }
    static int PackMsgOptions(int a,int b=0,int c=0,int d=0)
    {
        return static_cast<int>((static_cast<unsigned int>(d)<<24)|
            (static_cast<unsigned int>(c)<<16)|(static_cast<unsigned int>(b)<<8)|static_cast<unsigned int>(a));
    }
    void _SetMsgOptions(int packed)
    {
        info.trc.mNumOptions=0;
        while(packed)
        {
            const unsigned int n=info.trc.mNumOptions++;
            const int id=packed&255;
            info.trc.mOptions[n].mMsgId=id;
            info.trc.mOptions[n].mMsg=Locale::GetString(id,0);
            packed>>=8;
        }
    }
    void TRC_msg(int id,int options)
    {
        Init();mMsg=LMSG_TRC;info.trc.mMsgId=id;
        info.trc.mMsg=Locale::GetString(id,0);
        _SetMsgOptions(options);
    }
    void TRC_msg(int id,const wchar_t* content,int options)
    {
        Init();mMsg=LMSG_TRC;info.trc.mMsgId=id;
        info.trc.mMsg=Locale::GetString(id,"s",content);
        _SetMsgOptions(options);
    }
};
static_assert(sizeof(Message)==100 && sizeof(MemoryCardMessage)==104,"Native PC SDK message/TRC representation");
}
