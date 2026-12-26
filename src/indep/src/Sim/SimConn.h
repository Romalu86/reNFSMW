#pragma once
#include "../../libs/support/utility/UCrc.h"

namespace Sim {

class Packet
{
public:
    virtual UCrc32 ConnectionClass() = 0;
    virtual unsigned int Compress(Packet* to) const { return 0; }
    virtual unsigned int Decompress(Packet* to) const { return 0; }
    virtual unsigned int Type() = 0;
    virtual unsigned int Size() = 0;
protected:
    Packet() {}
    virtual ~Packet() {}
};

}
