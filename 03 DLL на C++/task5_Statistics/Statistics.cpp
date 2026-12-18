#include <climits>

extern "C" {
    __declspec(dllexport) int stats_sum(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        long long sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return sum < INT_MIN || sum > INT_MAX ? 0 : (int)sum;
    }

    __declspec(dllexport) double stats_average(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        long long sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return (double)sum / size;
    }

    __declspec(dllexport) int stats_count_positive(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] > 0) count++;
        }
        return count;
    }

    __declspec(dllexport) int stats_count_negative(const int* data, int size) {
        if (data == nullptr || size <= 0) return 0;
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] < 0) count++;
        }
        return count;
    }

    __declspec(dllexport) const char* stats_version() {
        return "Statistics DLL version 1.0";
    }
}
