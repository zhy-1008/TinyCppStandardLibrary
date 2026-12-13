#ifndef __BASIC_STRING_H_
#define __BASIC_STRING_H_

#include <cassert>
#include <climits>
#include <cstddef>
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
    using traits_type = traits;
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

    union __rep {
        __long _l;
        __short _s;

        __rep() = default;
        __rep(__long _r) : _l(_r) {}
        __rep(__short _r) : _s(_r) {}
    };

private:
    [[__no_unique_address__]]
    __rep _rep;
    [[__no_unique_address__]]
    allocator_type _alloc;

public:
//----------------------------------------默认成员函数-------------------------------------------
    basic_string() : _rep() {
    }

    basic_string(const basic_string& str) {
        if(str._is_long()) {
            _init(str.data(), str.size());
        } else {
            _rep._s = str._rep._s;
        }
    }

    basic_string& operator=(const basic_string& str) {
        if(str._is_long()) {
            _init(str.data(), str.size());
        } else {
            _rep._s = str._rep._s;
        }
    }

    ~basic_string() {
         if(_is_long()) {
            allocator_traits::deallocate(_alloc, _rep._l._data, _rep._l._capacity + 1);
        }
    }

//----------------------------------------迭代器-------------------------------------------
    iterator begin() {
        return _get_pointer();
    }

    const_iterator begin() const {
        return _get_pointer();
    }

    iterator end() {
        return _get_pointer() + size();
    }

    const_iterator end() const {
        return _get_pointer() + size();
    }

//----------------------------------------常用接口-------------------------------------------
    size_type size() const {
        if(_is_long()) {
            return _rep._l._size;
        } else {
            return _rep._s._size;
        }
    }

    size_type length() const {
        return size();
    }

    void resize(size_type n) {
        resize(n, value_type());
    }

    void resize(size_type n, value_type c) {
        size_type sz = size();
        if(n > sz) {
            //todo
            append(n - sz, c);
        } else {
            // todo
        }
    }

    size_type capacity() const {
        if(_is_long()) {
            return _rep._l._capacity;
        } else {
            return __min_cap - 1;
        }
    }

    void reserve(size_type n = 0) {
        if(n <= capacity())
            return;

        __long l;
        l._data = allocator_traits::allocate(_alloc, n + 1);
        l._size = n;
        l._capacity = n;
        l._is_long = 1;

        traits_type::copy(l._data, data(), size() + 1);

        if(_is_long()) {
            allocator_traits::deallocate(_alloc, _rep._l._data, _rep._l._capacity + 1);
        }

        ::new (static_cast<void*>(&_rep._l)) __long(l);
    }

    void clear() {
        if(_is_long()) {
            _set_size(0);
            traits_type::assign(*_get_pointer(), value_type());
        } else {
            _set_size(0);
            traits_type::assign(*_get_pointer(), value_type());
        }
    }

    bool empty() {
        return size() == 0;
    }

    void shrink_to_fit() {
        if(!_is_long())
            return;

        // long --> short
        if(size() < __min_cap) {
            __short s;
            s._size = size();
            s._is_long = 0;

            traits_type::copy(s._data, _rep._l._data, size() + 1);
            allocator_traits::deallocate(_alloc, _rep._l._data, _rep._l._capacity + 1);
            ::new (static_cast<void*>(&_rep._s)) __short(s);
        }

        if(size() == capacity())
            return;

        // long --> long
        __long l;
        l._data = allocator_traits::allocate(_alloc, size() + 1);
        l._size = size();
        l._capacity = size();
        l._is_long = 1;

        traits_type::copy(l._data, data(), size() + 1);
        allocator_traits::deallocate(_alloc, _rep._l._data, _rep._l._capacity + 1);
        ::new (static_cast<void*>(&_rep._l)) __long(l);
    }

    reference operator[](size_type pos) {
        if(pos > size())
            assert(0);
        return *(data() + pos);
    }

    const_iterator operator[](size_type pos) const {
        if(pos > size())
            assert(0);
        return *(data() + pos);
    }

    reference at(size_type n) {
        if(n >= size())
            assert(0);
        return (*this)[n];
    }

    const_reference at(size_type n) const {
        if(n >= size())
            assert(0);
        return (*this)[n];
    }

    reference back() {
        if(empty())
            assert(0);
        return *(_get_pointer() + size() - 1);
    }

    reference front() {
        if(empty())
            assert(0);
        return *_get_pointer();
    }

    basic_string& operator+=(const basic_string& str) {
        append(str);
    }

    basic_string& operator+=(const value_type* s) {
        append(s);
    }

    basic_string& append(const basic_string& str) {
        append(str.data(), str.size());
    }

    basic_string& append(const basic_string& str, size_type pos, size_type len) {
        if(pos > size())
            assert(0);
        return append(str.data() + pos, len < size() - pos ? len : size() - pos);
    }

    basic_string& append(const value_type* s) {
        return append(s, traits_type::length(s));
    }

    basic_string& append(const value_type* s, size_type n) {
        if(s == nullptr || n == 0)
            assert(0);

        size_type cap = capacity();
        size_type sz = size();
        if(cap - sz < n) {

        }

        value_type* p = data();
        traits_type::copy(p + sz, s, n);
        sz += n;
        _set_size(sz);
        traits_type::assign(p[sz], value_type());
        return *this;
    }

    basic_string& append(size_type n, value_type c) {

    }

    assign();

    insert();

    erase();

    replace();

    swap();

    const value_type* c_str() const {
        return _get_pointer();
    }

    const value_type* data() {
        return _get_pointer();
    }

    copy();

    find();

    rfind();

    find_first_of();

    substr();

    compare();

    operator+();

private:
    void _init(const value_type* c, size_type n) {
        pointer p = allocator_traits::allocate(_alloc, n + 1);
        traits_type::copy(p. c, n + 1);

        _rep._l._data = p;
        _rep._l._size = n;
        _rep._l._capacity = n;
        _rep._l._is_long = 1;
    }

    bool _is_long() const {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(_rep);
        return (bytes[sizeof(__rep) - 1] & 0x80) != 0;
    }

    void _set_size(size_type n) {
        if(_is_long()) {
            _rep._l._size = n;
        } else {
            _rep._s._size = n;
        }
    }

    pointer _get_pointer() {
        if(_is_long()) {
            return _rep._l._data;
        } else {
            return _rep._s._data;
        }
    }

};

}

#endif