#ifndef __IS_CONST_H_
#define __IS_CONST_H_

#include "type_traits/integral_constant.hpp"

namespace mystd {

template <class T>
struct is_const : false_type {
};

template <class T>
struct is_const<const T> : true_type {
};

}

#endif