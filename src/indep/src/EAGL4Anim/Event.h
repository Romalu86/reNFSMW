#pragma once
namespace EAGL4Anim {
struct Event {
    int eventId;
    float triggerTime;
    float duration;
    float parameter;
};
class CsisData {
public:
    unsigned short GetInterfaceCRC();
    void SetInterfaceCRC(unsigned short crc) { mInterfaceCRC=crc; }
    int GetNumParameters();
    void SetNumParameters(int n) { mNumParams=n; }
    int GetParameter(int distance);
    void SetParams(int* params) { mParams=params; }
    void* mUserData;
private:
    unsigned short mInterfaceCRC;
    int mNumParams;
    int* mParams;
};
}
