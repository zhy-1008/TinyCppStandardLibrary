#ifndef __BASIC_STRING_H_
#define __BASIC_STRING_H_

#include <new>
#include <limits>
#include <cassert>
#include <climits>
#include <cstddef>
#include "string/char_traits.hpp"
#include "memory/allocator_traits.hpp"
#include "iterator/wrap_iter.hpp"
#include "utility/swap.hpp"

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

public:
    static const size_type npos = -1;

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
    };

private:
    [[__no_unique_address__]]
    __rep _rep;
    [[__no_unique_address__]]
    allocator_type _alloc;

public:
//----------------------------------------默认成员函数-------------------------------------------
    basic_string() : _rep() {
        ::new (static_cast<void*>(&_rep._s)) __short{};
    }

    basic_string(const value_type* s, size_type n) {
        if(n >= __min_cap) {
            __long l;
            l._data = allocator_traits::allocate(_alloc, n + 1);
            traits_type::copy(l._data, s, n);
            l._size = n;
            l._capacity = n;
            l._is_long = 1;
            traits_type::assign(l._data[n], value_type());

            ::new(static_cast<void*>(&_rep._l)) __long(l);
        } else {
            __short sh;
            traits_type::copy(sh._data, s, n);
            sh._size = n;
            sh._is_long = 0;
            traits_type::assign(sh._data[n], value_type());

            ::new(static_cast<void*>(&_rep._s)) __short(sh);
        }
    }

    basic_string(const basic_string& str) {
        if(str._is_long()) {
            _init(str.data(), str.size());
        } else {
            _rep._s = str._rep._s;
        }
    }

    basic_string(basic_string&& str) {
        if(str._is_long()) {
            _init(str.data(), str.size());
        } else {
            _rep._s = str._rep._s;
        }
    }

    basic_string& operator=(const basic_string& str) {
        if(this == &str)
            return *this;
        return assign(str.data(), str.size());
    }

    basic_string& operator=(basic_string&& str) {
        if(this == &str)
            return *this;
        return assign(str.data(), str.size());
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

    size_type max_size() const {
        size_type n = allocator_traits::max_size(_alloc);
        // TODO
        return (n == 0 ? 0 : n - 1) < (std::numeric_limits<size_type>::max() >> 1) ? (n == 0 ? 0 : n - 1) : (std::numeric_limits<size_type>::max() >> 1); 
    }

    void resize(size_type n) {
        resize(n, value_type());
    }

    void resize(size_type n, value_type c) {
        size_type sz = size();
        if(n > sz) {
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
        l._size = size();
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
            return;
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

    const_reference operator[](size_type pos) const {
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
        return append(str);
    }

    basic_string& operator+=(const value_type* s) {
        return append(s);
    }

    basic_string& append(const basic_string& str) {
        return append(str.data(), str.size());
    }

    basic_string& append(const basic_string& str, size_type pos, size_type len) {
        if(pos > size())
            assert(0);
        return append(str.data() + pos, len < str.size() - pos ? len : str.size() - pos);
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
            _grow_by_and_replace(sz, 0, s, n);
            return *this;
        }

        value_type* p = data();
        traits_type::move(p + sz, s, n);
        sz += n;
        _set_size(sz);
        traits_type::assign(p[sz], value_type());
        return *this;
    }

    basic_string& append(size_type n, value_type c) {
        if(n == 0)
            return *this;

        const size_type sz = size();
        const size_type cap = capacity();

        if(n > max_size() - sz)
            assert(0);

        size_type new_sz = sz + n;
        if(new_sz > cap)
            reserve(_recommend(new_sz));

        pointer p = data();
        traits_type::assign(p + sz, n, c);
        traits_type::assign(p[new_sz], value_type());

        _set_size(new_sz);
        return *this;
    }

    basic_string& assign(const basic_string& str) {
        return assign(str.data(), str.size());
    }

    basic_string& assign(const basic_string& str, size_type pos, size_type len) {
        if(pos > str.size())
            assert(0);
        return assign(str.data() + pos, len < str.size() - pos ? len : str.size() - pos);
    }

    basic_string& assign(const value_type* s) {
        return assign(s, traits_type::length(s));
    }

    basic_string& assign(const value_type* s, size_type n) {
        if(s == nullptr)
            assert(0);

        if(n == 0) {
            clear();
            return *this;
        }
        
        size_type cap = capacity();
        size_type sz = size();
        if(cap < n) {
            _grow_by_and_replace(0, sz, s, n);
            return *this;
        }

        value_type* p = data();
        traits_type::move(p, s, n);
        traits_type::assign(p[n], value_type());
        _set_size(n);
        return *this;
    }

    basic_string& insert(size_type pos, const basic_string& str) {
        return insert(pos, str.data(), str.size());
    }

    basic_string& insert(size_type pos, const basic_string& str, size_type subpos, size_type len) {
        if(subpos > str.size())
            assert(0);
        return insert(pos, str.data() + subpos, len < str.size() - subpos ? len : str.size() - subpos);
    }

    basic_string& insert(size_type pos, const value_type* s) {
        return insert(pos, s, traits_type::length(s));
    }

    basic_string& insert(size_type pos, const value_type* s, size_type n) {
        if(s == nullptr || n == 0)
            assert(0);

        size_type old_cap = capacity();
        size_type old_sz = size();

        if(pos > old_sz)
            assert(0);

        if(old_cap - old_sz < n) {
            _grow_by_and_replace(pos, 0, s, n);
            return *this;
        }

        if(old_sz == pos)
            return append(s, n);

        basic_string tmp(s, n);
        value_type* p = data();
        traits_type::move(p + pos + n, p + pos, old_sz - pos + 1);
        traits_type::copy(p + pos, tmp.data(), n);
        _set_size(old_sz + n);
        return *this;
    }

    basic_string& erase(size_type pos = 0, size_type len = npos) {
        size_type sz = size();
        pointer p = data();
        if(pos > sz)
            assert(0);

        len = len < sz - pos ? len : sz - pos;

        if(sz == pos + len) {
            traits_type::assign(p[pos], value_type());
            _set_size(pos);
            return *this;
        }

        traits_type::move(p + pos, p + pos + len, sz - pos - len + 1);
        _set_size(sz - len);
        return *this;
    }

    basic_string& replace(size_type pos, size_type len, const basic_string& str) {
        return replace(pos, len, str.data(), str.size());
    }

    basic_string& replace(size_type pos, size_type len, const basic_string& str, size_type subpos, size_type sublen) {
        if(subpos > str.size())
            assert(0);
        return replace(pos, len, str.data() + subpos, sublen < str.size() - subpos ? sublen : str.size() - subpos);
    }

    basic_string& replace(size_type pos, size_type len, const value_type* s) {
        return replace(pos, len, s, traits_type::length(s));
    }

    basic_string& replace(size_type pos, size_type len, const value_type* s, size_type n) {
        if(s == nullptr)
            assert(0);

        size_type cap = capacity();
        size_type sz = size();
        if(pos > sz)
            assert(0);

        len = len < sz - pos ? len : sz - pos;
        if(n == 0)
            return erase(pos, len);

        if(cap - sz + len < n) {
            _grow_by_and_replace(pos, len, s, n);
            return *this;
        }

        basic_string tmp(s, n);
        value_type* p = data();
        traits_type::move(p + pos + n, p + pos + len, sz - pos - len + 1);
        traits_type::copy(p + pos, tmp.data(), n);
        _set_size(sz - len + n);
        return *this;
    }

    void swap(basic_string& src) {
        if(this == &src)
            return;

        if(_alloc != src._alloc)
            assert(0);

        ::mystd::swap(*this, src);
    }

    const value_type* c_str() const {
        return _get_pointer();
    }

    value_type* data() {
        return _get_pointer();
    }

    const value_type* data() const {
        return _get_pointer();
    }

    size_type find(const basic_string& str, size_type pos = 0) const {
        return find(str.data(), pos, str.size());
    }

    size_type find(const value_type* s, size_type pos = 0) const {
        if(s == nullptr)
            assert(0);
        return find(s, pos, traits_type::length(s));
    }

    size_type find(const value_type* s, size_type pos, size_type n) const {
        const size_type sz = size();

        if(pos > sz)
            return npos;

        if(n == 0)
            return pos;

        if(s == nullptr)
            assert(0);

        const_pointer p = data();
        pointer cur = p + pos;
        const_pointer last = p + sz - n;
        const value_type first = s[0];

        while(cur <= last) {
            cur = traits_type::find(cur, static_cast<size_type>(last - cur + 1), first);

            if(cur == nullptr)
                return npos;

            if(traits_type::compare(cur, s, n) == 0)
                return static_cast<size_type>(cur - p);

            ++cur;
        }

        return npos;
    }

    size_type find(value_type c, size_type pos = 0) const {
        const size_type sz = size();
        const_pointer p = data();

        if(pos > sz)
            return npos;

        const_pointer result = traits_type::find(p + pos, sz - pos, c);
        
        if(result == nullptr)
            return npos;

        return static_cast<size_type>(result - p);
    }

    size_type rfind(const basic_string& str, size_type pos = npos) const {
        return rfind(str.data(), pos, str.size());
    }

    size_type rfind(const value_type* s, size_type pos = npos) const {
        if(s == nullptr)
            assert(0);
        return rfind(s, pos, traits_type::length(s));
    }

    size_type rfind(const value_type* s, size_type pos, size_type n) const {
        const size_type sz = size();

        if(n > sz)
            return npos;

        pos = pos < sz - n ? pos : sz - n;
        if(n == 0)
            return pos;

        if(s == nullptr)
            assert(0);

        const_pointer p = data();

        while(1) {
            if(traits_type::compare(p + pos, s, n) == 0)
                return pos;

            if(pos == 0)
                return npos;

            --pos;
        }

        return npos;
    }

    size_type rfind(value_type c, size_type pos = npos) const {
        const size_type sz = size();
        const_pointer p = data();

        if(sz == 0)
            return npos;

        pos = pos < sz ? pos : sz;
        while(1) {
            if(traits_type::eq(p[pos], c))
                return pos;

            if(pos == 0)
                return npos;

            --pos;
        }

        return npos;
    }

    size_type find_first_of(const basic_string& str, size_type pos = 0) const {
        return find_first_of(str.data(), pos, str.size());
    }

    size_type find_first_of(const value_type* s, size_type pos = 0) const {
        if(s == nullptr)
            assert(0);
        return find_first_of(s, pos, traits_type::length(s));
    }

    size_type find_first_of(const value_type* s, size_type pos, size_type n) const {
        const size_type sz = size();

        if(pos > sz)
            return npos;

        if(n == 0)
            return npos;

        if(s == nullptr)
            assert(0);

        const_pointer p = data();
        for(size_type i = pos; i < sz; i++) {
            // 在目标合集s中寻找当前字符p[i]
            if(traits_type::find(s, n, p[i]) != nullptr)
                return i;
        }

        return npos;
    }

    size_type find_first_of(value_type c, size_type pos = 0) const {
        return find(c, pos);
    }

    basic_string substr(size_type pos = 0, size_type len = npos) const {
        const size_type sz = size();
        if(pos > sz)
            assert(0);

        len = len < sz - pos ? len : sz - pos;
        return basic_string(data() + pos, len);
    }

    int compare(const basic_string& str) const {
        return compare(0, size(), str.c_str(), str.size());
    }

    int compare(size_type pos, size_type len, const basic_string& str) const {
        return compare(pos, len, str.c_str(), str.size());
    }

    int compare(size_type pos, size_type len, const basic_string& str, size_type subpos, size_type sublen) const {
        if(subpos > str.size())
            assert(0);

        size_type count = sublen < str.size() - subpos;
        return compare(pos, len, str.data() + subpos, count);
    }

    int compare(size_type pos, size_type len, const value_type* s) const {
        if(s == nullptr || pos > size() || len > size() - pos)
            assert(0);
        return compare(pos, len, s, traits_type::length(s));
    }

    int compare(const value_type* s) const {
        if(s == nullptr)
            assert(0);
        return compare(0, size(), s, traits_type::length(s));
    }

    int compare(size_type pos, size_type len, const value_type* s, size_type n) const {
        const size_type sz = size();

        if(n == 0 || s == nullptr || pos > sz || n == npos)
            assert(0);

        size_type rlen = len < sz - pos ? len : sz - pos;
        int result = traits_type::compare(data() + pos, s, rlen < n ? rlen : n);
        if(result == 0) {
            if(rlen < n)
                return -1;
            else if(rlen > n)
                return 1;
        }

        return result;
    }

    friend basic_string operator+(const basic_string& lstr, const basic_string& rstr) {
        basic_string tmp(lstr);
        tmp.append(rstr);
        return tmp;
    }

private:
    void _init(const value_type* c, size_type n) {
        pointer p = allocator_traits::allocate(_alloc, n + 1);
        traits_type::copy(p, c, n + 1);

        _rep._l._data = p;
        _rep._l._size = n;
        _rep._l._capacity = n;
        _rep._l._is_long = 1;
    }

    bool _is_long() const {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&_rep);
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

    const_pointer _get_pointer() const {
        if(_is_long()) {
            return _rep._l._data;
        } else {
            return _rep._s._data;
        }
    }

    size_type _recommend(size_type new_size) const {
        const size_type old_cap = capacity();
        const size_type limit = max_size();

        if(new_size > limit)
            assert(0);

        const size_type grow_cap = old_cap > limit / 2 ? limit : old_cap * 2;

        return new_size > grow_cap ? new_size : grow_cap;
    }

    void _grow_by_and_replace(size_type pos, size_type n_del, const value_type* s, size_type n_add) {
        const size_type old_cap = capacity();
        const size_type old_sz = size();
        const size_type old_is_long = _is_long();
        pointer old_data = data();

        if(pos > old_sz || n_del > old_sz - pos)
            assert(0);
        if(old_sz - n_del + n_add > max_size())
            assert(0);

        size_type new_sz = old_sz - n_del + n_add;
        size_type new_cap = _recommend(new_sz);
        pointer new_data = allocator_traits::allocate(_alloc, new_cap + 1);

        if(pos != 0)
            traits_type::copy(new_data, old_data, pos);
        if(n_add != 0)
            traits_type::copy(new_data + pos, s, n_add);
        traits_type::copy(new_data + pos + n_add, old_data + pos + n_del, old_sz - pos - n_del + 1);

        if(old_is_long)
            allocator_traits::deallocate(_alloc, old_data, old_cap + 1);

        __long l;
        l._data = new_data;
        l._size = new_sz;
        l._capacity = new_cap;
        l._is_long = 1;
        ::new (static_cast<void*>(&_rep._l)) __long(l);
    }

};

template<class CharT, class Traits, class Alloc>
const typename basic_string<CharT, Traits, Alloc>::size_type basic_string<CharT, Traits, Alloc>::npos;

}

#endif