#include "../../misc/GameFlow.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../FEManager.hpp"
#include "../../Gameplay/GManager.h"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEngine.h"
#include "../../feng/FEMath.h"
#include "../../Gameplay/GRaceStatus.h"
#include <cstdarg>
#include <cstddef>
#include <new>
#include "MemoryCard.hpp"
#include "MemoryCardImp.hpp"
#include "MemoryCardHelper.hpp"
#include "../MenuScreens/Memcard/uiMemcardBase.hpp"
#include "../database/FEDatabase.hpp"
#include "../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../../misc/bFile.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../../bware/inc/bMemoryAllocator.hpp"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>

// Original static singleton; native zero-filled pointer0091CB20.
MemoryCard* MemoryCard::s_pThis;
static_assert(sizeof(MemoryCard)==0xD4,"Native MemoryCard allocation extent");
#pragma bss_seg(push, ".bss$A17")
unsigned short gSaveType0[32];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A18")
unsigned short gSaveType1[32];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A19")
unsigned short gSaveType2[16];
#pragma bss_seg(pop)

void InitMemoryCard()
{
    MemoryCard::s_pThis=::new ("MemoryCard",0) MemoryCard;
    bStrCpy(gSaveType0,"Profile");
    bStrCpy(gSaveType1,"Thumbnail");
    bStrCpy(gSaveType2,"Image");
    bStrCpy(MemoryCardImp::gContentName,"NFSMWSD");
    MemoryCard::s_pThis->Init();
}

#pragma optimize("y", off)
void MemoryCard::Init()
{
    static_assert(offsetof(MemoryCard,gameTitle_)==0x7C &&
        offsetof(MemoryCard,m_Type)==0xBC && offsetof(MemoryCard,m_DataSize)==0xC0 &&
        offsetof(MemoryCard,m_TimeOffsetSec)==0xC4 && offsetof(MemoryCard,m_pIMemcard)==0xC8 &&
        offsetof(MemoryCard,m_pFEScreen)==0xCC && offsetof(MemoryCard,m_pImp)==0xD0,
        "Native MemoryCard title and tail fields");
    static_assert(sizeof(Realmc::SystemInterface)==16 && sizeof(MemoryCardImp)==12 &&
        sizeof(RealmcIface::GameInfo)==0x4C,"Native memory card initialization objects");
    static Realmc::SystemInterface system;
    static MemoryCardImp implementation;
    static Realmc::SystemInterface* initializedSystem;
    if (!initializedSystem)
    {
        system.mAllocator=gMemoryAllocator;
        void* threadMemory=::operator new[](sizeof(MyThread));
        system.mThread=threadMemory ? ::new (threadMemory) MyThread : 0;
        void* mutexMemory=::operator new[](sizeof(MyMutex));
        system.mMutex=mutexMemory ? ::new (mutexMemory) MyMutex : 0;
        system.mGetStrCallback=GetLocaleString;
        initializedSystem=&system;
    }
    m_pImp=&implementation;
    // Preserve the original byte-to-UTF16 sign extension in bStrCpy.
    bStrCpy(reinterpret_cast<unsigned short*>(gameTitle_),
        "Need\xA0" "for\xA0" "Speed\x99\xA0" "Most\xA0" "Wanted");
    void* gameMemory=::operator new[](sizeof(RealmcIface::GameInfo));
    RealmcIface::GameInfo* game=gameMemory ? ::new (gameMemory)
        RealmcIface::GameInfo(gameTitle_,0,false,false) : 0;
    pcOwnedAllocation=game;
    m_pIMemcard=RealmcIface::MemcardInterface::CreateInstance(&system,&gMemcardCallbacks,game);
    m_TimeOffsetSec=0;
    m_pLocaleFileHandler=0;
}
#pragma optimize("", on)

