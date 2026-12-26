#pragma once
namespace EAGL4Anim {
struct CsisEvent { unsigned short mGlobalIndex; unsigned short mLocalIndex; float triggerTime; };
struct CsisMetaData { int mEventId; unsigned short mNumParams; unsigned short mInterfaceCRC; int mParamIdx; };
struct CsisDictionary {
    static const char* Name;
    int GetNumCsisMetaData() const;
    void SetNumCsisMetaData(int numCsisMetaData);
    int GetEventId(unsigned short index) const { return mMetaData[index].mEventId; }
    void SetEventIdByIndex(unsigned short index,int eventId);
    int GetEventNumParams(unsigned short index) const { return mMetaData[index].mNumParams; }
    unsigned short GetEventInterfaceCRC(unsigned short index) const { return mMetaData[index].mInterfaceCRC; }
    int GetEventParamStartValue(unsigned short index,unsigned short paramIndex) const { return mParamStartValue[mMetaData[index].mParamIdx+paramIndex]; }
    int GetEventParamNumBits(unsigned short index,unsigned short paramIndex) const { return mParamNumBits[mMetaData[index].mParamIdx+paramIndex]; }
    static int ComputeSize(int eventCount,int parameterCount);
    int mNumCsis;
    int* mParamStartValue;
    unsigned char* mParamNumBits;
    CsisMetaData mMetaData[1];
};
}
