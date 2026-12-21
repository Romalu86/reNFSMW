#pragma once

template<class T, int Capacity>
class UCircularQueue
{
    int Size;
    int Head;
    int Tail;
    int MaxSize;
    T Elements[Capacity];
public:
    UCircularQueue() { Size=0; Head=-1; Tail=0; MaxSize=Capacity; }
    void enqueue(const T& value)
    {
        if (++Head > MaxSize - 1)
            Head = 0;
        if (++Size > MaxSize)
        {
            if (++Tail > MaxSize - 1)
                Tail = 0;
            Size = MaxSize;
        }
        Elements[Head] = value;
    }
    void add_to_head(const T& value);
    void dequeue()
    {
        if (++Tail > MaxSize - 1)
            Tail = 0;
        --Size;
    }
    void remove_from_tail();
    T& tail() { return Elements[Tail]; }
    T& head();
    T& operator[](int index)
    {
        int position = Head - index;
        if (position < 0)
            position += MaxSize;
        return Elements[position];
    }
    void reset() { Size = 0; Head = -1; Tail = 0; }
    int size() const { return Size; }
};


template<class T,int Capacity> inline T& UCircularQueue<T,Capacity>::head() { return Elements[Head]; }
