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

// Original named fields form the PC 0x2C layout, including compiler-leading
// virtual pointer and byte-sized bool members. Native lifecycle is recovered.
class MenuScreen
{
public:
    MenuScreen(ScreenConstructorData* data);
    virtual ~MenuScreen();
    int GetActiveButtons();
    virtual void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) = 0;
    virtual eMenuSoundTriggers NotifySoundMessage(unsigned int message, eMenuSoundTriggers maybe);
    void BaseNotify(unsigned int, FEObject*, unsigned int, unsigned int);
    void BaseNotifySound(unsigned int, FEObject*, unsigned int, unsigned int);
    const char* GetPackageName();
    FEPackage* GetPackage();
    void SetAsGarageScreen();
    void FEngBeginTextInput(unsigned int, unsigned int, const char*, const char*, unsigned int);
    const char* FEngGetEditedString();
    bool CheckKeyboard(unsigned int);
    void FEngEndTextInput();
    void FEngAbortTextInput();
    static void UpdateStatusIcons(int iconType, bool on);
    void UpdateEAMIcons();
    static void MaybeShutdownVoIPChat();
    void HandleGameSessionJoinDialog(int);
    static void ChallengeAcceptGameCB(LobbyApiMsgT*, void*);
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

// PC 005759B0 | PS2 GetPackageName__10MenuScreen
inline const char* MenuScreen::GetPackageName()
{ return PackageFilename; }

// PC 0050DE70 | PS2 NotifySoundMessage__10MenuScreenUi18eMenuSoundTriggers
inline eMenuSoundTriggers MenuScreen::NotifySoundMessage(unsigned int message , eMenuSoundTriggers maybe)
{ return maybe; }


inline void MenuScreen::SetAsGarageScreen() { IsGarageScreen=true; }


inline FEPackage* MenuScreen::GetPackage() { return ConstructData.pPackage; }
