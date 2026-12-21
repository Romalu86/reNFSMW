class ByteCounter {
    int m_lengthOfSecond,m_time,m_bytes,m_bps;
    void RollCounter(int);
public:
    explicit ByteCounter(int);
    ~ByteCounter();
    void Increment(int,int);
    int GetBytesPerSecond(int);
};


ByteCounter::ByteCounter(int LengthOfSecond)
{
    m_lengthOfSecond=LengthOfSecond;
    m_time=0;
    m_bytes=0;
    m_bps=0;
}


void ByteCounter::RollCounter(int delta)
{
    const int periods=delta/m_lengthOfSecond;
    m_time+=m_lengthOfSecond*periods;
    if(periods==1) { m_bps=m_bytes; m_bytes=0; }
    else { m_bytes=0; m_bps=0; }
}


void ByteCounter::Increment(int now,int bytes)
{
    int delta=now-m_time;
    if(delta>=m_lengthOfSecond) {
        delta/=m_lengthOfSecond;
        m_time+=m_lengthOfSecond*delta;
        if(delta==1) m_bps=m_bytes;
        else m_bps=0;
        m_bytes=0;
    }
    m_bytes+=bytes;
}


int ByteCounter::GetBytesPerSecond(int now)
{
    int delta=now-m_time;
    if(delta>=m_lengthOfSecond) {
        delta/=m_lengthOfSecond;
        m_time+=m_lengthOfSecond*delta;
        if(delta==1) m_bps=m_bytes;
        else m_bps=0;
        m_bytes=0;
    }
    return m_bps;
}
