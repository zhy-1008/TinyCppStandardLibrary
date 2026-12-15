#ifndef __ALLOCATOR_TRAITS_H_
#define __ALLOCATOR_TRAITS_H_

#include <new>
#include "memory/allocator.hpp"
#include "utility/forward.hpp"

namespace mystd {

template <class Allocator>
class allocator_traits {
public:
    using allocator_type = Allocator;
    // 因为编译器在模板定义阶段不知道这个是类型还是静态成员变量，所有需要通过typename显示告诉编译器这是一个类型
    using value_type = typename allocator_type::value_type; // 强制要求allocator实现的成员
    using pointer = typename allocator_type::pointer; 
    // using pointer = __detected_or_t<value_type*, pointer, Allocator>; // 通过__detected_or_t可以实现若Allocator::pointer实现了，就用实现的，没有实现就用value_type*
    using size_type = typename allocator_type::size_type;
    using difference_type = typename allocator_type::difference_type;

public:
    // 对于allocate和deallocator，allocator_traits只做转发，不添加任何操作
    static pointer allocate(allocator_type& alloc, size_type n) {
        return alloc.allocate(n);
    }

    static void deallocate(allocator_type& alloc, pointer p, size_type n) {
        alloc.deallocate(p, n);
    }

    // allocator_traits的核心价值
    template<class T, class... Args>
    static void construct(allocator_type&, T* p, Args&&... args) {
        // 调用placement new直接在指定内存位置构造对象
        ::new ((void*)p) T(forward<Args>(args)...);
    }

    template<class T>
    static void destroy(allocator_type&, T* p) {
        p->~T();
    }

    // TODO
    static size_type max_size(const allocator_type&) {
        return 100000;
    }

};
    
}

#endif