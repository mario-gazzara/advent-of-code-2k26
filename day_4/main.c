#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 256

long get_file_size(FILE *fp) {
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(fp);
        return -1;
    }

    long size = ftell(fp);

    if (size < 0) {
        perror("ftell");
        fclose(fp);
        return -1;
    }

    rewind(fp);

    return size;
}

char *create_dynamic_buf(FILE *fp, long size) {
    char *buf = malloc((size_t)size + 1);

    if (buf == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    return buf;
}

int read_all(char *buf, FILE *fp) {
    size_t n = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n' || c == '\r')
            continue;

        buf[n++] = (char)c;
    }

    buf[n] = '\0';
    fclose(fp);

    return n;
}

int find_min_instructions(const char *v, int n) {
    char ls[n];

    for (int d = 1; d <= n; d++) {
        memset(ls, 0, d);
        int conflict = 0;

        for (int i = 0; i < n; i++) {
            if (v[i] == '?')
                continue;

            int k = i % d;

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

int main(void) {
    FILE *fp = fopen("./input.txt", "r");

    long size = get_file_size(fp);
    char *buf = create_dynamic_buf(fp, size);
    int n = read_all(buf, fp);

    int s = 0;

    s = find_min_instructions(buf, n);

    printf("%d\n", s);

    return 0;
}
