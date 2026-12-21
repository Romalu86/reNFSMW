#include "../database/FEDatabase.hpp"
char* GetTranslatedString(int);
#include <cmath>
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeSpeedometer.hpp"

// PC 0059E7F0 | PS2 __11SpeedometerPQ33UTL3COM6ObjectPCci
Speedometer::Speedometer(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x08000000ULL), ISpeedometer(owner), mSpeed(0.0f) {
    RegisterGroup(FEHashUpper("SpeedometerGroup"));
    mpSpeedDigit1=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("SPEED_DIGIT_1")));
    mpSpeedDigit2=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("SPEED_DIGIT_2")));
    mpSpeedDigit3=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("SPEED_DIGIT_3")));
    SpeedUnits=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("3rdPersonSpeedUnits")));
}


void Speedometer::Update(IPlayer* player )
{
    float speed;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits==1) {
        speed=static_cast<float>(std::fabs(static_cast<long double>(mSpeed))*3.599999904632568359375f);
        FEPrintf(SpeedUnits,GetTranslatedString(static_cast<int>(0x8569A25Fu)));
    } else {
        speed=static_cast<float>(std::fabs(static_cast<long double>(mSpeed))*2.2369899749755859375f);
        FEPrintf(SpeedUnits,GetTranslatedString(static_cast<int>(0x8569AB44u)));
    }
    int digit3=static_cast<int>(static_cast<long long>(static_cast<long double>(speed)*0.00999999977648258209228515625f));
    long double a=static_cast<long double>(speed)-static_cast<long double>(digit3)*100.0f;
    speed=static_cast<float>(a);
    int digit2=static_cast<int>(static_cast<long long>(a*0.100000001490116119384765625f));
    FEPrintf(mpSpeedDigit3,"%d",digit3);
    FEPrintf(mpSpeedDigit2,"%d",digit2);
    int digit1=static_cast<int>(static_cast<long long>(static_cast<long double>(speed)-static_cast<long double>(digit2)*10.0f));
    FEPrintf(mpSpeedDigit1,"%d",digit1);
    if (digit3>0) { FEngSetVisible(mpSpeedDigit3); FEngSetVisible(mpSpeedDigit2); }
    else {
        FEngSetInvisible(mpSpeedDigit3);
        if (digit2>0) FEngSetVisible(mpSpeedDigit2); else FEngSetInvisible(mpSpeedDigit2);
    }
    FEngSetVisible(mpSpeedDigit1);
}
