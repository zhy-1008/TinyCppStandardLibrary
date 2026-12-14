#ifndef __INTEGRAL_CONSTANDT_H_
#define __INTEGRAL_CONSTANDT_H_

namespace mystd {

// 将编译器常量封装为一个独立的类型,使数值能够参与基于类型的模板元编程
// 将值层面的差异转换为类型层面的差异,使编译器能够利用模板实例化,模板特化,函数重载机制选择不同的实现.

template <class T, T V>
struct integral_constant {
    static const T value;

    using value_type = T;
    using type = integral_constant<T,V>;
    
    operator value_type() const {
        return value;
    }
};

template <class T, T V>
const T integral_constant<T,V>::value = V;

using true_type = integral_constant<bool, true>;
using false_type = integral_constant<bool, false>;

}

#endif