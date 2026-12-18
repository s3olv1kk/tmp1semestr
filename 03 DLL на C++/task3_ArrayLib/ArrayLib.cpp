#include <climits>

#include "ArrayLib.h"

extern "C" {

    ARRAYLIB_API int array_sum(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        long long sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return sum < INT_MIN || sum > INT_MAX ? 0 : (int)sum;
    }

    ARRAYLIB_API int array_min(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        int min = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] < min) min = data[i];
        }
        return min;
    }

    ARRAYLIB_API int array_max(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        int max = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] > max) max = data[i];
        }
        return max;
    }

    ARRAYLIB_API double array_average(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;

        long long sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return (double)sum / size;
    }

    ARRAYLIB_API int count_greater(const int* data, int size, int value) {
        if (data == nullptr || size <= 0) return 0;
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] > value) count++;
        }
        return count;
    }
}
