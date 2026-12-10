#ifndef __IS_SAME_H_
#define __IS_SAME_H_

#include "type_traits/integral_constant.hpp"

namespace mystd {

template <class T, class U>
struct is_same : false_type {
};

template <class T>
struct is_same<T,T> : true_type {
};

}

#endif