#include "UCollections.h"
#include <algorithm>

namespace UTL { namespace Collections {

_KeyedNode* _KeyedNode::Search(_KeyedNode* begin_iter, _KeyedNode* end_iter,
                               unsigned int handle)
{
    _KeyedNode key(handle, 0);
    _KeyedNode* found = std::lower_bound(begin_iter, end_iter, key);
    if (found != end_iter && found->Handle == handle)
        return found;
    return 0;
}

} }
