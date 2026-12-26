#pragma once

class AnimFileLoadInfo {
public:
    AnimFileLoadInfo();
    unsigned int mAnimFileCount;
    char mAnimFileNameTable[256][64];
};
class AnimSceneLoadInfo {
public:
    AnimSceneLoadInfo() : mAnimSceneHash(0), mSharedFileCount(0),
        mSharedFileStartIndex(0), mSceneFileCount(0), mSceneFileStartIndex(0) {}
    unsigned int mAnimSceneHash;
    unsigned char mSharedFileCount;
    unsigned char mSharedFileStartIndex;
    unsigned char mSceneFileCount;
    unsigned char mSceneFileStartIndex;
};
class AnimDirectory {
public:
    AnimDirectory();
    ~AnimDirectory();
    unsigned int GetFileCount();
    char* GetFileName(unsigned int position) { return mAnimFileLoadInfo.mAnimFileNameTable[position]; }
    unsigned int GetSceneCount() { return mAnimSceneCount; }
    void GetSceneLoadInfo(unsigned int position, AnimSceneLoadInfo& info) { info = mAnimSceneLoadInfo[position]; }
    AnimSceneLoadInfo* GetSceneLoadInfo(int position) { return &mAnimSceneLoadInfo[position]; }
    void GetNameOfSceneNumber(int position, char* buffer)
    {
        AnimSceneLoadInfo info;
        info = mAnimSceneLoadInfo[position];
        char* name = GetFileName(info.mSceneFileStartIndex);
        int index = 0;
        while (name[index] != '_') ++index;
        int start = ++index;
        while (name[index] != '_') ++index;
        int length = index - start;
        while (length-- != 0) *buffer++ = name[start++];
        *buffer = 0;
    }
    void GetNameOfSceneHash(unsigned int hash, char* buffer)
    {
        *buffer = 0;
        for (unsigned int index = 0; index < mAnimSceneCount; ++index) {
            if (hash == mAnimSceneLoadInfo[index].mAnimSceneHash) {
                GetNameOfSceneNumber(index, buffer);
                return;
            }
        }
    }
    void SetFileCount(unsigned int fileCount);
    void SetFileName(unsigned int entryIndex, char* fileName);
    void SetSceneCount(unsigned int sceneCount);
    void SetSceneLoadInfo(unsigned int sceneIndex, const AnimSceneLoadInfo& animSceneLoadInfo);
    void EndianSwap();
private:
    unsigned int mAnimSceneCount;
    AnimSceneLoadInfo mAnimSceneLoadInfo[256];
    AnimFileLoadInfo mAnimFileLoadInfo;
};
extern AnimDirectory* TheAnimDirectory;
