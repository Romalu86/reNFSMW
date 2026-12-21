#include "NetworkSecureStreams.hpp"

namespace NetworkSecureStreams {
typedef unsigned char Octet;

enum State {
    Idle, Resolving, OpenSocket, Connecting,
    ClientHello=10, ServerHello, ClientMasterKey, ServerVerify, ClientFinished,
    ServerFinished, Protected, Plain=20,
    LookupError=4097, ConnectError, CertificateError
};

struct Certificate {
    int version;
    char issuer[6][32],subject[6][32],validFrom[32],validThrough[32];
    int serialSize;
    Octet serial[32];
    int algorithm,signatureSize;
    Octet signature[128];
    int keyType;
    char keyParameters[64];
    int encodedSize;
    Octet encodedKey[256];
    int modulusSize;
    Octet modulus[132];
    int exponentSize;
    Octet exponent[132];
};
static_assert(sizeof(Certificate)==1224,"Network record layout");
struct Session {
    int sent,sendEnd;
    Octet output[16384];
    unsigned sendSequence;
    int received,expected,readOffset;
    Octet input[16384];
    unsigned receiveSequence;
    Octet* payload;
    Octet cipher[3];
    int masterSize;
    Octet master[128];
    int readSize;
    Octet readKey[128];
    int writeSize;
    Octet writeKey[128];
    int blockSize,challengeSize;
    Octet challenge[24];
    int connectionSize;
    Octet connection[32];
    Certificate server;
    AriesArc4State reader,writer;
};
struct Stream {
    NetworkSockets::Socket* socket;
    HostentT* lookup;
    char host[256];
    sockaddr_in peer;
    State state;
    int closed;
    Session* session;
};
static_assert(sizeof(Session)==35008 && offsetof(Session,reader)==34492,"Network record layout");
static_assert(sizeof(Stream)==292 && offsetof(Stream,state)==280,"Network record layout");

namespace {
struct Authority {
    const char* name[6];
    int size;
    Octet modulus[128],exponent[4];
};
const Authority authorities[]={
    {{"US","California","Redwood City","Electronic Arts, Inc.","Online Technology Group","OTG3 Certificate Authority"},128, {
        0x92,0x75,0xa1,0x5b,0x08,0x02,0x40,0xb8,0x9b,0x40,0x2f,0xd5,0x9c,0x71,0xc4,0x51,
        0x58,0x71,0xd8,0xf0,0x2d,0x93,0x7f,0xd3,0x0c,0x8b,0x1c,0x7d,0xf9,0x2a,0x04,0x86,
        0xf1,0x90,0xd1,0x31,0x0a,0xcb,0xd8,0xd4,0x14,0x12,0x90,0x3b,0x35,0x6a,0x06,0x51,
        0x49,0x4c,0xc5,0x75,0xee,0x0a,0x46,0x29,0x80,0xf0,0xd5,0x3a,0x51,0xba,0x5d,0x6a,
        0x19,0x37,0x33,0x43,0x68,0x25,0x2d,0xfe,0xdf,0x95,0x26,0x36,0x7c,0x43,0x64,0xf1,
        0x56,0x17,0x0e,0xf1,0x67,0xd5,0x69,0x54,0x20,0xfb,0x3a,0x55,0x93,0x5d,0xd4,0x97,
        0xbc,0x3a,0xd5,0x8f,0xd2,0x44,0xc5,0x9a,0xff,0xcd,0x0c,0x31,0xdb,0x9d,0x94,0x7c,
        0xa6,0x66,0x66,0xfb,0x4b,0xa7,0x5e,0xf8,0x64,0x4e,0x28,0xb1,0xa6,0xb8,0x73,0x95,
    }, {0,0,0,3}},
    {{"US","","","RSA Data Security, Inc.","Secure Server Certification Authority",""},125, {
        0x92,0xce,0x7a,0xc1,0xae,0x83,0x3e,0x5a,0xaa,0x89,0x83,0x57,0xac,0x25,0x01,0x76,
        0x0c,0xad,0xae,0x8e,0x2c,0x37,0xce,0xeb,0x35,0x78,0x64,0x54,0x03,0xe5,0x84,0x40,
        0x51,0xc9,0xbf,0x8f,0x08,0xe2,0x8a,0x82,0x08,0xd2,0x16,0x86,0x37,0x55,0xe9,0xb1,
        0x21,0x02,0xad,0x76,0x68,0x81,0x9a,0x05,0xa2,0x4b,0xc9,0x4b,0x25,0x66,0x22,0x56,
        0x6c,0x88,0x07,0x8f,0xf7,0x81,0x59,0x6d,0x84,0x07,0x65,0x70,0x13,0x71,0x76,0x3e,
        0x9b,0x77,0x4c,0xe3,0x50,0x89,0x56,0x98,0x48,0xb9,0x1d,0xa7,0x29,0x1a,0x13,0x2e,
        0x4a,0x11,0x59,0x9c,0x1e,0x15,0xd5,0x49,0x54,0x2c,0x73,0x3a,0x69,0x82,0xb1,0x97,
        0x39,0x9c,0x6d,0x70,0x67,0x48,0xe5,0xdd,0x2d,0xd6,0xc8,0x1e,0x7b,
    }, {0,1,0,1}},
    {{"US","California","Redwood City","Electronic Arts, Inc.","Online Technology Group","OTG Certificate Authority"},128, {
        0x9f,0x50,0x24,0x61,0xed,0xbb,0xc5,0x6a,0x2d,0x17,0x67,0x34,0x6c,0x9b,0x59,0xa1,
        0x2a,0x24,0xb4,0x71,0x58,0x54,0xc0,0x30,0x57,0x9d,0x05,0x78,0x14,0x83,0x3b,0xa8,
        0x9c,0x6c,0x7a,0x06,0x31,0x79,0x3e,0xd4,0x9f,0xac,0x77,0x0e,0x6a,0x43,0x98,0x66,
        0x75,0xdb,0x75,0xe4,0x49,0x86,0x3e,0xb1,0x62,0x53,0x52,0xe7,0xd4,0xaa,0x8c,0x8d,
        0x66,0x76,0xb9,0x0b,0x1b,0x20,0x11,0x33,0x04,0x4b,0xd0,0xff,0xf0,0x62,0x4b,0x50,
        0x4d,0x3e,0xb6,0x17,0x49,0x7c,0xd8,0xf3,0x9f,0x3d,0x95,0x30,0xdd,0x6d,0x77,0xb0,
        0x2d,0x37,0xf4,0xe4,0xfd,0xcd,0x5b,0x76,0x94,0xf5,0x04,0xf7,0x86,0x2f,0xbb,0x03,
        0x7c,0xcc,0x2a,0x09,0xce,0x23,0xa7,0x3f,0x97,0x00,0x55,0xd5,0xa0,0x1e,0xc5,0xc5,
    }, {0,1,0,1}},
};

int ReadShort(const Octet* p) { return p[0]*256+p[1]; }
void PutShort(Octet* p,int value)
{
    p[0]=static_cast<Octet>(value>>8);
    p[1]=static_cast<Octet>(value);
}

struct Element {
    const Octet* data;
    int length;
    int tag;
    bool Next(Element& item,int kind=-1)
    {
        if(length<2 || (kind>=0 && data[0]!=kind)) return false;
        const int type=*data++;
        int bytes=*data++;
        length-=2;
        if(bytes&128) {
            int count=bytes&127;
            if(!count || count>3 || length<count) return false;
            length-=count;
            bytes=0;
            while(count--) bytes=bytes*256+*data++;
        }
        if(bytes>length) return false;
        const Element next={data,bytes,type};
        item=next;
        length-=bytes;
        data+=bytes;
        return true;
    }
    void Copy(char (&s)[32]) const
    {
        const int n=length<32?length:31;
        std::memcpy(s,data,n);
        s[n]=0;
    }
    int Identifier() const
    {
        if(length>=3 && data[0]==85 && data[1]==4) {
            switch(data[2]) {
            case 6: return 1;
            case 8: return 2;
            case 7: return 3;
            case 10:return 4;
            case 11:return 5;
            case 3: return 6;
            default:return 0;
            }
        }
        static const Octet rsa[]={42,134,72,134,247,13,1,1};
        if(length>=9 && !std::memcmp(data,rsa,8)) {
            switch(data[8]) {
            case 1:return 7;
            case 4:return 8;
            case 5:return 9;
            default:break;
            }
        }
        return 0;
    }
    int Algorithm()
    {
        Element oid={};
        return Next(oid,6)?oid.Identifier():0;
    }
    bool Integer(Octet* dest,int& size,int minimum)
    {
        Element n={};
        if(!Next(n,2) || n.length<minimum || n.length>129) return false;
        int skip=n.data[0]==0;
        size=n.length-skip;
        std::memcpy(dest,n.data+skip,size);
        return true;
    }
    bool Name(char (&name)[6][32])
    {
        Element set={},pair={},oid={},value={};
        while(length) {
            if(!Next(set,49)) return false;
            while(set.length) {
                if(!set.Next(pair,48) || !pair.Next(oid,6) || !pair.Next(value)) return false;
                const int id=oid.Identifier();
                if(id>=1 && id<=6 && (value.tag==19 || value.tag==20)) value.Copy(name[id-1]);
            }
        }
        return true;
    }
};

unsigned Rotate(unsigned n,int bits) { return (n<<bits)|(n>>(32-bits)); }
void CertificateSha1(const Octet* data,int size,Octet* hash)
{
    unsigned h[]={0x67452301,0xefcdab89,0x98badcfe,0x10325476,0xc3d2e1f0};
    const int total=(size+72)&~63;
    for(int block=0;block<total;block+=64) {
        unsigned w[80]={};
        for(int j=0;j<64;++j) {
            int at=block+j;
            unsigned v=at<size?data[at]:(at==size?128u:0u);
            w[j/4]|=v<<(24-8*(j%4));
        }
        if(block+64==total) w[15]=static_cast<unsigned>(size)*8;
        for(int i=16;i<80;++i) w[i]=Rotate(w[i-3]^w[i-8]^w[i-14]^w[i-16],1);
        unsigned a=h[0],b=h[1],c=h[2],d=h[3],e=h[4];
        for(int i=0;i<80;++i) {
            unsigned f=i<20?((b&c)|(~b&d))+0x5a827999u:
                       i<40?(b^c^d)+0x6ed9eba1u:
                       i<60?((b&c)|(b&d)|(c&d))+0x8f1bbcdcu:(b^c^d)+0xca62c1d6u;
            unsigned t=Rotate(a,5)+f+e+w[i];
            e=d; d=c; c=Rotate(b,30); b=a; a=t;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;
    }
    for(int i=0;i<5;++i) WriteAriesInteger(hash+4*i,h[i]);
}

// Big-endian integers with the same width as the public key.
void AddMod(Octet* a,const Octet* b,const Octet* modulus,int n)
{
    if(n<1 || n>128) return;
    int carry=0;
    for(int i=n-1;i>=0;--i) {
        carry+=a[i]+b[i];
        a[i]=static_cast<Octet>(carry);
        carry>>=8;
    }
    if(carry || std::memcmp(a,modulus,n)>=0) {
        int borrow=0;
        for(int i=n-1;i>=0;--i) {
            const int difference=a[i]-modulus[i]-borrow;
            a[i]=static_cast<Octet>(difference);
            borrow=difference<0;
        }
    }
}
void MultiplyMod(Octet* value,const Octet* factor,const Octet* modulus,int width)
{
    Octet product[132]={};
    for(int i=0;i<width;++i)
        for(int bit=128;bit;bit>>=1) {
            AddMod(product,product,modulus,width);
            if(factor[i]&bit) AddMod(product,value,modulus,width);
        }
    std::memcpy(value,product,width);
}
bool PublicKey(const Octet* modulus,int width,const Octet* exponent,int count,const Octet* value,Octet* result)
{
    if(width<1 || width>128 || count<1 || !modulus[0] || std::memcmp(value,modulus,width)>=0) return false;
    std::memset(result,0,width);
    result[width-1]=1;
    for(int i=0;i<count;++i)
        for(int bit=128;bit;bit>>=1) {
            MultiplyMod(result,result,modulus,width);
            if(exponent[i]&bit) MultiplyMod(result,value,modulus,width);
        }
    return true;
}

bool VerifyCertificate(Certificate& cert,const char* host,const Octet* bytes,int size)
{
    cert=Certificate();
    Element der={bytes,size,0},outer={},body={},serial={},type={},name={},dates={},dt={},key={},bits={},rsa={},signature={};
    if(!der.Next(outer,48)) return false;
    const Octet* signedData=outer.data;
    if(!outer.Next(body,48)) return false;
    const int signedSize=static_cast<int>(outer.data-signedData);
    if(!body.Next(serial)) return false;
    if(serial.tag!=2 && !body.Next(serial,2)) return false;
    if(serial.length>32) return false;
    cert.serialSize=serial.length;
    std::memcpy(cert.serial,serial.data,serial.length);
    if(!body.Next(type,48) || !type.Algorithm() || !body.Next(name,48) || !name.Name(cert.issuer)) return false;
    if(!body.Next(dates,48) || !dates.Next(dt,23)) return false;
    dt.Copy(cert.validFrom);
    if(!dates.Next(dt,23)) return false;
    dt.Copy(cert.validThrough);
    if(!body.Next(name,48) || !name.Name(cert.subject) || !body.Next(key,48) || !key.Next(type,48)) return false;
    cert.keyType=type.Algorithm();
    if(cert.keyType!=7 || !key.Next(bits,3) || bits.length<1 || bits.length>256) return false;
    cert.encodedSize=bits.length-1;
    std::memcpy(cert.encodedKey,bits.data+1,cert.encodedSize);
    const Element encoded={cert.encodedKey,cert.encodedSize,0};
    bits=encoded;
    if(!bits.Next(rsa,48) || !rsa.Integer(cert.modulus,cert.modulusSize,4) ||
       !rsa.Integer(cert.exponent,cert.exponentSize,1) || !outer.Next(type,48)) return false;
    cert.algorithm=type.Algorithm();
    if(!outer.Next(signature,3) || signature.length<1 || signature.length>129) return false;
    cert.signatureSize=signature.length-1;
    std::memcpy(cert.signature,signature.data+1,cert.signatureSize);
    if(std::strcmp(host,cert.subject[5])) return false;
    for(unsigned int index=0;index<sizeof(authorities)/sizeof(authorities[0]);++index) {
        const Authority& root=authorities[index];
        bool matched=true;
        for(int i=0;i<6;++i) if(i!=4 && std::strcmp(root.name[i],cert.issuer[i])) matched=false;
        if(!matched) continue;
        if(cert.signatureSize!=root.size) return false;
        Octet digest[20],actual[128];
        if(!PublicKey(root.modulus,root.size,root.exponent,4,cert.signature,actual)) return false;
        if(cert.algorithm==8) {
            MD5 md5;
            md5.Update(signedData,signedSize);
            std::memcpy(digest,md5.GetRaw(),16);
        } else if(cert.algorithm==9) CertificateSha1(signedData,signedSize,digest);
        else return false;
        const int length=cert.algorithm==8?16:20;
        return std::memcmp(actual+root.size-length,digest,length)==0;
    }
    return false;
}

void MixSessionSeed(Session& s,bool generate)
{
    static unsigned entropy[4];
    if(!entropy[0]) entropy[0]=GetTickCount();
    entropy[1]+=GetTickCount();
    ++entropy[2];
    LARGE_INTEGER counter={};
    QueryPerformanceCounter(&counter);
    entropy[3]+=counter.LowPart;
    if(generate) {
        InitializeAriesArc4(s.reader,reinterpret_cast<const Octet*>(entropy),sizeof(entropy),3);
        ApplyAriesArc4(s.reader,s.master,s.masterSize);
    }
}

int ResetStream(Stream* stream,int secure)
{
    if(stream->socket) {
        NetworkSockets::Close(stream->socket);
        stream->socket=0;
    }
    if(stream->lookup) {
        stream->lookup->Free(stream->lookup);
        stream->lookup=0;
    }
    stream->state=Idle;
    stream->closed=1;
    if(!secure && stream->session) {
        stream->session->~Session();
        NetFree(stream->session);
        stream->session=0;
    }
    if(secure && !stream->session) {
        void* storage=NetAlloc(sizeof(Session));
        if(!storage) return -8;
        stream->session=::new(storage) Session;
        std::memset(stream->session,0,sizeof(*stream->session));
        MixSessionSeed(*stream->session,false);
    }
    if(Session* s=stream->session) {
        s->challengeSize=16;
        for(int i=0;i<s->challengeSize;++i) s->challenge[i]=static_cast<Octet>('0'+i);
        s->sent=s->sendEnd=s->received=s->expected=0;
        s->sendSequence=s->receiveSequence=0;
        s->payload=0;
        s->masterSize=s->readSize=s->writeSize=0;
    }
    return 0;
}

void PacketDigest(const Octet* key,int keyLength,const Octet* data,int size,unsigned sequence,Octet* output)
{
    Octet serial[4];
    WriteAriesInteger(serial,sequence);
    MD5 md;
    md.Update(key,keyLength);
    md.Update(data,size);
    md.Update(serial,4);
    std::memcpy(output,md.GetRaw(),16);
}
int QueueRecord(Session& s,const void* data,int size)
{
    if(size<1 || size>16000) return -1;
    Octet* body=s.output+4;
    const int extra=s.writeSize?16:0;
    std::memcpy(body+extra,data,size);
    const int pad=s.blockSize?(s.blockSize-size%s.blockSize)%s.blockSize:0;
    if(pad<0 || size+pad+extra+4>static_cast<int>(sizeof(s.output))) return -1;
    std::memset(body+extra+size,0,pad);
    const int n=extra+size+pad;
    if(s.writeSize) {
        PacketDigest(s.writeKey,s.writeSize,body+extra,size+pad,s.sendSequence,body);
        ApplyAriesArc4(s.writer,body,n);
    }
    s.sent=pad?1:2;
    PutShort(s.output+s.sent,n|(pad?0:32768));
    if(pad) s.output[3]=static_cast<Octet>(pad);
    s.sendEnd=4+n;
    ++s.sendSequence;
    return 0;
}
Octet* DecodeRecord(Session& s)
{
    const int header=(s.input[0]&128)?2:3;
    Octet* p=s.input+header;
    int size=s.expected-header;
    if(s.readSize) {
        if(size<16) return 0;
        ApplyAriesArc4(s.reader,p,size);
        Octet digest[16];
        PacketDigest(s.readKey,s.readSize,p+16,size-16,s.receiveSequence,digest);
        if(std::memcmp(digest,p,16)) return 0;
        p+=16;
        size-=16;
    }
    ++s.receiveSequence;
    s.received=s.expected=size;
    return p;
}
void DeriveKey(Session& s,int direction,Octet* bytes,AriesArc4State& cipher)
{
    const Octet digit=static_cast<Octet>('0'+direction);
    MD5 md;
    md.Update(s.master,s.masterSize);
    md.Update(&digit,1);
    md.Update(s.challenge,s.challengeSize);
    md.Update(s.connection,s.connectionSize);
    std::memcpy(bytes,md.GetRaw(),16);
    InitializeAriesArc4(cipher,bytes,16,1);
}
bool SendMaster(Session& s)
{
    s.masterSize=s.cipher[2]>>3;
    Certificate& cert=s.server;
    const int width=cert.modulusSize;
    if(!s.masterSize || width>128 || width<s.masterSize+3) return false;
    MixSessionSeed(s,true);
    s.readSize=16;
    DeriveKey(s,0,s.readKey,s.reader);
    Octet plain[128],message[138]={2};
    unsigned seed=GetTickCount();
    for(int i=0;i<width;++i) plain[i]=static_cast<Octet>((seed>>(i&31))&1);
    for(int i=0;i<width;++i) {
        do {
            seed=(seed+1)*69069u;
            plain[i]^=static_cast<Octet>(seed);
        } while(!plain[i]);
    }
    plain[0]=0;
    plain[1]=2;
    plain[width-s.masterSize-1]=0;
    std::memcpy(plain+width-s.masterSize,s.master,s.masterSize);
    std::memcpy(message+1,s.cipher,3);
    PutShort(message+6,width);
    if(!PublicKey(cert.modulus,width,cert.exponent,cert.exponentSize,plain,message+10)) return false;
    return QueueRecord(s,message,10+width)==0;
}
bool ServerParameters(Stream* stream)
{
    Session& s=*stream->session;
    const Octet* reply=DecodeRecord(s);
    if(!reply || s.expected<11) return false;
    const int bytes=ReadShort(reply+5),suites=ReadShort(reply+7),id=ReadShort(reply+9);
    if(suites<3 || id>32 || 11+bytes+suites+id>s.expected) return false;
    if(!VerifyCertificate(s.server,stream->host,reply+11,bytes)) return false;
    std::memcpy(s.cipher,reply+11+bytes,3);
    s.connectionSize=id;
    std::memcpy(s.connection,reply+11+bytes+suites,id);
    s.expected=s.received=0;
    return true;
}
void Transfer(Stream* stream)
{
    Session& s=*stream->session;
    if(s.sent<s.sendEnd) {
        int n=NetworkSockets::Send(stream->socket,reinterpret_cast<const char*>(s.output+s.sent),s.sendEnd-s.sent,0,0,0);
        if(n>0) s.sent+=n;
        if(s.sent==s.sendEnd) s.sent=s.sendEnd=0;
    }
    if(s.expected<4 && !s.payload) {
        int n=NetworkSockets::Receive(stream->socket,reinterpret_cast<char*>(s.input+s.expected),4-s.expected,0,0,0);
        if(n<0) stream->closed=1;
        if(n>0) s.received=s.expected+=n;
        if(s.expected==4) {
            int word=ReadShort(s.input);
            s.expected=word>=32768?(word&32767)+2:(word&16383)+3+s.input[2];
            if(s.expected<4 || s.expected>static_cast<int>(sizeof(s.input))) {
                stream->state=ConnectError;
                stream->closed=1;
                return;
            }
        }
    }
    if(s.received<s.expected) {
        int n=NetworkSockets::Receive(stream->socket,reinterpret_cast<char*>(s.input+s.received),s.expected-s.received,0,0,0);
        if(n<0) stream->closed=1;
        if(n>0) s.received+=n;
    }
}
} // namespace

Stream* Create()
{
    void* memory=NetAlloc(sizeof(Stream));
    if(memory) std::memset(memory,0,sizeof(Stream));
    return memory?::new(memory) Stream:0;
}
void Destroy(Stream* stream)
{
    ResetStream(stream,0);
    stream->~Stream();
    NetFree(stream);
}
Stream* Accept(Stream* listener,int secure,sockaddr* remote,int* size)
{
    if(secure) return 0;
    NetworkSockets::Socket* sock=NetworkSockets::Accept(listener->socket,remote,size);
    if(!sock) return 0;
    Stream* result=Create();
    if(!result) { NetworkSockets::Close(sock); return 0; }
    result->socket=sock;
    std::memcpy(&result->peer,remote,*size);
    result->state=Plain;
    return result;
}
int Bind(Stream* stream,const sockaddr* address,int size)
{
    if(stream->socket) NetworkSockets::Close(stream->socket);
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_STREAM,0);
    return stream->socket?NetworkSockets::Bind(stream->socket,address,size):-7;
}
int Listen(Stream* stream,int backlog) { return NetworkSockets::Listen(stream->socket,backlog); }
int Disconnect(Stream* stream)
{
    ResetStream(stream,stream->session!=0);
    return 0;
}
int Connect(Stream* stream,int secure,const char* text,unsigned address,int port)
{
    const int reset=ResetStream(stream,secure);
    if(reset) return reset;
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_STREAM,0);
    if(!stream->socket) return -9;
    if(!text) text="";
    if(port<=0) port=stream->session?443:80;
    int count=0;
    while(count<255 && text[count] && text[count]!=':') {
        stream->host[count]=text[count];
        ++count;
    }
    stream->host[count]=0;
    stream->peer=sockaddr_in();
    stream->peer.sin_family=AF_INET;
    unsigned numeric=SocketInTextGetAddr(stream->host);
    stream->peer.sin_addr.s_addr=htonl(numeric?numeric:address);
    if(text[count]==':') port=std::atoi(text+count+1);
    stream->peer.sin_port=htons(static_cast<unsigned short>(port));
    if(!stream->peer.sin_addr.s_addr) {
        stream->lookup=NetworkSockets::LookupHost(stream->host,30000);
        stream->state=stream->lookup?Resolving:LookupError;
    } else stream->state=OpenSocket;
    return 0;
}
void Update(Stream* stream)
{
    Session* s=stream->session;
    if(stream->socket && stream->state>=ClientHello && stream->state<=Protected) Transfer(stream);
    if(stream->state==Resolving && stream->lookup->Done(stream->lookup)) {
        if(!stream->lookup->addr) stream->state=LookupError;
        else {
            stream->peer.sin_addr.s_addr=htonl(stream->lookup->addr);
            stream->state=OpenSocket;
        }
        stream->lookup->Free(stream->lookup);
        stream->lookup=0;
    }
    if(stream->state==OpenSocket) {
        NetworkSockets::Connect(stream->socket,reinterpret_cast<const sockaddr*>(&stream->peer),sizeof(stream->peer));
        stream->state=Connecting;
    }
    if(stream->state==Connecting) {
        const int status=NetworkSockets::Status(stream->socket,0x73746174,0,0);
        if(status>0) { stream->state=s?ClientHello:Plain; stream->closed=0; }
        if(status<0) { stream->state=ConnectError; stream->closed=1; }
    }
    if(stream->state==ClientHello) {
        Octet hello[36]={1,0,2,0,3,0,0,0,0,1,0,128};
        PutShort(hello+7,s->challengeSize);
        std::memcpy(hello+12,s->challenge,s->challengeSize);
        QueueRecord(*s,hello,12+s->challengeSize);
        stream->state=ServerHello;
    }
    if(stream->state==ServerHello && s->received==s->expected && s->expected>4)
        stream->state=ServerParameters(stream)?ClientMasterKey:CertificateError;
    if(stream->state==ClientMasterKey)
        stream->state=SendMaster(*s)?ServerVerify:CertificateError;
    if(stream->state==ServerVerify && s->received==s->expected && s->expected>4) {
        if(!DecodeRecord(*s)) { stream->state=CertificateError; return; }
        s->received=s->expected=0;
        stream->state=ClientFinished;
    }
    if(stream->state==ClientFinished) {
        Octet finished[33]={3};
        s->writeSize=16;
        DeriveKey(*s,1,s->writeKey,s->writer);
        std::memcpy(finished+1,s->connection,s->connectionSize);
        QueueRecord(*s,finished,s->connectionSize+1);
        stream->state=ServerFinished;
    }
    if(stream->state==ServerFinished && s->received==s->expected && s->expected>4) {
        if(!DecodeRecord(*s)) { stream->state=CertificateError; return; }
        s->received=s->expected=0;
        stream->state=Protected;
    }
}
int Status(Stream* stream,int selector,void* data,int size)
{
    if(!stream->socket) return -1;
    int value=NetworkSockets::Status(stream->socket,selector,data,size);
    if(selector==0x73746174) {
        if(stream->state>=4096) value=-1;
        if(stream->state==Resolving || (value>0 && stream->state!=Plain && stream->state!=Protected)) value=0;
    }
    return value;
}
int Send(Stream* stream,const void* data,int length)
{
    if(length<0) length=static_cast<int>(std::strlen(static_cast<const char*>(data)));
    if(length>16000) length=16000;
    if(stream->state==Plain) return NetworkSockets::Send(stream->socket,static_cast<const char*>(data),length,0,0,0);
    if(stream->state!=Protected) return -1;
    if(stream->session->sendEnd) return 0;
    return QueueRecord(*stream->session,data,length)<0?-1:length;
}
int Receive(Stream* stream,void* data,int size)
{
    int count=-1;
    if(stream->state==Plain) count=NetworkSockets::Receive(stream->socket,static_cast<char*>(data),size,0,0,0);
    if(stream->state==Protected) {
        Session& s=*stream->session;
        count=0;
        if(!s.payload && s.received==s.expected) {
            if(s.expected>4) {
                s.readOffset=0;
                s.payload=DecodeRecord(s);
                if(!s.payload) { stream->state=CertificateError; return -1; }
            } else if(stream->closed) return -1;
        }
        if(s.payload) {
            count=s.expected-s.readOffset;
            if(size<count) count=size;
            if(count<0) return -1;
            std::memcpy(data,s.payload+s.readOffset,count);
            s.readOffset+=count;
            if(s.readOffset>=s.expected) {
                s.expected=s.received=0;
                s.payload=0;
            }
        }
    }
    if(count>0 && count<size) static_cast<char*>(data)[count]=0;
    return count;
}
} // namespace NetworkSecureStreams
