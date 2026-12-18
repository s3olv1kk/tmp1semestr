#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>

extern long find_sig(const uint8_t *, long, const uint8_t *, long);
extern long scan_file(const char *, const uint8_t *, long);
extern long scan_dir(const char *, const uint8_t *, long);
extern long count_sig(const char *, const uint8_t *, long);

static const uint8_t SIGNATURE[] = {0xCA, 0xFE, 0xBA, 0xBE, 0x00, 0x01};

void report_result(const char *path, long result)
{
    if (result >= 0)
        printf("[DETECTED] %s (offset 0x%lx)\n", path, (unsigned long)result);
    else if (result == -1)
        printf("[clean] %s\n", path);
    else
        printf("[error] %s\n", path);
}

int main(int argc, char **argv)
{
    int count = argc == 3 && strcmp(argv[1], "--count") == 0;
    if (argc != 2 && !count) {
        fprintf(stderr, "Usage: %s <file|directory> or --count <file>\n", argv[0]);
        return 1;
    }
    const char *path = argv[argc - 1];
    struct stat st;
    if (stat(path, &st) != 0) {
        perror("stat");
        return 1;
    }
    long siglen = sizeof SIGNATURE;
    if (S_ISDIR(st.st_mode) && !count) {
        long n = scan_dir(path, SIGNATURE, siglen);
        if (n < 0) {
            fprintf(stderr, "Cannot scan directory\n");
            return 1;
        }
        printf("Infected files: %ld\n", n);
    } else if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "Expected a regular file\n");
        return 1;
    } else if (count) {
        long n = count_sig(path, SIGNATURE, siglen);
        if (n < 0) {
            report_result(path, n);
            return 1;
        }
        printf("Occurrences: %ld\n", n);
    } else {
        long result = scan_file(path, SIGNATURE, siglen);
        report_result(path, result);
    }
    return 0;
}
