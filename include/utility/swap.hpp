#ifndef __SWAP_H_
#define __SWAP_H_

namespace mystd {

// 交换内容，TODO加入move函数
template <class T>
void swap(T& x, T& y) {
    T tmp = x;
    x = y;
    y = tmp;
}


}

#endif