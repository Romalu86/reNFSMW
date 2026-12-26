#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../quickrace/uiQRCarSelect.hpp"
#include "../quickrace/uiQRTrackSelect.hpp"

namespace GRace { enum Type; }

class OL_GameRoomCarSelect : public MenuScreen
{
public:
    OL_GameRoomCarSelect(ScreenConstructorData* sd);
    ~OL_GameRoomCarSelect() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    void BuildCarList();
    void BuildBonusCarListPC();
    void HandleMouseObjectPC(FEObject* object);
    void ClearCarList();
    void Setup();
    void UpdateCarChoiceDisplay();
    void UpdateCarListName();
    void EditOption(int direction);
    void BuildRideAndUpdate();
    void InitStatsSliders();
    void UpdateSliders();
    void FilterNext();
    void FilterPrev();
    bool LookupCurrentList(int m_currentCarHandle);

    bTList<SelectableCar> CarsList;
    SelectableCar* pCurrentNode;
    unsigned int pCurrentCarHandle,m_currentCarHandle;
    FEPlayerCarDB* m_stable;
    Scrollerina m_optionList;
    unsigned int m_filter;
    int m_index,m_total;
    TwoStageSlider AccelerationSlider,TopSpeedSlider,HandlingSlider;
};

class SelectableMode : public bTNode<SelectableMode>
{
public:
    SelectableMode(GRace::Type valueType);
    virtual ~SelectableMode();
    GRace::Type m_type;
    unsigned int m_textHash,m_textureHash;
};

inline SelectableMode::SelectableMode(GRace::Type valueType) : m_type(valueType) {}
inline SelectableMode::~SelectableMode() {}

class EditGameDetails : public MenuScreen
{
public:
    EditGameDetails(ScreenConstructorData* sd);
    ~EditGameDetails() ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
private:
    void Setup();
    void SetGameMode();
    void UpdateEditPosition();
    void ChangeSelectedItem(int direction);
    void FixUpOptionsForModeSwitch();
    void UpdateTrackDisplay();
    int HandleMouseOptionPC(unsigned int nameHash);
    Scrollerina m_optionList;
    bTList<SelectableMode> m_modelist;
    bTList<SelectableTrack> m_CircuitTracks,m_SprintTracks,m_DragTracks;
    SelectableMode* m_currentModePtr;
    SelectableTrack *m_currentCircuitTrack, *m_currentSprintTrack, *m_currentDragTrack;
    SelectableTrack* m_currentSelectableTrack;
    int mTempNumLaps, mTempMinPlayers;
    bool mTempUseNOS, mTempPerformanceMatching, mTempCollisionDetection;
};
