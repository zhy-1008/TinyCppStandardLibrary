#ifndef __VECTOR_H_
#define __VECTOR_H_

#include <cassert>
#include <cstddef>
#include "memory/allocator.hpp"
#include "memory/allocator_traits.hpp"
#include "memory/addressof.hpp"
#include "iterator/wrap_iter.hpp"
#include "utility/swap.hpp"
#include "utility/forward.hpp"

namespace mystd {

template <class Type, class Allocator = allocator<Type>>
class vector {
public:
    using value_type = Type;
    using allocator_type = Allocator;
    using allocator_traits = allocator_traits<allocator_type>;
    using pointer = Type*;
    using const_pointer = const Type*;
    using reference = Type&;
    using const_reference = const Type&;
    using size_type = typename allocator_traits::size_type;
    using difference_type = typename allocator_traits::difference_type;

    // 迭代器通过wrap_iter类实现，由于vector的标准语义规定，要求vector的元素必须是连续存储，所以vector的iterator可以看作指针模型
    using iterator = wrap_iter<pointer>;
    using const_iterator = wrap_iter<const_pointer>;

private:
    pointer _begin = nullptr;
    pointer _end = nullptr;
    pointer _capacity = nullptr;

    allocator_type _alloc;

public:
//----------------------------------------默认成员函数-------------------------------------------
    // 默认构造，不分配内存，几乎零成本
    vector() : _alloc(allocator_type()) {}

    vector(size_type n) : _alloc(allocator_type()) {
        this->_begin = allocator_traits::allocate(this->_alloc, n);
        this->_end = this->_begin;
        this->_capacity = this->_begin + n;

        for(; this->_end != this->_capacity; ++this->_end) {
            allocator_traits::construct(this->_alloc, this->_end);
        }
    }

    vector(const vector& other) : _alloc(allocator_type()) {
        _begin = allocator_traits::allocate(_alloc, other.size());
        _end = _begin;
        _capacity = _begin + other.size();

        try {
            for(size_type i = 0; i <= other.size(); ++i) {
                allocator_traits::construct(_alloc, _end, other._begin[i]);
                ++_end;
            }
        } catch (...) {
            clear();
            allocator_traits::deallocate(_alloc, _begin, _capacity - _begin);
        }
    }

    vector(vector&& other) : _begin(other._begin), _end(other._end), _capacity(other._capacity), _alloc(allocator_type()) {
        other._begin = other._end = other._capacity = nullptr;
    }

    vector& operator=(const vector& other) {
        if(this == &other)
            return *this;

        allocator_traits::deallocate(_alloc, _begin, _capacity - _begin);
        _begin = allocator_traits::allocate(_alloc, other.size());
        _end = _begin;
        _capacity = _begin + other.size();

        try {
            for(size_type i = 0; i <= other.size(); ++i) {
                allocator_traits::construct(_alloc, _end, other._begin[i]);
                ++_end;
            }
        } catch (...) {
            clear();
            allocator_traits::deallocate(_alloc, _begin, _capacity - _begin);
        }
        return *this;
    }

    ~vector() {
        this->clear();
        allocator_traits::deallocate(this->_alloc, this->_begin, this->capacity());
    }

//----------------------------------------迭代器-------------------------------------------
    iterator begin() {
        return iterator(this->_begin);
    }

    const_iterator begin() const {
        return const_iterator(this->_begin);
    }

    iterator end() {
        return iterator(this->_end);
    }

    const_iterator end() const {
        return const_iterator(this->_end);
    }

//----------------------------------------常用接口-------------------------------------------
    size_type size() const {
        return this->_end - this->_begin;
    }

    size_type capacity() {
        return this->_capacity - this->_begin;
    }

