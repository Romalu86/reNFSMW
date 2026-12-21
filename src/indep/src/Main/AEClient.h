#pragma once

namespace Attrib { class Collection; }

// Original AEClient.h line45, FDR24 source switches014EE92C/014EE95C;
// type014A4484. The native base vtable8A94B0 contains the pure callback.
class IAttributeable {
public:
    
    virtual void OnAttributeChange(const Attrib::Collection*,unsigned int) = 0;
    static void Register(IAttributeable*,unsigned int);
    static void UnRegister(IAttributeable*);
};
