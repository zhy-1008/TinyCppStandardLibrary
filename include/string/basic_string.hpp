#ifndef __BASIC_STRING_H_
#define __BASIC_STRING_H_

#include <climits>
#include "string/char_traits.hpp"
#include "memory/allocator_traits.hpp"
#include "iterator/wrap_iter.hpp"

namespace mystd {

template<size_t _PaddingSize>
struct _padding {
    char __padding[_PaddingSize];
};

template<>
struct _padding<0> {};

template <class charT, class traits = char_traits<charT>, class alloc = allocator<charT>>
class basic_string {
public:
    using value_type = charT;
    using allocator_type = alloc;
    using allocator_traits = allocator_traits<allocator_type>;
    using pointer = charT*;
    using const_pointer = const charT*;
    using reference = charT&;
    using const_reference = const charT&;
    using size_type = typename allocator_traits::size_type;
    using difference_type = typename allocator_traits::difference_type;

    using iterator = wrap_iter<pointer>;
    using const_iterator = wrap_iter<const_pointer>;

private:
    struct __long {
        pointer _data;
        size_type _size;
        // 通过位域,按二进制位分配成员空间
        size_type _capacity : sizeof(size_type) * CHAR_BIT - 1;
        size_type _is_long : 1;
    };

    // 使用enum的原因是1.枚举常量是编译器常量,可以作用于数组大小.2.枚举常量不是数据成员,不会占用类对象的存储空间
    enum {
        __min_cap = (sizeof(__long) - 1) / sizeof(value_type) > 2 ? (sizeof(__long) - 1) / sizeof(value_type) : 2
    };

    struct __short {
        value_type _data[__min_cap];
        // [[__no_unique_address__]] 功能是让空成员和其他成员共享地址,是c++20特性,不过部分现代编译器允许较早语言模式下作为拓展使用
        [[__no_unique_address__]]
        // 针对不同大小的字符类型进行内存填充,确保标志位_is_long在相同位置
        _padding<sizeof(value_type) - 1> _padding;
        unsigned char _size : 7;
        unsigned char _is_long : 1;
    };

private:
    union _rep {
        __long _l;
        __short _s;
    };

public:
    basic_string();

    basic_string();

    basic_string& operator=(const basic_string&);

    ~basic_string();

    begin();

    end();

    size();

    length();

    max_size();

    resize();

    capacity();

    reserve();

    clear();

    empty();

    shrink_to_fit();

    operator[]();

    at();

    back();

    front();

    operator+=();

    append();

    assign();

    insert();

    erase();

    replace();

    swap();

    c_str();

    data();

    copy();

    find();

    rfind();

    find_first_of();

    substr();

    compare();

    operator+();

};

}

#endif