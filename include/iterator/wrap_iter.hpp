// _wrap_iter是一个简单的指针包装器
// 为什么要封装一层？这样做是为了：
// 区分 iterator / const_iterator
// 支持 fancy pointer
// Debug / Sanitizer 插桩
// ABI 稳定性

#ifndef __WRAP_ITER_H_
#define __WRAP_ITER_H_

#include "iterator/iterator_traits.hpp"

namespace mystd {

template <class Iter>
class wrap_iter {
public:
    using iterator_type = Iter;
    using value_type = typename iterator_traits<iterator_type>::value_type;
    using difference_type = typename iterator_traits<iterator_type>::difference_type;
    using pointer = typename iterator_traits<iterator_type>::pointer;
    using reference = typename iterator_traits<iterator_type>::reference;
    using iterator_category = random_iterator_tag;

private:
    Iter _iter;

public:
    wrap_iter() : _iter(nullptr) {}

    wrap_iter(iterator_type iter) : _iter(iter) {}

    reference operator*() const {
        return *_iter;
    }

    wrap_iter& operator++() {
        ++_iter;
        return *this;
    }

    wrap_iter operator+(difference_type n) const {
        return wrap_iter(_iter + n);
    }

    bool operator==(const wrap_iter& other) const {
        return _iter == other._iter;
    }

    bool operator!=(const wrap_iter& other) const {
        return !(_iter == other._iter);
    }

    iterator_type base() const {
        return _iter;
    }

};
    
}

#endif