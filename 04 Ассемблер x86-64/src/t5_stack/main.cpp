




#include <cstdio>
#include <cstdint>
#include <cstring>
#include "../common/check.hpp"

extern "C" {
    uint64_t fact_rec(uint64_t n);
    int64_t apply_sum(const int32_t* a, size_t n, int64_t (*f)(int32_t));
    uint32_t hash_v(const uint8_t* p, size_t n);
    int check_integrity(const uint8_t* p, size_t n, uint32_t expected);
}




static uint32_t g_tamper_actual = 0;
static uint32_t g_tamper_expected = 0;
static int g_tamper_calls = 0;

extern "C" void on_tamper(uint32_t actual, uint32_t expected) {
    g_tamper_actual = actual;
    g_tamper_expected = expected;
    ++g_tamper_calls;
}


static int64_t sq(int32_t x) { return (int64_t)x * x; }
static int64_t twice(int32_t x) { return (int64_t)x * 2; }

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    CHECK_EQ(fact_rec(0), (uint64_t)1);
    CHECK_EQ(fact_rec(1), (uint64_t)1);
    CHECK_EQ(fact_rec(5), (uint64_t)120);
    CHECK_EQ(fact_rec(20), (uint64_t)2432902008176640000ULL);


    CHECK_EQ(fact_rec(21), (uint64_t)14197454024290336768ULL);


    {
        int32_t a[5] = {1, -2, 3, -4, 5};
        CHECK_EQ(apply_sum(a, 5, &sq), (int64_t)55);
        CHECK_EQ(apply_sum(a, 5, &twice), (int64_t)6);
        CHECK_EQ(apply_sum(a, 0, &sq), (int64_t)0);
        CHECK_EQ(apply_sum(a, 1, &sq), (int64_t)1);




        int32_t big[100];
        for (int i = 0; i < 100; ++i) big[i] = i * 1000;
        CHECK_EQ(apply_sum(big, 100, &sq), (int64_t)328350000000LL);
    }



    {
        CHECK_EQ(hash_v((const uint8_t*)"", 0), (uint32_t)5381);
        CHECK_EQ(hash_v((const uint8_t*)"a", 1), (uint32_t)177670);
        CHECK_EQ(hash_v((const uint8_t*)"\x00", 1), (uint32_t)177573);
        CHECK_EQ(hash_v((const uint8_t*)"Hello, world!", 13), (uint32_t)3783759534u);

        uint8_t all[256];
        for (int i = 0; i < 256; ++i) all[i] = (uint8_t)i;
        CHECK_EQ(hash_v(all, 256), (uint32_t)2589693061u);


        uint8_t buf[16];
        std::memcpy(buf, "payment 100 RUB", 16);

        uint32_t h1 = hash_v(buf, 15);
        CHECK_EQ(h1, (uint32_t)2975188989u);
        buf[8] = '9';
        uint32_t h2 = hash_v(buf, 15);
        CHECK_EQ(h2, (uint32_t)422030853u);
        CHECK_EQ(h1 == h2, 0);
    }


    {
        uint8_t pay[16];
        std::memcpy(pay, "payment 100 RUB", 16);
        uint32_t expected = hash_v(pay, 15);

        g_tamper_calls = 0;
        CHECK_EQ(check_integrity(pay, 15, expected), 1);
        CHECK_EQ(g_tamper_calls, 0);

        pay[8] = '9';
        g_tamper_calls = 0;
        CHECK_EQ(check_integrity(pay, 15, expected), 0);
        CHECK_EQ(g_tamper_calls, 1);
        CHECK_EQ(g_tamper_actual, (uint32_t)422030853u);
        CHECK_EQ(g_tamper_expected, (uint32_t)2975188989u);


        CHECK_EQ(check_integrity(pay, 0, expected), 0);
        g_tamper_calls = 0;
        CHECK_EQ(check_integrity((const uint8_t*)"", 0, 5381), 1);
        CHECK_EQ(g_tamper_calls, 0);


        g_tamper_calls = 0;
        CHECK_EQ(check_integrity((const uint8_t*)"abc", 3, 5382), 0);
        CHECK_EQ(g_tamper_calls, 1);
    }

    CHECK_SUMMARY();
}
