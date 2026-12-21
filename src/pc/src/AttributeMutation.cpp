#include "../../indep/tools/attribsys/runtime/attribsys.h"
#include "../../indep/src/Gameplay/GRuntimeInstance.h"

// This PC entry copies inherited collection-key values into the instance's
// collection before returning the writable Attribute. Its name/path are provisional.
Attrib::Attribute Attrib::Instance::GetWritableCollectionKeyAttribute(unsigned int key)
{
    TAttrib<GCollectionKey> source(Get(key));
    if (!source.IsValid() || source.GetCollection() == mCollection)
        return source;
    const unsigned int count = source.GetLength();
    if (!Add(key, count))
        return source;
    TAttrib<GCollectionKey> destination(Get(key));
    destination.GetCollection();
    for (unsigned int index = 0; index < count; ++index)
        destination.Attribute::Set<GCollectionKey>(index, source.Get(index));
    return destination;
}
