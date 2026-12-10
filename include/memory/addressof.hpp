#ifndef __ADDRESSOF_H_
#define __ADDRESSOF_H_

#include "type_traits/enable_if.hpp"
#include "type_traits/is_object.hpp"

namespace mystd {

// 由于可以重载operator&,所以通过&并不一定能够获得对象的地址
// 第一步:将类型转为const volatile char&类型
// 1.转为char类型的原因:(1)char是基本类型,不可能重载&.(2)由于内存对齐的存在,char可以存放着任意字节的地址上.
// 2.转为const volatile的原因:需要支持带有各种cv限定的类型
// 第二步:移除cv
// 第三步:取真实地址
// 第四步:恢复原始类型

template<class T, typename enable_if<is_object<T>::value, int>::type = 0>
T* addressof(T& ref) {
    return reinterpret_cast<T*>((&const_cast<char&>(reinterpret_cast<const volatile char&>(ref))));
}

template<class T, typename enable_if<!is_object<T>::value, int>::type = 0>
T* addressof(T& ref) {
    return &ref;
}

template <class T>
T* addressof(const T&&) = delete;

}


#endif