#pragma once
#include "../../../database/VehicleDB.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../../../../bware/inc/bList.hpp"
#include "../../../../../bware/inc/bware.hpp"

// Original header types; complete native sizes12,76 and128 respectively.
class DebugCar : public bTNode<DebugCar>
{
public:
    DebugCar(unsigned int handle) : mHandle(handle) {}
    ~DebugCar();
    unsigned int mHandle;
};

class DebugCarCustomizeScreen : public MenuScreen
{
public:
    class DebugCarOption : public bTNode<DebugCarOption>
    {
    public:
        DebugCarOption(const char* name,int value)
        {
            bStrNCpy(String,name,64);
            Intval=value;
        }
        ~DebugCarOption();
        int GetValue() { return Intval; }
        char* GetString() { return String; }
        char String[64];
        int Intval;
    };
private:
    void LoadCurrentCar();
    void BuildOptionsLists();
    void RebuildPartsList();
    void Redraw();
    void NewPreviewPart();
    void InstallPreviewingPart();
    void DumpPresetRide();
    DebugCarOption* FindElement(bTList<DebugCarOption>& list,int id);
public:
    DebugCarCustomizeScreen(ScreenConstructorData* sd);
    ~DebugCarCustomizeScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    bTList<DebugCar> FilteredCarsList;
    DebugCar* pDebugCar;
    bTList<DebugCarOption> CarTypeNameHashes;
    DebugCarOption* CurrentCarTypeNameHash;
    bTList<DebugCarOption> LookupCarSlotIDs;
    DebugCarOption* CurrentLookupSlotID;
    bTList<DebugCarOption> CarPartNameHashes;
    DebugCarOption* CurrentPartNameHash;
    bTList<DebugCarOption> InstallCarPartIDs;
    DebugCarOption* CurrentInstallPartID;
    bPList<CarPart> InstallableParts;
    bPNode* CurrentInstallablePart;
    FECustomizationRecord* custom;
    bool wasCarCustomized;
    int iFastScroll;
};

// Original header lifetimes01AC7A7C/01AC7A1C. Both types contain only the
// existing nonowning node and scalar/inline-character members.
inline DebugCar::~DebugCar() {}
inline DebugCarCustomizeScreen::DebugCarOption::~DebugCarOption() {}
