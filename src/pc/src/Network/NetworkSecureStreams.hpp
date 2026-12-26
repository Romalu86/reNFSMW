#pragma once
struct sockaddr;
namespace NetworkSecureStreams {
struct Stream;
Stream* Create();
void Destroy(Stream* stream);
Stream* Accept(Stream* listener,int secure,sockaddr* remote,int* size);
int Bind(Stream* stream,const sockaddr* address,int size);
int Listen(Stream* stream,int backlog);
int Connect(Stream* stream,int secure,const char* text,unsigned int address,int port);
int Disconnect(Stream* stream);
void Update(Stream* stream);
int Status(Stream* stream,int selector,void* data,int size);
int Send(Stream* stream,const void* data,int length);
int Receive(Stream* stream,void* data,int size);
}
