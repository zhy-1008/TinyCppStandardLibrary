#ifndef __ENABLE_IF_H_
#define __ENABLE_IF_H_

namespace mystd {

template <bool B, class T = void>
struct enable_if {
};

template <class T>
struct enable_if<true, T> {
    using type = T;
};

}

#endif