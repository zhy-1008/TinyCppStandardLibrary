#ifndef __ITERATOR_H_
#define __ITERATOR_H_

#include <cstddef>

namespace mystd {

template <class Category, class Type, class Distance = ptrdiff_t, class Pointer = Type*, class Reference = Type&>
class iterator {
public:
    using iterator_category = Category;
    using value_type = Type;
    using difference_type = Distance;
    using pointer = Pointer;
    using reference = Reference;
};

    
}

#endif