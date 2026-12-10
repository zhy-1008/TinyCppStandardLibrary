#ifndef __REMOVE_CV_H_
#define __REMOVE_CV_H_

namespace mystd {

template<class T>
struct remove_cv {
    using type = T;
};

template<class T>
struct remove_cv<const T> {
    using type = T;
};

template<class T>
struct remove_cv<volatile T> {
    using type = T;
};

template<class T>
struct remove_cv<const volatile T> {
    using type = T;
};

}

#endif