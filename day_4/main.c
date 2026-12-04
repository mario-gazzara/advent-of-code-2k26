#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long get_file_size(FILE *fp) {
    if (fseek(fp, 0, SEEK_END) != 0) {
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

char *create_dynamic_buf(long size) {
    char *buf = malloc((size_t)size + 1);

    if (buf == NULL) {
        perror("malloc");
        return NULL;
    }

    return buf;
}

size_t read_all(char *buf, FILE *fp) {
    size_t n = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n' || c == '\r')
            continue;

        buf[n++] = (char)c;
    }

    buf[n] = '\0';

    return n;
}

size_t find_min_instructions(const char *v, char *ls) {
    size_t n = strlen(v);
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

        if (!conflict) {
            return d;
        }
    }

    return n;
}

int main(void) {
    FILE *fp = fopen("./input.txt", "r");

    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    size_t s = 0;
    long size = get_file_size(fp);

    if (size == -1) {
        perror("fsekk");
        fclose(fp);
        return EXIT_FAILURE;
    }

    char *buf = create_dynamic_buf(size);

    if (buf == NULL) {
        fclose(fp);
        return EXIT_FAILURE;
    }

    size_t n = read_all(buf, fp);

    fclose(fp);

    char *ls = malloc(n > 0 ? n : 1);

    if (ls == NULL) {
        perror("malloc");
        free(buf);
        return EXIT_FAILURE;
    }

    s = find_min_instructions(buf, ls);

    printf("%zu\n", s);

    free(ls);
    free(buf);
    return EXIT_SUCCESS;
}
