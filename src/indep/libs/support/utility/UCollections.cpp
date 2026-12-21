#include "UCollections.h"
#include <algorithm>

namespace UTL { namespace Collections {

_KeyedNode* _KeyedNode::Search(_KeyedNode* begin, _KeyedNode* end,
                               unsigned int handle)
{
    _KeyedNode key(handle, 0);
    _KeyedNode* found = std::lower_bound(begin, end, key);
    if (found != end && found->Handle == handle)
        return found;
    return 0;
}

} }
