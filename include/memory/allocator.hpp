#ifndef __ALLOCATOR_H_
#define __ALLOCATOR_H_

#include <cassert>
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
            assert(0);
        }
        // 可以通过alignof来进行指定内存对齐数，在C++17中加入 todo
        return (pointer)::operator new(n * sizeof(value_type));
    }

    void deallocate(pointer p, size_type n) {
        ::operator delete(p);
    }

};
    
}

#endif