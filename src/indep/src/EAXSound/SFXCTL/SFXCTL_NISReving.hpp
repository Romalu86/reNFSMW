#pragma once
#include "../AudioMemBase.hpp"
struct EngRevDataPoint {
    float time;
    int RPM, Trq;
};
struct EngRevDataSet {
    EngRevDataSet();
    int NumPoints;
    EngRevDataPoint* DataPoints;
};
class NIS_RevManager : public AudioMemBase {
public:
    NIS_RevManager();
    ~NIS_RevManager() ;
    void OpenNISRevData(unsigned int anim_id);
    void StartNISReving();
    void Start321Reving();
    void CloseNIS();
    void Update(float time);
    void StartRecording(unsigned int animation, float length);
    void RecordData(int rpm, int torque);
    void EndRecording(float time);
    int* pRevData;
    EngRevDataSet m_EngineDataSet[16];
    bool IsInitialized;
    EngRevDataPoint* pBuffer;
    EngRevDataPoint* pCurEntry;
    int RecordingCount;
};
extern NIS_RevManager* g_pNISRevMgr;

inline EngRevDataSet::EngRevDataSet()
{
    NumPoints = 0;
    DataPoints = 0;
}
