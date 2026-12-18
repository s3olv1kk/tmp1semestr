

#include <cstdio>
#include <cstdint>
#include <cstring>
#include "../common/check.hpp"

extern "C" {
    int64_t arr_sum(const int32_t* a, size_t n);
    size_t my_strlen(const char* s);
    void xor_buf(uint8_t* buf, size_t n, uint8_t key);
    void to_hex(const uint8_t* src, size_t n, char* dst);
    size_t count_byte(const uint8_t* p, size_t n, uint8_t b);
}

int main() {


    {
        int32_t a[6] = {999999997, 3, 999999997, 3, 999999997, 3};
        CHECK_EQ(arr_sum(a, 6), (int64_t)3000000000);
    }
    {
        int32_t a[3] = {1, 2, 3};
        CHECK_EQ(arr_sum(a, 3), (int64_t)6);
        CHECK_EQ(arr_sum(a, 0), (int64_t)0);
    }


    CHECK_EQ(my_strlen(""), (size_t)0);
    CHECK_EQ(my_strlen("a"), (size_t)1);
    CHECK_EQ(my_strlen("Hello, world!"), (size_t)13);
    {
        char buf[64];
        std::strcpy(buf, "The quick brown fox");
        CHECK_EQ(my_strlen(buf), (size_t)19);
    }


    {
        uint8_t data[] = {0x00, 0xFF, 0x41, 0x7F, 0x80, 0xFE, 0x12, 0x34};
        uint8_t buf[10];
        std::memset(buf, 0xCC, sizeof(buf));
        buf[0] = 0xAA;
        std::memcpy(buf + 1, data, sizeof(data));
        buf[9] = 0xBB;

        xor_buf(buf + 1, 5, 0x5A);
        CHECK_EQ(buf[0], (uint8_t)0xAA);
        CHECK_EQ(buf[9], (uint8_t)0xBB);
        CHECK_EQ(buf[6], (uint8_t)0xFE);
        CHECK_EQ(buf[7], (uint8_t)0x12);
        CHECK_EQ(buf[8], (uint8_t)0x34);
        CHECK_EQ(buf[1] ^ 0x5A, (uint8_t)0x00);
        CHECK_EQ(buf[2] ^ 0x5A, (uint8_t)0xFF);
        CHECK_EQ(buf[3] ^ 0x5A, (uint8_t)0x41);
        CHECK_EQ(buf[4] ^ 0x5A, (uint8_t)0x7F);
        CHECK_EQ(buf[5] ^ 0x5A, (uint8_t)0x80);

        xor_buf(buf + 1, 0, 0xFF);
        CHECK_EQ(buf[1], (uint8_t)(0x00 ^ 0x5A));

        uint8_t all[4] = {1, 2, 3, 4};
        xor_buf(all, 4, 0xFF);
        CHECK_EQ((int)all[0], 0xFE);
        CHECK_EQ((int)all[3], (uint8_t)0xFB);
    }


    {
        char dst[64];
        std::memset(dst, 0x7F, sizeof(dst));

        uint8_t src1[] = {0x00, 0x0F, 0xA5, 0xFF};
        to_hex(src1, 4, dst);
        CHECK_EQ(std::strcmp(dst, "000fa5ff"), 0);
        CHECK_EQ((uint8_t)(dst[8]), (uint8_t)0);

        uint8_t src2[] = {0x12, 0x34};
        to_hex(src2, 2, dst);
        CHECK_EQ(std::strcmp(dst, "1234"), 0);

        to_hex(src2, 0, dst);
        CHECK_EQ(std::strcmp(dst, ""), 0);

        uint8_t src3[16];
        for (int i = 0; i < 16; ++i) src3[i] = (uint8_t)(i * 17);
        to_hex(src3, 16, dst);
        CHECK_EQ(std::strcmp(dst, "00112233445566778899aabbccddeeff"), 0);
    }


    {
        uint8_t data[] = {1, 2, 1, 3, 1, 4, 1, 0};
        CHECK_EQ(count_byte(data, 8, 1), (size_t)4);
        CHECK_EQ(count_byte(data, 8, 2), (size_t)1);
        CHECK_EQ(count_byte(data, 8, 9), (size_t)0);
        CHECK_EQ(count_byte(data, 0, 1), (size_t)0);
        CHECK_EQ(count_byte(data, 3, 1), (size_t)2);
        CHECK_EQ(count_byte(data, 8, 0), (size_t)1);
        uint8_t same[5] = {7, 7, 7, 7, 7};
        CHECK_EQ(count_byte(same, 5, 7), (size_t)5);
    }

    CHECK_SUMMARY();
}
