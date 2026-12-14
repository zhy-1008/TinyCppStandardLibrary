#ifndef __IS_FUNCTION_H_
#define __IS_FUNCTION_H_

#include "type_traits/integral_constant.hpp"
#include "type_traits/is_const.hpp"
#include "type_traits/is_reference.hpp"

namespace mystd {

// 由于函数类型并不只有"int(int)"
// 还会有"int(int, ...),int(int) const,int(int) volatile,int(int) &,int(int) &&,int(int) const &,int(int) noexcept"
// 全部实例化,需要处理很多种组合
// 通过模板参数或者类型别名给函数类型或者引用类型添加顶层const时,这种限定不会产生普通的const类型
// 这样就可以通过is_const先选出函数类型和引用类型,再通过is_reference排除引用类型

template <class T>
struct is_function : integral_constant<bool, !is_const<const T>::value && !is_reference<const T>::value> {
};


}

#endif