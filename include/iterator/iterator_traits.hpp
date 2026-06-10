#ifndef __ITERATOR_TRAITS_H_
#define __ITERATOR_TRAITS_H_

#include "iterator/iterator.hpp"

namespace mystd {

struct input_iterator_tag {};
struct output_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_iterator_tag : public bidirectional_iterator_tag {};

template <class Iter>
class iterator_traits {
public:
    using iterator_category = typename Iter::iterator_category;
    using value_type = typename Iter::value_type;
    using difference_type = typename Iter::difference_type;
    using pointer = typename Iter::pointer;
    using reference = typename Iter::reference;
};

template <class T>
class iterator_traits<T*> {
public:
    using iterator_category = random_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = T*;
    using reference = T&;
};

template <class T>
class iterator_traits<const T*> {
public:
    using iterator_category = random_iterator_tag;
    using value_type = T;
    using difference_type = ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;
};


    
}

#endif