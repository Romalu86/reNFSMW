#pragma once
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../feng/FEngine.h"
#include "../../feng/FEString.h"
#include "../../feng/FEImage.h"

class cFEng
{
public:
    static void Init();
    static void Destroy();
    static cFEng* Get() { return mInstance; }
    void QueuePackagePush(const char* pPackageName, int pArg, unsigned int ControlMask, bool pSuppressSimPause);
    void QueuePackagePop(int numPackagesToPop);
    void QueuePackageSwitch(const char* pPackageName, int pArg, unsigned int ControlMask, bool pSuppressSimPause);
    void PushNoControlPackage(const char* pPackageName, FE_PACKAGE_PRIORITY pPriority);
    void PopNoControlPackage(const char* pPackageName);
    void PushErrorPackage(const char* pPackageName, int pArg, unsigned int ControlMask);
    void PopErrorPackage();
    void PopErrorPackage(int port);
    FEPackage* FindPackageWithControl();
    FEPackage* FindPackageAtBase();
    FEPackage* FindPackageActive(const char* pPackageName);
    FEPackage* FindPackageIdle(const char* pPackageName);
    FEPackage* FindPackage(const char* pPackageName);
    bool IsPackagePushed(const char* pPackageName);
    bool IsPackageInControl(const char* pPackageName);
    void PrintLoadedPackages();
    void UnloadPackage(FEPackage* pPackagePtr) { mFEng->UnloadPackage(pPackagePtr); }
    void QueuePackageMessage(unsigned int pMessage, const char* pPackageName, FEObject* object);
    void QueueGameMessage(unsigned int pMessage, const char* pPackageName, unsigned int controlMask);
    void SendGameNotification(unsigned int message, const char* name, unsigned int control)
    { QueueMessage(message, name, MsgTarget_Game, control); }
    void SendPackageNotification(unsigned int message, const char* name, FEObject* object)
    { QueueMessage(message, name, object ? object : MsgTarget_PackageAndContents, FE_MSG_ALL_PLAYERS); }
    void QueueSoundMessage(unsigned int pMessage, const char* pPackageName);
    void QueueGameMessagePkg(unsigned int message, FEPackage* package);
    void Service();
    void ServiceFengOnly();
    void DrawForeground();
    bool RecordPackageMarker(const char* pkg_name);
    int GetNumPackageMarkers();
    const char* RecallPackageMarker();
    const char* PeekPackageMarker();
    void MakeLoadedPackagesDirty();
    void EnablePackageControl(FEPackage* pkg, bool bProcess);
    bool IsErrorState() { return mFEng ? mFEng->IsErrorScreenMode() : false; }
    FEngine* GetEngine();
private:
    friend class WorldMap;
    friend FEPackage* FEngLocatePackage(cFEng* engine, const char* packageName);
    friend bool FEngPackageIsPushed(cFEng* engine, const char* packageName);
    friend class UICreateUserCountry;
    friend void ExitOnlineMode(const char* currentPackageName);
    friend class UIOnlineEA_Messenger;
    friend class UIOLGameRoom;
    void QueueChildPackagePops(const char* name);
    cFEng();
    ~cFEng();
    void QueueMessage(unsigned int pMessage, const char* pPackageName, FEObject* target, unsigned int controlMask);
    void PauseAllSystems();
    void ResumeAllSystems(bool flushActions);
    static cFEng* mInstance;
    FEngine* mFEng;
    bool bWasPaused;
};

inline FEngine* cFEng::GetEngine() { return mFEng; }

class FEString;
FEString* FEngFindString(const char* pkg_name, int name_hash);
void FEngSetLanguageHash(FEString* text, unsigned int hash);
void FEngSetLanguageHash(const char* pkg_name, unsigned int obj_hash, unsigned int language);
void FESetString(FEString* text, const short* wideText);
int FEPrintf(FEString* text, const char* fmt, ...);
int FEPrintf(const char* name, int objectHash, const char* format, ...);
int FEPrintf(const char* name, FEObject* object, const char* format, ...);
int FEngSNPrintf(char* buffer, int buf_size, const char* fmt, ...);
void FEngSetFont(FEString* text, unsigned int font_hash);

inline FEObject* FEngResolvePackageObject(const char* name, unsigned int hash)
{
    if (name)
    {
        FEPackage* package = cFEng::Get()->FindPackage(name);
        if (package)
        {
            FEObject* feObject = package->FindObjectByHash(hash);
            if (feObject) return feObject;
        }
    }
    return 0;
}

inline FEImage* FEngResolvePackageImage(const char* package, int hash)
{
    FEObject* feObject = FEngResolvePackageObject(package, static_cast<unsigned int>(hash));
    if (!feObject || feObject->Type != FE_Image) return 0;
    return static_cast<FEImage*>(feObject);
}

inline FEString* FEngResolvePackageString(const char* name, int hash)
{
    FEObject* feObject = FEngResolvePackageObject(name, static_cast<unsigned int>(hash));
    if (!feObject || feObject->Type != FE_String) return 0;
    return static_cast<FEString*>(feObject);
}

inline void FEngAssignTextureHash(FEImage* image, unsigned int hash)
{
    if (image && image->Handle != hash)
    {
        image->Handle = hash;
        image->Flags |= FE_DIRTY_AND_CODE;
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
        text->Flags = (text->Flags & ~2u) | FF_DIRTY_CODE;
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
            FEObject* feObject = package->FindObjectByHash(hash);
            if (feObject) return feObject;
        }
    }
    return 0;
}
inline FEString* FEngLookupString(const char* name, int hash)
{
    FEObject* feObject = FEngLookupObject(name, static_cast<unsigned int>(hash));
    if (!feObject || feObject->Type != FE_String) return 0;
    return static_cast<FEString*>(feObject);
}
inline FEImage* FEngLookupImage(const char* name, int hash)
{
    FEObject* feObject = FEngLookupObject(name, static_cast<unsigned int>(hash));
    if (!feObject || feObject->Type != FE_Image) return 0;
    return static_cast<FEImage*>(feObject);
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
                      object ? object : MsgTarget_PackageAndContents, FE_MSG_ALL_PLAYERS);
}

inline void cFEng::DrawForeground()
{ mFEng->Render(); }

inline void cFEng::QueueGameMessagePkg(unsigned int message, FEPackage* package)
{ mFEng->QueueMessage(message, 0, package, MsgTarget_Game, 0); }
