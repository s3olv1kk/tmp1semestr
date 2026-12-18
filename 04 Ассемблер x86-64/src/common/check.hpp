


#pragma once

#include <cstdio>
#include <cstdint>
#include <sstream>
#include <string>

static int g_checks_total = 0;
static int g_checks_failed = 0;



template <class T>
static std::string chk_str(const T& v) {
    std::ostringstream s;
    if constexpr (std::is_same<T, uint8_t>::value || std::is_same<T, char>::value)
        s << (int)v;
    else
        s << v;
    return s.str();
}

#define CHECK_EQ(expr, expected)                                        \
    do {                                                                   \
        ++g_checks_total;                                                    \
        auto _got = (expr);                                                     \
        auto _exp = (expected);                                                   \
        if (_got == _exp) {                                                         \
            std::printf("[ OK ] %s\n", #expr);                            \
        } else {                                                                   \
            ++g_checks_failed;                                                       \
            std::printf("[FAIL] %s: получено %s, ожидалось %s\n", #expr,  \
                        chk_str(_got).c_str(), chk_str(_exp).c_str());    \
        }                                                                      \
    } while (0)

#define CHECK_SUMMARY()                                                          \
    do {                                                                           \
        std::printf("%d of %d checks passed - %s\n",                                 \
                      g_checks_total - g_checks_failed, g_checks_total,              \
                      g_checks_failed ? "SOME FAILED" : "all OK");                  \
        return g_checks_failed ? 1 : 0;                                              \
    } while (0)
