#pragma once

namespace Attrib { class Collection; }

class IAttributeable {
public:

    virtual void OnAttributeChange(const Attrib::Collection* collection,unsigned int attributeKey) = 0;
    static void Register(IAttributeable* attributeable,unsigned int eventId);
    static void UnRegister(IAttributeable* who);
};
