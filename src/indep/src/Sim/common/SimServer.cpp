#include "../SimServer.h"

namespace Sim {

Connection::Connection(const ConnectionData& data)
    : mClient(data.client), mClosed(false)
{
}

Connection::~Connection()
{
}

ConnStatus Connection::DoStatusCheck()
{
    return mClosed ? CONNSTATUS_INVALID : OnStatusCheck();
}

void Connection::Close()
{
    if (mClosed != true)
    {
        mClosed = true;
        OnClose();
    }
}

bool Connection::Service(Packet* packet)
{
    if (mClient) return mClient->OnService(reinterpret_cast<HSIMSERVICE>(this), packet);
    return false;
}

ConnStatus CheckService(HSIMSERVICE hservice)
{
    return hservice ? reinterpret_cast<Connection*>(hservice)->DoStatusCheck() : CONNSTATUS_INVALID;
}

void CloseService(HSIMSERVICE hservice)
{
    if (hservice)
        reinterpret_cast<Connection*>(hservice)->Close();
}

}

HSIMSERVICE Sim::OpenService(UCrc32 server,IServiceable* client,Packet* pkt)
{
    ConnectionData data={client,pkt,server};
    const UCrc32 signature=pkt->ConnectionClass();
    Connection* connection=Connection::CreateInstance(signature,data);
    if(connection) return reinterpret_cast<HSIMSERVICE>(connection);
    return 0;
}

void Sim::SendService(UCrc32 server ,Packet* pkt)
{
    ConnDirect::CreateInstance(pkt->ConnectionClass(),pkt);
}
