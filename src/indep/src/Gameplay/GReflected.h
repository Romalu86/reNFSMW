#pragma once

// Original key type; native inline consumers identify this original header.
class GRuntimeInstance;

class GCollectionKey
{
public:
    GCollectionKey(unsigned int key);
    GCollectionKey(GRuntimeInstance* instance);
    unsigned int GetCollectionKey() const;
    GRuntimeInstance* GetInstance() const;
    operator unsigned int();
    operator GRuntimeInstance*() const;
private:
    unsigned int mCollectionKey;
};

inline GCollectionKey::operator unsigned int()
{
    return mCollectionKey;
}

inline unsigned int GCollectionKey::GetCollectionKey() const
{
    return mCollectionKey;
}
