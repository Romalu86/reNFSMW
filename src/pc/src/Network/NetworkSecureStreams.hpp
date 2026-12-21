#pragma once
struct sockaddr;
namespace NetworkSecureStreams {
struct Stream;
Stream* Create();
void Destroy(Stream*);
Stream* Accept(Stream*,int,sockaddr*,int*);
int Bind(Stream*,const sockaddr*,int);
int Listen(Stream*,int);
int Connect(Stream*,int,const char*,unsigned int,int);
int Disconnect(Stream*);
void Update(Stream*);
int Status(Stream*,int,void*,int);
int Send(Stream*,const void*,int);
int Receive(Stream*,void*,int);
}
