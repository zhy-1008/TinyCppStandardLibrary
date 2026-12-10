#ifndef __UTILITY_MOVE_H_
#define __UTILITY_MOVE_H_

#include "type_traits/remove_reference.hpp"

namespace mystd {

// 为什么需要用到remove_reference?
// 1.转发引用:当是需要推导,没有const和volatile限定的模板类型参数时,
// T&&会根据传入的参数绑定左值还是右值.
// int 左值 --> int& , int 右值 --> int
// 2.引用折叠:c++中不存在'int& &&'的类型,会根据折叠规则,合并成一个引用.
// &+&=& &+&&=& &&+&=& &&+&&=&&
// 所以当传入变量是int左值时,T会被推导为int&,T&&就是int&,并不是需要的int&&.

template<class T>
typename remove_reference<T>::type&& move(T&& arg) {
    return static_cast<typename remove_reference<T>::type&&>(arg);
}

}

#endif