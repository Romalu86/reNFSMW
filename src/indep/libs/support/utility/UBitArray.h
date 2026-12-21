#pragma once

namespace UTL { namespace Collections {
template<class T, unsigned int N>
struct BitArray
{
    T Words[(N+sizeof(T)*8-1)/(sizeof(T)*8)];
    BitArray() { Clear(); }
    BitArray(const BitArray&);
    BitArray& operator=(const BitArray&);
    void Clear();
    void Clear(unsigned int);
    void Set(unsigned int bit)
    {
        Words[bit/(8*sizeof(T))]|=static_cast<T>(1)<<(bit%(8*sizeof(T)));
    }
    bool Test(unsigned int) const;
    bool Test() const;
    void Intersect(const BitArray&);
    void Union(const BitArray&);
    void Differences(const BitArray&);
    void Additions(const BitArray&);
    bool operator==(const BitArray&) const;
    bool operator!=(const BitArray&) const;
    BitArray& operator|=(const BitArray&);
    BitArray operator|(const BitArray&) const;
    BitArray& operator&=(const BitArray&);
    BitArray operator&(const BitArray&) const;
    BitArray& operator^=(const BitArray&);
    BitArray operator^(const BitArray&) const;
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
