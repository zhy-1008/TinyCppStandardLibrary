#ifndef __SWAP_H_
#define __SWAP_H_

#include "utility/move.hpp"

namespace mystd {

// 交换内容
template <class T>
void swap(T& x, T& y) {
    T tmp(::mystd::move(x));
    x = ::mystd::move(y);
    y = ::mystd::move(tmp);
}


}

#endif