// Complete native00518B40..00518C08. This scans the older game's save directory.
void MemoryCard::ListOldSaveFilesPC()
{
    char directory[256];
    WIN32_FIND_DATAA entry;
    SHGetFolderPathA(0,CSIDL_LOCAL_APPDATA|CSIDL_FLAG_CREATE,0,0,directory);
    bStrCat(directory,directory,"\\");
    bStrCat(directory,directory,"NFS Underground 2");
    bStrCat(directory,directory,"\\*");
    HANDLE search=FindFirstFileA(directory,&entry);
    if(search!=INVALID_HANDLE_VALUE)
    {
        unsigned int count=1;
        if(FindNextFileA(search,&entry))
        {
            do { ++count; } while(FindNextFileA(search,&entry));
            if(count>2) s_pThis->m_bOldSaveFileExists=true;
        }
        FindClose(search);
    }
    EndListingOldSaveFiles();
}

enum LOCALESTATE { LOCALE_LANGUAGEID = 0, LOCALE_LANGUAGECOUNT = 1, LOCALE_STRINGCOUNT = 2, LOCALE_HASINDEX = 3 };

void* LOCALE_create(void*,int);
void LOCALE_setstate(void*,LOCALESTATE,int);
const char* LOCALE_getstrA(const void*,int);
char* GetLanguageName(eLanguages);

// PC 00517F80.
MemoryCardMessage::MemoryCardMessage(const wchar_t* message,unsigned int count,const wchar_t** options)
{
    bStrCpy(reinterpret_cast<unsigned short*>(mMsg),reinterpret_cast<const unsigned short*>(message));
    mnOptions=count;
    for(unsigned int i=0;i<count;++i) bStrCpy(reinterpret_cast<unsigned short*>(mOptions[i]),reinterpret_cast<const unsigned short*>(options[i]));
}

// PC 00518090.
bool MemoryCard::IsCardAvailable()
{
    if (s_pThis && (s_pThis->m_LastError==0 || s_pThis->m_LastError==11)) return true;
    return false;
}

// PC 005180B0.
void MemoryCard::SetExtraParam(SaveType type,const char* filename,void* buffer,unsigned int bytes)
{
    if(s_pThis) {
        s_pThis->m_ReqFilename=filename;
        s_pThis->m_Type=type;
        s_pThis->m_pBuffer=static_cast<char*>(buffer);
        s_pThis->m_DataSize=bytes;
    }
}

// PC 005180F0.
int MemoryCard::GetEntryCount()
{
    return s_pThis ? s_pThis->m_EntryCount : 0;
}

// PC 00518100.
void MemoryCard::InitCommand(int operation)
{
    m_ReqOp=0;
    m_bWaitingForResponse=false;
    m_MemOp=operation;
    m_LastError=0;
}

// PC 00518120.
bool MemoryCard::FoundInBoot()
{
    return s_pThis ? s_pThis->m_bBootFoundFile : false;
}


// PC 00518150.
int MemoryCard::GetImageIndex(const char* name)
{
    signed char c=static_cast<signed char>(name[7]);
    int result=0;
    if(c>='0' && c<='9') result=c-'0';
    if(c>='A' && c<='Z') result=c-'7';
    return result;
}

// PC 00518180.
int MemoryCard::GetImageFileProfileNameLength(const char* name)
{
    const char* end=name+6;
    while(*end=='_') --end;
    return static_cast<int>(end-name)+1;
}

// PC 005181A0.
void MemoryCard::BuildImageDisplayName()
{
    bStrCpy(m_Filename,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    int length=bStrLen(m_Filename);
    m_Filename[length]=' ';
    bStrCpy(m_Filename+length+1,"DVD 1");
    bStrNCpy(MemoryCardImp::gContentName,m_Filename,16);
}

// PC 00518200.
void MemoryCard::StartBootSequence()
{
    m_bInBootSequence=true;
    gMemcardSetup.mOp=0x20;
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x4000);
}


// PC 00518250.
bool MemoryCard::CheckForOldSaveFile()
{
    return m_bOldSaveFileExists;
}

