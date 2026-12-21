#pragma once
#include "../../feng/FEngine.h"
#include "../../feng/FEString.h"
#include "../../feng/FEImage.h"

// Original named cFEng contract. PC stores mFEng at +0 and the bool at +4;
// native size8 is closed. The connected FEngine lifecycle remains pending.
class cFEng
{
public:
    static void Init();
    static void Destroy();
    static cFEng* Get() { return mInstance; }
    void QueuePackagePush(const char*, int, unsigned int, bool);
    void QueuePackagePop(int);
    void QueuePackageSwitch(const char*, int, unsigned int, bool);
    void PushNoControlPackage(const char*, FE_PACKAGE_PRIORITY);
    void PopNoControlPackage(const char*);
    void PushErrorPackage(const char*, int, unsigned int);
    void PopErrorPackage();
    void PopErrorPackage(int);
    FEPackage* FindPackageWithControl();
    FEPackage* FindPackageAtBase();
    FEPackage* FindPackageActive(const char*);
    FEPackage* FindPackageIdle(const char*);
    FEPackage* FindPackage(const char*);
    bool IsPackagePushed(const char*);
    bool IsPackageInControl(const char*);
    void PrintLoadedPackages();
    void UnloadPackage(FEPackage* package) { mFEng->UnloadPackage(package); }
    void QueuePackageMessage(unsigned int, const char*, FEObject*);
    void QueueGameMessage(unsigned int, const char*, unsigned int);
    void SendGameNotification(unsigned int message, const char* name, unsigned int control)
    { QueueMessage(message, name, MsgTarget_Game, control); }
    void SendPackageNotification(unsigned int message, const char* name, FEObject* object)
    { QueueMessage(message, name, object ? object : MsgTarget_PackageAndContents, 0xFF); }
    void QueueSoundMessage(unsigned int, const char*);
    void QueueGameMessagePkg(unsigned int, FEPackage*);
    void Service();
    void ServiceFengOnly();
    void DrawForeground();
    bool RecordPackageMarker(const char*);
    int GetNumPackageMarkers();
    const char* RecallPackageMarker();
    const char* PeekPackageMarker();
    void MakeLoadedPackagesDirty();
    void EnablePackageControl(FEPackage*, bool);
    bool IsErrorState() { return mFEng ? mFEng->IsErrorScreenMode() : false; }
    FEngine* GetEngine();
private:
    friend class WorldMap;
    friend FEPackage* FEngLocatePackage(cFEng*, const char*);
    friend bool FEngPackageIsPushed(cFEng*, const char*);
    friend class UICreateUserCountry;
    friend void ExitOnlineMode(const char*);
    friend class UIOnlineEA_Messenger;
    friend class UIOLGameRoom;
    void QueueChildPackagePops(const char*);
    cFEng();
    ~cFEng();
    void QueueMessage(unsigned int, const char*, FEObject*, unsigned int);
    void PauseAllSystems();
    void ResumeAllSystems(bool);
    static cFEng* mInstance;
    FEngine* mFEng;
    bool bWasPaused;
};

inline FEngine* cFEng::GetEngine() { return mFEng; }

class FEString;
FEString* FEngFindString(const char*, int);
void FEngSetLanguageHash(FEString*, unsigned int);
void FEngSetLanguageHash(const char*, unsigned int, unsigned int);
void FESetString(FEString*, const short*);
int FEPrintf(FEString*, const char*, ...);
int FEPrintf(const char*, int, const char*, ...);
int FEPrintf(const char*, FEObject*, const char*, ...);
int FEngSNPrintf(char*, int, const char*, ...);
void FEngSetFont(FEString*, unsigned int);

inline FEObject* FEngResolvePackageObject(const char* name, unsigned int hash)
{
    if (name)
    {
        FEPackage* package = cFEng::Get()->FindPackage(name);
        if (package)
        {
            FEObject* object = package->FindObjectByHash(hash);
            if (object) return object;
        }
    }
    return 0;
}

inline FEImage* FEngResolvePackageImage(const char* package, int hash)
{
    FEObject* object = FEngResolvePackageObject(package, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_Image) return 0;
    return static_cast<FEImage*>(object);
}

inline FEString* FEngResolvePackageString(const char* name, int hash)
{
    FEObject* object = FEngResolvePackageObject(name, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_String) return 0;
    return static_cast<FEString*>(object);
}

