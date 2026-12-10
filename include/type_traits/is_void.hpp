#ifndef __IS_VOID_H_
#define __IS_VOID_H_

#include "type_traits/is_same.hpp"
#include "type_traits/remove_cv.hpp"

namespace mystd {

template <class T>
struct is_void : is_same<void, typename remove_cv<T>::type> {
};

}

#endif