// PC 00518260.
void MemoryCard::LoadLocale(eLanguages language)
{
    if(!s_pThis) return;
    char filename[64];
    bStrCpy(filename,"memcard/LOCALE_");
    if(static_cast<int>(language)>=14 && static_cast<int>(language)<=15) bStrCat(filename,filename,"ENGLISH.loc");
    else {
        bStrCat(filename,filename,GetLanguageName(language));
        bStrCat(filename,filename,".loc");
    }
    if(!s_pThis->m_pLocaleFileHandler) s_pThis->m_pLocaleFileHandler=bMalloc(1024,0);
    int bytes=bFileSize(filename);
    bFile* file=bOpen(filename,1,1);
    bRead(file,s_pThis->m_pLocaleFileHandler,bytes);
    bClose(file);
    LOCALE_create(s_pThis->m_pLocaleFileHandler,1);
    LOCALE_setstate(s_pThis->m_pLocaleFileHandler,LOCALE_LANGUAGEID,0);
}

// PC 00518350.
int MemoryCard::GetPrefixLength()
{
    return bStrLen(m_pImp->GetPrefix());
}

// PC 00518370.
const char* MemoryCard::GetPrefix()
{
    return m_pImp->GetPrefix();
}

// PC 00518380.
const char* MemoryCard::GetLocaleString(int id)
{
    return LOCALE_getstrA(s_pThis->m_pLocaleFileHandler,id);
}

// PC 005183A0.
unsigned short* MemoryCard::GetCheckCardString()
{
    return const_cast<unsigned short*>(reinterpret_cast<const unsigned short*>(L""));
}

// PC 005183C0.
void MemoryCard::SetActiveCard(RealmcIface::CardId card)
{
    if(!Joylog::IsReplaying()) m_pIMemcard->SetActiveCard(card);
}

// PC 005183E0.
void MemoryCard::SetMessageMode(unsigned int mode,bool show)
{
    if(s_pThis) s_pThis->m_pIMemcard->SetMessage(show ? RealmcIface::MESSAGE_SHOW : RealmcIface::MESSAGE_HIDE,mode);
}

// PC 00518410.
void MemoryCard::MessageDone(RealmcIface::MessageChoices choice)
{
    if(m_bWaitingForResponse) {
        m_pIMemcard->MessageDone(choice);
        m_bWaitingForResponse=false;
    }
}

// PC 00518440.
void MemoryCard::BootupCheck(const char*)
{
    bStrCat(m_Filename,m_pImp->GetPrefix(),"*");
    m_pImp->ConstructSaveInfo(ST_PROFILE,"",FEDatabase->GetUserProfileSaveSize(false));
    m_BootupParams.mEntryNamePattern=m_Filename;
    m_BootupParams.mNumSaveTypes=1;
    m_BootupParams.mSaveReqs=m_pImp->GetSaveReqArray();
    m_BootupParams.mValidCardIds=1;
    InitCommand(MO_BootUp);
    if(!Joylog::IsReplaying()) m_pIMemcard->BootupCheck(&m_BootupParams,0,0,0);
}

// PC 00518600.
void MemoryCard::ShowOnlyAutoSaveMessages()
{
    m_bManualSave=false;
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0x2);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0x4);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0x800);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x1);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x100);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x200);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x400);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x1000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x2000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x4000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x8000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x10000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x20000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x40000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x80000);
}

// PC 00518710.
void MemoryCard::ShowOnlyCreateListMessages()
{
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0x1);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x2);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x4);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x800);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x100);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x200);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x400);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x1000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x2000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x4000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x8000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x10000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x20000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x40000);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x80000);
}


// PC 00518840.
void MemoryCard::CheckCard(int)
{
    InitCommand(MO_CheckCard);
    if(!Joylog::IsReplaying()) m_pIMemcard->CheckCard(RealmcIface::CARD_UNKNOWN);
}

// PC 00518870.
void MemoryCard::FakeLoad(int)
{
    if(m_MemOp!=MO_NONE) return;
    InitCommand(MO_FakeLoad);
    if(!Joylog::IsReplaying()) m_pIMemcard->CheckCard(RealmcIface::PORT1_SLOT1);
}

// PC 005188B0.
void MemoryCard::LoadYNCF(int)
{
    if(m_MemOp!=MO_NONE) return;
    InitCommand(MO_LoadYNCF);
    if(!Joylog::IsReplaying()) m_pIMemcard->CheckCard(RealmcIface::PORT1_SLOT1);
}

