#ifndef __FORWARD_H_
#define __FORWARD_H_

#include "type_traits/remove_reference.hpp"

namespace mystd {

template<class T>
T&& forward(typename remove_reference<T>::type& arg) {
    return static_cast<T&&>(arg);
}

template<class T>
T&& forward(typename remove_reference<T>::type&& arg) {
    return static_cast<T&&>(arg);
}

}

#endif