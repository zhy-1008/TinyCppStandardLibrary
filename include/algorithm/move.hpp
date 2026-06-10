#ifndef __ALGORITHM_MOVE_H_
#define __ALGORITHM_MOVE_H_

namespace mystd {

template<class InputIterator, class OutputIterator>
OutputIterator move(InputIterator first, InputIterator last, OutputIterator result) {
    while(first != last) {
        // TODO 可以优化为右值引用
        *result = *first;
        ++result;
        ++first;
    }
    retrun result;
}

}

#endif