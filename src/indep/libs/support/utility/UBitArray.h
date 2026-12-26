#pragma once

namespace UTL { namespace Collections {
template<class T, unsigned int N>
struct BitArray
{
    T Words[(N+sizeof(T)*8-1)/(sizeof(T)*8)];
    BitArray() { Clear(); }
    BitArray(const BitArray& bitArray);
    BitArray& operator=(const BitArray& other);
    void Clear();
    void Clear(unsigned int bitIndex);
    void Set(unsigned int bit)
    {
        Words[bit/(8*sizeof(T))]|=static_cast<T>(1)<<(bit%(8*sizeof(T)));
    }
    bool Test(unsigned int bitIndex) const;
    bool Test() const;
    void Intersect(const BitArray& bitArray);
    void Union(const BitArray& bitArray);
    void Differences(const BitArray& bitArray);
    void Additions(const BitArray& bitArray);
    bool operator==(const BitArray& other) const;
    bool operator!=(const BitArray& other) const;
    BitArray& operator|=(const BitArray& bitArray);
    BitArray operator|(const BitArray& bitArray) const;
    BitArray& operator&=(const BitArray& bitArray);
    BitArray operator&(const BitArray& bitArray) const;
    BitArray& operator^=(const BitArray& bitArray);
    BitArray operator^(const BitArray& bitArray) const;
};
} }

template<class T,unsigned int N>
inline UTL::Collections::BitArray<T,N>::BitArray(const BitArray& other)
{ for(unsigned int i=0;i<sizeof(Words)/sizeof(T);++i)Words[i]=other.Words[i]; }

template<class T,unsigned int N>
inline UTL::Collections::BitArray<T,N>& UTL::Collections::BitArray<T,N>::operator=(const BitArray& other)
{ for(unsigned int i=0;i<sizeof(Words)/sizeof(T);++i)Words[i]=other.Words[i]; return *this; }

template<class T,unsigned int N>
inline void UTL::Collections::BitArray<T,N>::Clear()
{ for(unsigned int i=0;i<sizeof(Words)/sizeof(T);++i)Words[i]=0; }

template<class T,unsigned int N>
inline void UTL::Collections::BitArray<T,N>::Clear(unsigned int index)
{ Words[index/(8*sizeof(T))]&=~(static_cast<T>(1)<<(index%(8*sizeof(T)))); }

template<class T,unsigned int N>
inline bool UTL::Collections::BitArray<T,N>::Test(unsigned int index) const
{ return (Words[index/(8*sizeof(T))]>>(index%(8*sizeof(T))))&static_cast<T>(1); }

template<class T, unsigned int N>
inline bool UTL::Collections::BitArray<T,N>::operator==(const BitArray& other) const
{
    for (unsigned int word = 0; word < sizeof(Words) / sizeof(T); ++word)
        if (Words[word] != other.Words[word])
            return false;
    return true;
}
