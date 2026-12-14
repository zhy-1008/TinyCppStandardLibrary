#ifndef __ALGORITHM_MOVE_H_
#define __ALGORITHM_MOVE_H_

#include "utility/move.hpp"

namespace mystd {

template<class InputIterator, class OutputIterator>
OutputIterator move(InputIterator first, InputIterator last, OutputIterator result) {
    while(first != last) {
        *result = ::mystd::move(*first);
        ++result;
        ++first;
    }
    return result;
}

}

#endif