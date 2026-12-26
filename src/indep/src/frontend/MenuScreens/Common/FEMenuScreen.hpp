#pragma once
class FEObject;
class FEPackage;
class FEngTextInputObject;
struct LobbyApiMsgT;
enum eMenuSoundTriggers;

class ScreenConstructorData
{
public:
    const char* PackageFilename;
    FEPackage* pPackage;
    int Arg;
};

class MenuScreen
{
public:
    MenuScreen(ScreenConstructorData* data);
    virtual ~MenuScreen();
    int GetActiveButtons();
    virtual void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) = 0;
    virtual eMenuSoundTriggers NotifySoundMessage(unsigned int message, eMenuSoundTriggers maybe);
    void BaseNotify(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2);
    void BaseNotifySound(unsigned int message, FEObject* obj, unsigned int controller_mask, unsigned int pkg_ptr);
    const char* GetPackageName();
    FEPackage* GetPackage();
    void SetAsGarageScreen();
    void FEngBeginTextInput(unsigned int object_hash, unsigned int edit_mode, const char* initial_string, const char* title_string, unsigned int max_text_length);
    const char* FEngGetEditedString();
    bool CheckKeyboard(unsigned int msg);
    void FEngEndTextInput();
    void FEngAbortTextInput();
    static void UpdateStatusIcons(int iconType, bool on);
    void UpdateEAMIcons();
    static void MaybeShutdownVoIPChat();
    void HandleGameSessionJoinDialog(int rc);
    static void ChallengeAcceptGameCB(LobbyApiMsgT* msg, void* context);
protected:
    bool mPlaySound;
    unsigned int mDirectionForNextSound;
    bool bEnableEAMessenger;
    static bool ShowingEAMessenger, EnteringChallenge;
private:
    const char* PackageFilename;
    ScreenConstructorData ConstructData;
    bool IsGarageScreen;
    FEngTextInputObject* TextInputObject;
    unsigned char mStartCapturingFromKeyboard;
    static int gEAMIconState;
};

inline const char* MenuScreen::GetPackageName()
{ return PackageFilename; }

inline eMenuSoundTriggers MenuScreen::NotifySoundMessage(unsigned int message , eMenuSoundTriggers maybe)
{ return maybe; }

inline void MenuScreen::SetAsGarageScreen() { IsGarageScreen=true; }

inline FEPackage* MenuScreen::GetPackage() { return ConstructData.pPackage; }
