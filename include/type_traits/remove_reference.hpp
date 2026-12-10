#ifndef __REMOVE_REFERENCE_H_
#define __REMOVE_REFERENCE_H_

namespace mystd {

template<class T>
struct remove_reference {
    using type = T;
};

template<class T>
struct remove_reference<T&> {
    using type = T;
};

template<class T>
struct remove_reference<T&&> {
    using type = T;
};

}

#endif