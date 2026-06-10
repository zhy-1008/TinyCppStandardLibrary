#ifndef __ALLOCATOR_H_
#define __ALLOCATOR_H_

#include <cstddef>

namespace mystd {

template <class Type>
class allocator {
public:
    using value_type = Type;
    using pointer = Type*;
    using const_pointer = const Type*;
    using size_type = size_t;
    using difference_type = ptrdiff_t;

private:
    #define MAX_SIZE 100000

public:
    allocator() {}

    allocator(const allocator<Type>& a) {}

    pointer allocate(size_type n) {
        if(n > MAX_SIZE) {
            // log_err("greater max size");
            return nullptr;
        }
        // 可以通过alignof来进行指定内存对齐数，在C++17中加入
        return ::operator new(n);
    }

    void deallocate(pointer p, size_type n) {
        ::operator delete(p);
    }

};
    
}

#endif