// PC 005188F0.
void MemoryCard::Save(const char* name)
{
    SetExtraParam(ST_PROFILE,name,0,FEDatabase->GetUserProfileSaveSize(false));
    if(!m_pImp->GetSaveInfo()) {
        m_pImp->ConstructSaveInfo(ST_PROFILE,name,m_DataSize);
        bStrCat(m_Filename,m_pImp->GetPrefix(),name);
    }
    bStrNCpy(MemoryCardImp::gContentName,name,16);
    m_pBuffer=static_cast<char*>(bMalloc(m_DataSize,0x40));
    FEDatabase->SaveUserProfileToBuffer(m_pBuffer,m_DataSize);
    m_Header[0]=0x10D;
    m_Header[1]=m_DataSize;
    InitCommand(MO_Save);
    if(!Joylog::IsReplaying()) m_pIMemcard->Save(m_Filename,reinterpret_cast<char*>(m_Header),m_pBuffer,m_pImp->GetSaveInfo(),0);
}

// PC 005189F0.
void MemoryCard::Load(const char* name)
{
    SetExtraParam(ST_PROFILE,name,0,FEDatabase->GetUserProfileSaveSize(false));
    FEDatabase->AllocBackupDB(true);
    m_pBuffer=static_cast<char*>(bMalloc(m_DataSize,0x40));
    if(name) {
        bStrNCpy(MemoryCardImp::gContentName,name,16);
        bStrCat(m_Filename,m_pImp->GetPrefix(),name);
    }
    InitCommand(MO_Load);
    if(!Joylog::IsReplaying()) m_pIMemcard->Load(m_Filename,0,0,reinterpret_cast<const wchar_t*>(MemoryCardImp::gContentName),0);
}

// PC 00518AC0.
void MemoryCard::Delete(const char* name)
{
    InitCommand(MO_Delete);
    if(name) {
        bStrNCpy(MemoryCardImp::gContentName,name,16);
        bStrCat(m_Filename,m_pImp->GetPrefix(),name);
    }
    if(!Joylog::IsReplaying()) m_pIMemcard->Delete(m_Filename,reinterpret_cast<const wchar_t*>(MemoryCardImp::gContentName));
}

// PC 00518C30.
void MemoryCard::ReleasePendingMessage()
{
    if(m_PendingMessage) {
        delete m_PendingMessage;
        m_PendingMessage=0;
    }
}

// PC 00526800.
void MemoryCard::DoAutoSave()
{
    m_bCheckingCardForAutoSave=false;
    if((gMemcardSetup.mOp&0xF0)==0xB0) {
        m_bManualSave=true;
        m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0xFFFFFFFFu);
        m_pIMemcard->SetMessage(RealmcIface::MESSAGE_HIDE,0x100);
    } else ShowOnlyAutoSaveMessages();
    Save(FEDatabase->CurrentUserProfiles[0]->GetProfileName());
}

// PC 005268A0.
void MemoryCard::StartListingOldSaveFiles()
{
    m_bListingOldSaveFiles=true;
    ListOldSaveFilesPC();
}

