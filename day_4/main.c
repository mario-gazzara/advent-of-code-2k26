#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long get_file_size(FILE *fp) {
    if (fseek(fp, 0, SEEK_END) != 0) {
        perror("fseek");
        return -1;
    }

    long size = ftell(fp);

    if (size < 0) {
        perror("ftell");
        return -1;
    }

    rewind(fp);
    return size;
}

size_t find_min_instructions(const char *v, size_t n, char *ls) {
    for (size_t d = 1; d <= n; d++) {
        memset(ls, 0, d);
        int conflict = 0;

        for (size_t i = 0; i < n; i++) {
            if (v[i] == '?')
                continue;

            size_t k = i % d;

            if (ls[k] == 0)
                ls[k] = v[i];
            else if (ls[k] != v[i]) {
                conflict = 1;
                break;
            }
        }

        if (!conflict)
            return d;
    }

    return n;
}

size_t remove_newlines(char *buf, size_t n) {
    size_t j = 0;

    for (size_t i = 0; i < n; i++) {
        if (buf[i] != '\n' && buf[i] != '\r')
            buf[j++] = buf[i];
    }

    buf[j] = '\0';
    return j;
}

int main(void) {
    FILE *fp = fopen("./input.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    long size = get_file_size(fp);
    if (size < 0) {
        fclose(fp);
        return EXIT_FAILURE;
    }

    char *buf = malloc((size_t)size + 1);
    if (buf == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    size_t n = fread(buf, 1, (size_t)size, fp);
    if (ferror(fp)) {
        perror("fread");
        free(buf);
        fclose(fp);
        return EXIT_FAILURE;
    }
    fclose(fp);
    buf[n] = '\0';

    char *ls = malloc(n > 0 ? n : 1);
    if (ls == NULL) {
        perror("malloc");
        free(buf);
        return EXIT_FAILURE;
    }

    size_t p1 = 0;
    size_t start = 0;
    for (size_t i = 0; i <= n; i++) {
        if (i == n || buf[i] == '\n' || buf[i] == '\r') {
            if (i > start)
                p1 += find_min_instructions(buf + start, i - start, ls);
            start = i + 1;
        }
    }

    size_t m = remove_newlines(buf, n);
    size_t p2 = find_min_instructions(buf, m, ls);

    printf("%zu\n%zu\n", p1, p2);

    free(ls);
    free(buf);
    return EXIT_SUCCESS;
}