inline void FEngAssignTextureHash(FEImage* image, unsigned int hash)
{
    if (image && image->Handle != hash)
    {
        image->Handle = hash;
        image->Flags |= 0x02400000u;
    }
}

inline void FEngAssignTextureHash(const char* package, unsigned int objectHash, unsigned int textureHash)
{
    FEngAssignTextureHash(FEngResolvePackageImage(package, static_cast<int>(objectHash)), textureHash);
}

inline void FEngApplyScript(FEObject* object, unsigned int hash, bool startAtBeginning)
{
    if (object)
    {
        FEScript* script = object->FindScript(hash);
        if (script)
        {
            object->SetScript(script, false);
            if (startAtBeginning) script->CurTime = 0;
        }
    }
}

inline void FEngApplyScript(const char* name, unsigned int objectHash, unsigned int hash, bool startAtBeginning)
{
    FEngApplyScript(FEngResolvePackageObject(name, objectHash), hash, startAtBeginning);
}

inline void FEngAssignStringLanguage(FEString* text, unsigned int hash)
{
    if (text)
    {
        text->SetLabelHash(hash);
        text->Flags = (text->Flags & ~2u) | 0x00400000u;
    }
}


#include "../FEPackageManager.hpp"
#include <cstring>

inline FEPackage* FEngLocatePackage(cFEng* frontend, const char* name)
{
    if (name && std::strlen(name) != 0)
    {
        if (FEPackageData::IsInScreenConstructor())
            return FEPackageManager::Get()->FindPackage(name);
        FEPackage* package = frontend->mFEng->GetPackageList()->FindPackage(name);
        if (package) return package;
        package = frontend->mFEng->FindIdlePackage(name);
        if (package) return package;
    }
    return 0;
}
inline FEObject* FEngLookupObject(const char* name, unsigned int hash)
{
    if (name)
    {
        FEPackage* package = FEngLocatePackage(cFEng::Get(), name);
        if (package)
        {
            FEObject* object = package->FindObjectByHash(hash);
            if (object) return object;
        }
    }
    return 0;
}
inline FEString* FEngLookupString(const char* name, int hash)
{
    FEObject* object = FEngLookupObject(name, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_String) return 0;
    return static_cast<FEString*>(object);
}
inline FEImage* FEngLookupImage(const char* name, int hash)
{
    FEObject* object = FEngLookupObject(name, static_cast<unsigned int>(hash));
    if (!object || object->Type != FE_Image) return 0;
    return static_cast<FEImage*>(object);
}
inline bool FEngPackageIsPushed(cFEng* frontend, const char* name)
{
    if (FEPackageData::IsInScreenConstructor())
        return FEPackageManager::Get()->FindPackage(name) != 0;
    return frontend->mFEng->GetPackageList()->FindPackage(name) != 0;
}
inline void FEngEnqueueMessage(cFEng* frontend, unsigned int message,
                              const char* name, FEObject* target, unsigned int control)
{
    if (name)
    {
        FEPackage* package = FEngLocatePackage(frontend, name);
        if (package) frontend->GetEngine()->QueueMessage(message, 0, package, target, control);
    }
    else
    {
        FEPackageList* list = frontend->GetEngine()->GetPackageList();
        if (list)
            for (FEPackage* package = list->GetFirstPackage(); package; package = package->GetNext())
                frontend->GetEngine()->QueueMessage(message, 0, package, target, 0);
    }
}
inline void FEngEnqueueGameMessage(cFEng* frontend, unsigned int message,
                                  const char* name, unsigned int control)
{
    FEngEnqueueMessage(frontend, message, name, MsgTarget_Game, control);
}
inline void FEngEnqueuePackageMessage(cFEng* frontend, unsigned int message,
                                     const char* name, FEObject* object)
{
    FEngEnqueueMessage(frontend, message, name,
                      object ? object : MsgTarget_PackageAndContents, 0xFF);
}

// PC 00516A30 | PS2 DrawForeground__5cFEng
inline void cFEng::DrawForeground()
{ mFEng->Render(); }

// PC 00516C70 | PS2 QueueGameMessagePkg__5cFEngUiP9FEPackage
inline void cFEng::QueueGameMessagePkg(unsigned int message, FEPackage* package)
{ mFEng->QueueMessage(message, 0, package, MsgTarget_Game, 0); }