void MemoryCard::SetMonitor(bool enabled)
{
    InitCommand(MO_SetMonitor);
    if (!Joylog::IsReplaying())
        m_pIMemcard->SetMonitor(enabled ? RealmcIface::MONITOR_ON : RealmcIface::MONITOR_OFF);
    if (!enabled && Joylog::IsReplaying())
        IJoyHelper::EmulateMemoryCardLibrary(Joylog::GetData(8,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 005268B0.
void MemoryCard::SetAutoSaveEnabled(bool enabled)
{
    char name[16];
    bStrCpy(name,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    SetExtraParam(ST_PROFILE,name,0,FEDatabase->GetUserProfileSaveSize(false));
    bStrCat(m_Filename,m_pImp->GetPrefix(),name);
    bStrNCpy(MemoryCardImp::gContentName,name,16);
    bool show=m_pFEScreen && (gMemcardSetup.mOp&0xF0)==0xA0;
    m_bManualSave=show;
    m_pIMemcard->SetMessage(show ? RealmcIface::MESSAGE_SHOW : RealmcIface::MESSAGE_HIDE,0xFFFFFFFFu);
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,1);
    if(enabled) {
        gMemcardSetup.mPreviousCommand=gMemcardSetup.mOp&0xF0;
        gMemcardSetup.mOp=(gMemcardSetup.mOp&0xFFFFFFAFu)|0xA0;
    } else m_bDisablingAutoSaveForSave=true;
    InitCommand(MO_AutoSave);
    if(!Joylog::IsReplaying()) m_pIMemcard->SetAutosave(enabled ? RealmcIface::AUTOSAVE_ENABLE : RealmcIface::AUTOSAVE_DISABLE,0,0,name,RealmcIface::CARD_UNKNOWN);
    if(!enabled && Joylog::IsReplaying()) IJoyHelper::EmulateMemoryCardLibrary(Joylog::GetData(8,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 00562B80.
void MemoryCard::List(const char* pattern,RealmcIface::TitleInfo* title)
{
    SetExtraParam(ST_PROFILE,0,0,0);
    m_EntryCount=0;
    bStrCat(m_Filename,m_pImp->GetPrefix(),"*");
    InitCommand(MO_List);
    if(!Joylog::IsReplaying()) m_pIMemcard->FindEntries(pattern ? pattern : m_Filename,title);
    else IJoyHelper::EmulateMemoryCardLibrary(Joylog::GetData(8,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 00563CB0.
void MemoryCard::ProcessTask()
{
    if(m_pFEScreen) {
        switch(m_ReqOp) {
        case MO_Load: Load(m_ReqFilename); m_ReqOp=0; return;
        case MO_Delete: Delete(m_ReqFilename); m_ReqOp=0; return;
        case MO_List: List(0,0); break;
        default: break;
        }
    }
    m_ReqOp=0;
}


// R18 UI callback continuation.
// PC0054F5D0. The B0 command intentionally does not add a null-screen guard.
#pragma optimize("s", on)
#pragma inline_depth(1)
void MemoryCard::HandleAutoSaveOverwriteMessage()
{
    if((gMemcardSetup.mOp&0xF0)!=0xB0 && !m_pFEScreen) MemcardEnter(0,0,0xD1,0,0,0,0);
    else m_pFEScreen->HandleAutoSaveOverwriteMessage();
}
#pragma inline_depth()
#pragma optimize("", on)

void MemoryCard::HandleAutoSaveError()
{
    UIMemcardBase* screen=m_pFEScreen;
    if(gMemcardSetup.GetCommand()!=0xB0 && !screen) MemcardEnter(0,0,0x91,0,0,0,0);
    else screen->HandleAutoSaveError();
}

extern int IsMemcardEnabled,IsAutoSaveEnabled;
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};


bool MemoryCard::ShouldDoAutoSave(bool bForce)
{
    if(bForce) return true;
    if(skipNextAutoSave_) { skipNextAutoSave_=false;return false; }
    if(FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode() || !IsMemcardEnabled || !IsAutoSaveEnabled) return false;
    if(!FEDatabase->GetGameplaySettings()->AutoSaveOn && !m_bCardRemoved) return false;
    if(FEDatabase->IsFinalEpicChase()) return true;
    if(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetIsBossRace())
        return false;
    return true;
}


void MemoryCard::EndListingOldSaveFiles()
{
    bool exists=m_bOldSaveFileExists;m_bListingOldSaveFiles=false;
    if(exists) {
        FEngEnqueueGameMessage(cFEng::Get(), 0x7E998E5Eu,0,0xFF);
        DialogInterface::ShowOneButton("","",dialog_info,0x417B2601u,0x34DC1BECu,0xC5E2BEACu);
    }
    CareerSettings* career=FEDatabase->GetCareerSettings();career->AwardOneTimeCashBonus(m_bOldSaveFileExists);
}

// R25 complete PC constructor00517FF0..0051806D. No overall sizeof claim.
MemoryCard::MemoryCard()
{
    m_MemOp=0;
    m_bWaitingForResponse=false;
    m_pIMemcard=0;
    m_PendingMessage=0;
    m_BootupParams.Clear();
    m_Type=ST_PROFILE;
    m_bBootFoundFile=false;
    m_bAutoSave=false;
    m_bInAutoSave=false;
    m_bCheckingCardForAutoSave=false;
    m_bCheckingCardForOverwrite=false;
    m_bAutoSaveRequested=false;
    m_bAutoSaveCardPulled=false;
    m_ReqOp=0;
    m_bRetryBootCheck=false;
    m_bManualSave=false;
    m_bAutoSaveCardPulledDuringSave=false;
    m_bOldSaveFileExists=false;
    m_bListingOldSaveFiles=false;
    m_bFoundAutoSaveFile=false;
    m_bMemcardScreenShowing=false;
    m_bCardRemoved=false;
    m_bRetryAutoSave=false;
    m_bInitialized=false;
    m_bDisablingAutoSaveForSave=false;
    m_bAutoLoading=false;
    m_bListingForCreate=false;
    m_bHUDLoaded=false;
    skipNextAutoSave_=false;
    monitoringEnabled_=false;
    pcAutoSaveOverlay=0;
    controllerErrorsSuppressedForSave=0;
    preserveControllerErrorSuppression=0;
    m_nPlayer=0;
    m_bInBootSequence=true;
}

// Provisional original identity; complete non-deleting PC body00518070..00518085.
MemoryCard::~MemoryCard()
{
    s_pThis=0;
    ::operator delete(pcOwnedAllocation);
}

// Provisional PC-only method00518C50..00518DE5, complete call boundary.
void MemoryCard::ShowSaveStatusPC()
{
    if(pcAutoSaveOverlay) return;
    pcAutoSaveOverlay=1;
    if(!FEngPackageIsPushed(cFEng::Get(), "Autosave_Overlay.fng"))
        cFEng::Get()->GetEngine()->PushPackage("Autosave_Overlay.fng",104,0);
    cFEng* frontend=cFEng::Get();
    unsigned int message=FEHashUpper("SAVE");
    frontend->SendPackageNotification(message,"Autosave_Overlay.fng",MsgTarget_PackageAndContents);
    bool wideScreen=FEDatabase->GetVideoSettings()->WideScreen;
    GRaceParameters* race=GRaceStatus::Exists() ? GRaceStatus::Get().GetRaceParameters() : 0;
    unsigned int positionMessage;
    if(race && race->GetIsDDayRace())
        positionMessage=FEHashUpper(wideScreen ? "LEFT_WIDE" : "LEFT_NORM");
    else if(FEngPackageIsPushed(cFEng::Get(), "SMS_MailBoxes.fng") || GManager::Get().GetHasPendingSMS()) {
        positionMessage=FEHashUpper("SMS_MAILBOX");
        frontend=cFEng::Get();
        message=FEHashUpper("HIDE_INCOMING");
        frontend->SendPackageNotification(message,0,MsgTarget_PackageAndContents);
    } else
        positionMessage=FEHashUpper(wideScreen ? "RIGHT_WIDE" : "RIGHT_NORM");
    cFEng::Get()->SendPackageNotification(positionMessage,"Autosave_Overlay.fng",MsgTarget_PackageAndContents);
}

// Provisional PC-only method00518DF0..00518E6A, complete call boundary.
void MemoryCard::HideSaveStatusPC()
{
    if(!pcAutoSaveOverlay) return;
    pcAutoSaveOverlay=0;
    cFEng* frontend=cFEng::Get();
    unsigned int message=FEHashUpper("SAVE_DONE");
    frontend->SendPackageNotification(message,"Autosave_Overlay.fng",MsgTarget_PackageAndContents);
    frontend=cFEng::Get();
    message=FEHashUpper("SHOW_INCOMING");
    FEngEnqueuePackageMessage(frontend, message,0,MsgTarget_PackageAndContents);
}

// PC00526860..0052689A. Native ShowMessages(true) inline boundary retained.
void MemoryCard::EndAutoSave()
{
    if(!m_bRetryAutoSave) m_MemOp=0;
    m_bCheckingCardForAutoSave=false;
    m_bCheckingCardForOverwrite=false;
    m_bInAutoSave=false;
    FEManager::mInstance->SuppressControllerError(false);
    ShowMessages(true);
    HideSaveStatusPC();
}

// PC00562AB0..00562B1D, original StartAutoSave__10MemoryCardb.
void MemoryCard::StartAutoSave(bool bForce)
{
    if(!ShouldDoAutoSave(bForce) || !FEDatabase->bProfileLoaded) return;
    if((gMemcardSetup.mOp&0xF0)!=0xB0) {
        ShowSaveStatusPC();
        gMemcardSetup.mOp=0;
    }
    if(m_bCardRemoved) {
        HandleAutoSaveError();
        return;
    }
    m_bInAutoSave=true;
    m_bCheckingCardForAutoSave=true;
    FEManager::mInstance->SuppressControllerError(true);
    DoAutoSave();
}

// Complete native00526A20..00526AA5. First original IsScriptSet operation is inline.
bool MemoryCard::IsSaveStatusVisiblePC()
{
    if(pcAutoSaveOverlay) return true;
    unsigned int script=FEHashUpper("LEAVE");
    unsigned int object=FEHashUpper("AUTOSAVE_ICON_GROUP");
    if(FEngIsScriptSet("Autosave_Overlay.fng",object,script)) return true;
    script=FEHashUpper("APPEAR");
    object=FEHashUpper("AUTOSAVE_ICON_GROUP");
    return FEngIsScriptSet("Autosave_Overlay.fng",object,script);
}

// Provisional original binding; complete native005436B0..005436F0.
bool MemoryCard::IsCardBusy()
{
    if(!s_pThis) return false;
    if(!s_pThis->m_pIMemcard->IsResettable()) return true;
    if(s_pThis->IsSaveStatusVisiblePC()) return true;
    if (s_pThis->m_bInAutoSave && !s_pThis->m_bWaitingForResponse) return true;
    return false;
}

// PC00563D10..00563E81. Original Update SDK boundary and complete PC UI suffix.
void MemoryCard::Tick(int TickCount)
{
    if(m_MemOp==MO_NONE && m_ReqOp!=0) ProcessTask();
    if(m_bAutoSaveRequested && m_bHUDLoaded) {
        GManager* manager=&GManager::Get();
        if(manager && !manager->GetHasPendingSMS()) {
            m_bHUDLoaded=false;
            m_bAutoSaveRequested=false;
            StartAutoSave(false);
        }
    }
    if(Joylog::IsReplaying()) {
        while(ReplayJoyOp()!=MJ_None) {}
    } else {
        m_pIMemcard->Update(static_cast<unsigned int>(TickCount));
        if(Joylog::IsCapturing()) CaptureJoyOp(MJ_None);
    }
    if(!FEDatabase || FEDatabase->IsOptionsMode()) return;
    if(cFEng::Get()->IsPackagePushed("MC_Main.fng") ||
       cFEng::Get()->IsPackagePushed("InGame_MC_Main.fng") || IsSaveStatusVisiblePC()) {
        if(!FEManager::Get()->IsAllowingControllerError() && !TheGameFlowManager.IsInGame()) return;
        if(cFEng::Get()->IsPackagePushed("InGamePhotoMaster.fng") ||
           cFEng::Get()->IsPackagePushed("PostRace_Pursuit.fng")) preserveControllerErrorSuppression=1;
        controllerErrorsSuppressedForSave=1;
        FEManager::Get()->AllowControllerError(false);
        FEManager::Get()->SuppressControllerError(true);
    } else if(controllerErrorsSuppressedForSave) {
        controllerErrorsSuppressedForSave=0;
        if(!FEManager::Get()->IsAllowingControllerError()) {
            if(preserveControllerErrorSuppression) {
                preserveControllerErrorSuppression=0;
                return;
            }
            FEManager::Get()->AllowControllerError(true);
            FEManager::Get()->SuppressControllerError(false);
        }
    }
}
