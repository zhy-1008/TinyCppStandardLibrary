#ifndef __CHAR_TRAITS_H_
#define __CHAR_TRAITS_H_

#include <cstddef>
#include <cstring>

namespace mystd {

// 通过char_traits来进行字符类型解耦，算法解耦
template <class CharT>
class char_traits {
public:
    using char_type = CharT;
    using int_type = long;

public:
    // 给字符赋值
    static void assign(char_type& c1, const char_type& c2) {
        c1 = c2;
    }

    // 批量赋值
    static char_type* assign(char_type* s, size_t n, char_type c) {
        for(size_t i = 0; i < n; i++) {
            s[i] = c;
        }
        return s;
    }

    // 判断是否相等
    static bool eq(char_type a, char_type b) {
        return a == b;
    }

    // 判断是否小于
    static bool lt(char_type a, char_type b) {
        return a < b;
    }

    // 字符串比较
    static int compare(const char_type* s1, const char_type* s2, size_t n) {
        for(size_t i = 0; i < n; i++) {
            if(s1[i] < s2[i])
                return -1;

            if(s1[i] > s2[i])
                return 1;
        }
        return 0;
    }

    // 字符串长度
    static size_t length(const char_type* s) {
        size_t i = 0;
        while(s[i] != '\0') ++i;
        return i;
    }

    // 复制字符，不能重叠
    static char_type* copy(char_type* dst, const char_type* src, size_t n) {
        for(size_t i = 0; i < n; i++) {
            dst[i] = src[i];
        }
        return dst;
    }

    // 移动字符，可以重叠
    static char_type* move(char_type* dst, const char_type* src, size_t n) {
        if(n == 0) return dst;

        // 当dst完全在src之前或者两者完全不重叠时，可以直接从前往后复制
        if(dst < src || dst >= src + n) {
            return char_traits<char_type>::copy(dst, src, n);
        } else {
        // 当重叠且dst在src之后时，需要从后往前复制，防止覆盖未复制的数据
            for(size_t i = n; i > 0; --i) {
                dst[i - 1] = src[i - 1];
            }
        }

        return dst;
    }

    // 查找字符
    static const char_type* find(const char_type* s, size_t n, const char_type& a) {
        for(size_t i = 0; i < n; i++) {
            if(char_traits<char_type>::eq(s[i], a))
            return s + i;
        }
        return nullptr;
    }
    
    // 文件结束标志
    static int_type eof() {
        return static_cast<int_type>(-1);
    }

    // 去除结束标志
    static int_type not_eof(int_type c) {
        return static_cast<int_type>((c == char_traits<char_type>::eof()) ? 0 : c);
    }
};

template<>
class char_traits<char> {
public:
    using char_type = char;
    using int_type = long;

public:
    // 给字符赋值
    static void assign(char_type& c1, const char_type& c2) {
        c1 = c2;
    }

    // 批量赋值
    static char_type* assign(char_type* s, size_t n, char_type c) {
        for(size_t i = 0; i < n; i++) {
            s[i] = c;
        }
        return s;
    }

    // 判断是否相等
    static bool eq(char_type a, char_type b) {
        return a == b;
    }

    // 判断是否小于
    static bool lt(char_type a, char_type b) {
        return a < b;
    }

    // 字符串比较，对于char的特化，直接调用memcmp
    static int compare(const char_type* s1, const char_type* s2, size_t n) {
        return memcmp(s1, s2, n);
    }

    // 字符串长度，对于char的特化，直接调用strlen
    static size_t length(const char_type* s) {
        return strlen(s);
    }

    // 复制字符，如果char_type是平凡可复制类型，可以直接调用memcpy
    static char_type* copy(char_type* dst, const char_type* src, size_t n) {
        return static_cast<char_type*>(memcpy(dst, src, n));
    }

    // 移动字符，如果char_type是平凡可复制类型，可以直接调用memmove
    static char_type* move(char_type* dst, const char_type* src, size_t n) {
        return static_cast<char_type*>(memmove(dst, src, n));
    }

    // 查找字符，对于char的特化，直接调用memchr
    static const char_type* find(const char_type* s, size_t n, const char& a) {
        if(n == 0) return nullptr;

        return static_cast<const char_type*>(memchr(s, a, n));
    }
    
    // 文件结束标志
    static int_type eof() {
        return static_cast<int_type>(-1);
    }

    // 去除结束标志
    static int_type not_eof(int_type c) {
        return static_cast<int_type>((c == char_traits<char_type>::eof()) ? 0 : c);
    }
};

};

#endif