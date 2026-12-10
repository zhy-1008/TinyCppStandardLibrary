#ifndef __IS_OBJECT_H_
#define __IS_OBJECT_H_

#include "type_traits/integral_constant.hpp"
#include "type_traits/is_reference.hpp"
#include "type_traits/is_function.hpp"
#include "type_traits/is_void.hpp"

namespace mystd {

template <class T>
struct is_object : integral_constant<bool, !is_reference<T>::value && !is_function<T>::value && !is_void<T>::value> {
};

}

#endif