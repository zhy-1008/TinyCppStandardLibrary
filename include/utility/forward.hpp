#ifndef __FORWARD_H_
#define __FORWARD_H_

namespace mystd {

template<class T>
T&& forward(T&& arg) {
    return static_cast<T&&>(arg);
}

}

#endif