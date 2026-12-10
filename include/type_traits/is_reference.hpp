#ifndef __IS_REFERENCE_H_
#define __IS_REFERENCE_H_

#include "type_traits/integral_constant.hpp"

namespace mystd {

template <class T>
struct is_reference : false_type {
};

template <class T>
struct is_reference<T&> : true_type {
};

template <class T>
struct is_reference<T&&> : true_type {
};

template <class T>
struct is_lvalue_reference : false_type {
};

template <class T>
struct is_lvalue_reference<T&> : true_type {
};

template <class T>
struct is_rvalue_reference : false_type {
};

template <class T>
struct is_rvalue_reference<T&&> : true_type {
};

}

#endif