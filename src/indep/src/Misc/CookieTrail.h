#pragma once

template<class T,int N> class CookieTrail
{
public:
    CookieTrail() : mCount(0),mLast(-1),mCapacity(N) {}
    int Capacity() { return mCapacity; }
    const T& Oldest() const;T& Oldest();
    const T& Newest() const;T& Newest() { return mData[mLast]; }
    const T& NthOldest(int n) const;
    T& NthOldest(int n) { return mData[mCount<mCapacity?n%mCount:(mLast+n+1)%mCapacity]; }
    const T& NthNewest(int index) const;T& NthNewest(int index);
    int Count() const { return mCount; }
    void Clear() { mCount=0;mLast=-1; }
    void AddNew(const T& value)
    { mLast=(mLast+1)%mCapacity;if(mCount<mCapacity)++mCount;mData[mLast]=value; }
private:
    int mCount,mLast;
    const int mCapacity;
    int pad;
    T mData[N];
};

template<class T,int N> const T& CookieTrail<T,N>::Newest() const { return mData[mLast]; }

template<class T,int N> T& CookieTrail<T,N>::Oldest() { return mData[mCount<mCapacity ? 0 : (mLast+1)%mCapacity]; }