    // TODO val没用到
    void resize(size_type n, value_type val = value_type()) {
        size_t beg_idx = this->_begin - this->_begin;
        size_t end_idx = this->_end - this->_begin;
        size_t cap_idx = this->_capacity - this->_begin;
        if(n == beg_idx) { // size与cap变为0
            this->clear();
            this->_capacity = this->_begin;
        } else if(beg_idx < n && n < end_idx) { // 减少，缩容，size与cap变为n
            auto it = this->_end; 
            while(it != this->_begin + n) {
                --it;
                allocator_traits::destroy(_alloc, it);
            }
            this->_end = this->_begin + n;
            this->_capacity = this->_begin + n;
        } else if(n == end_idx) { // size不变,cap变为size
            this->_capacity = this->_end;
        } else if(end_idx < n && n <= cap_idx) { // 增加，size与cap变为n
            auto it = this->_end;
            while (it != this->_begin + n) {
                allocator_traits::construct(this->_alloc, it);
                it++;
            }
            this->_end = this->_begin + n;
            this->_capacity = this->_begin + n;
        } else if(cap_idx < n) { // 增加，增容，size与cap变为n
            this->_increase_capacity(n);
            auto it = this->_end;
            while (it != this->_begin + n) {
                allocator_traits::construct(this->_alloc, it);
                it++;
            }
            this->_end = this->_begin + n;
            this->_capacity = this->_begin + n;
        }
    }

    void reserve(size_type n) {
        if(n > this->capacity()) {
            this->_increase_capacity(n);
        }
    }

    bool empty() {
        return this->_begin == this->_end;
    }

    reference operator[](size_type index) {
        return *(this->_begin + index);
    }

    const_reference operator[](size_type index) const {
        return *(this->_begin + index);
    }

    void push_back(const_reference n) {
        this->emplace_back(n);
    }

    template <class... Args>
    void emplace_back(Args&&... args) {      
        if(this->_end == this->_capacity) {
            _increase_capacity(this->size() + 1);
        }
        allocator_traits::construct(this->_alloc, this->_end, ::mystd::forward<Args>(args)...);
        ++this->_end;
    }

    iterator insert(const_iterator pos, const_reference val) {
        // 将iterator转换为pointer
        pointer p = this->_begin + (pos - this->begin());
        if(this->_end == this->_capacity) {
            this->_increase_capacity(this->size() + 1);
        }
        this->_move_range(p);
        const_pointer cp = addressof(val);
            // 确认插入元素是否来自同一个vector中，若在则该区间内的元素已经整体向后移动了一位，要将cp向后移动一位 TODO
            // if(std::_is_pointer_in_range())
            //     ++cp;
        *p = *cp;
    }

    // erase函数的本质不是删除，而是将目标元素的后面元素向前覆盖，然后销毁尾部多余元素
    iterator erase(iterator pos) {
        pointer p = this->begin() + (pos - this->begin());

        move(p + 1, _end, p);

        --_end;
        allocator_traits::destroy(_alloc, _end);

        return iterator(p);
    }

    // 区间erase函数的范围是[first, last)
    iterator erase(iterator first, iterator end) {
        pointer f = begin() + (first + begin());
        pointer e = begin() + (end + begin());

        pointer new_end = move(e, end(), f);

        while (_end != new_end) {
            --_end;
            allocator_traits::destroy(_alloc, _end);
        }

        return iterator(f);
    }

    void clear() {
        while(this->_begin != this->_end) {
            --this->_end;
            allocator_traits::destroy(this->_alloc, this->_end);
        }
        this->_end = this->_begin;
    }

    void swap(vector<value_type>& x, vector<value_type>& y) {
        ::mystd::swap(x._begin, y._begin);
        ::mystd::swap(x._end, y._end);
        ::mystd::swap(x._capacity, y._capacity);
        // 交换alloc是因为不是只有allocator，也会有自定义alloc的情况，就需要交换alloc
        ::mystd::swap(x._alloc, y._alloc);
    }

//----------------------------------------内部接口-----------------------------------------    
private:
    // 扩容策略
    size_type _recommend(size_type new_size) {
        if(this->capacity() >= new_size) {
            return this->capacity();
        }
        return this->capacity() * 2 < new_size ? new_size : this->capacity() * 2;
    }

    // 扩容,创建新的vector->销毁旧元素->释放旧内存->交换内部指针
    void _increase_capacity(size_t new_size) {
        vector<value_type> new_vect(this->_recommend(new_size));
        for(auto i = this->begin(); i != this->end(); ++i) {
            *new_vect._end = *i;
            ++new_vect._end;
            allocator_traits::destroy(this->_alloc, i);
        }
        allocator_traits::deallocate(this->_alloc, &*this->_begin, this->size());
        swap(*this, new_vect);
    }

    // 范围移动，把区间的元素整体移动
    void _move_range(pointer p) {
        pointer ptr = end();

        while (ptr != p) {
            
        }
        // TODO
    }
    
};

}

#endif