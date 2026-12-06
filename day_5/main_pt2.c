#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OPS 100
#define MAX_TOKEN 32
#define MAX_DISPLAY 9999
#define CAP 10000

typedef enum { OP_APPEND, OP_MUL, OP_DIV, OP_REPLACE, OP_OCT, OP_BKSP } OpType;

typedef struct {
    OpType type;
    int a;
    int b;
} Op;

typedef int (*ApplyFn)(int value, const Op *op);

long long append(long long a, long long b) {
    if (a == 0)
        return b;

    long long p = 10;

    while (p <= b) {
        p *= 10;
    }

    return a * p + b;
}

long long multiply(long long a, long long b) { return a * b; }

long long floor_div(long long a, long long b) {
    long long q = a / b;
    if (a % b != 0 && ((a < 0) != (b < 0)))
        q--;
    return q;
}

long long replace_digits(int value, int a, int b) {
    char str[16], str_a[16], str_b[16], out[256];

    snprintf(str, sizeof str, "%d", value);
    snprintf(str_a, sizeof str_a, "%d", a);
    snprintf(str_b, sizeof str_b, "%d", b);

    size_t len_a = strlen(str_a), len_b = strlen(str_b), pos = 0;
    const char *p = str;

    while (*p) {
        if (strncmp(p, str_a, len_a) == 0) {
            memcpy(out + pos, str_b, len_b);
            pos += len_b;
            p += len_a;
        } else {
            out[pos++] = *p++;
        }
    }
    out[pos] = '\0';

    return strtoll(out, NULL, 10);
}

long long to_octal_digits(long long value) {
    long long result = 0, place = 1;

    while (value > 0) {
        result += (value % 8) * place;
        value /= 8;
        place *= 10;
    }
    return result;
}

long long remove_last_digit(long long value) { return value / 10; }

int parse_op(const char *token, Op *op) {
    size_t len = strlen(token);

    if (len < 3 || token[0] != '[' || token[len - 1] != ']')
        return 0;

    *op = (Op){0};

    const char *in = token + 1;

    if (strcmp(token, "[oct]") == 0) {
        op->type = OP_OCT;
    } else if (strcmp(token, "[bksp]") == 0) {
        op->type = OP_BKSP;
    } else if (in[0] == '*') {
        op->type = OP_MUL;
        op->a = atoi(in + 1);
    } else if (in[0] == '/') {
        op->type = OP_DIV;
        op->a = atoi(in + 1);
    } else if (strstr(in, "->") != NULL) {
        op->type = OP_REPLACE;
        sscanf(in, "%d->%d", &op->a, &op->b);
    } else {
        op->type = OP_APPEND;
        op->a = atoi(in);
    }

    return 1;
}

int apply_op(int value, const Op *op) {
    long long result = value;

    switch (op->type) {
    case OP_APPEND:
        result = append(value, op->a);
        break;
    case OP_MUL:
        result = multiply(value, op->a);
        break;
    case OP_DIV:
        result = floor_div(value, op->a);
        break;
    case OP_REPLACE:
        result = replace_digits(value, op->a, op->b);
        break;
    case OP_OCT:
        result = to_octal_digits(value);
        break;
    case OP_BKSP:
        result = remove_last_digit(value);
        break;
    }

    // more than four digits: the button does nothing
    if (result > MAX_DISPLAY)
        return value;

    return (int)result;
}

void visit(int s, bool *visited, const Op *ops, int n) {
    int stack[CAP];
    int top = 0;

    stack[top++] = s;

    while (top > 0) {
        int u = stack[--top];

        for (int i = 0; i < n; i++) {
            int v = apply_op(u, &ops[i]);

            if (visited[v])
                continue;

            stack[top++] = v;
            visited[v] = true;
        }
    }
}

int main(void) {
    FILE *fp = fopen("./input.txt", "r");
    Op ops[MAX_OPS];

    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char token[MAX_TOKEN];
    int n = 0;

    while (n < MAX_OPS && fscanf(fp, "%31s", token) == 1) {
        if (parse_op(token, &ops[n]))
            n++;
        else
            fprintf(stderr, "invalid token: %s\n", token);
    }

    fclose(fp);

    bool visited[MAX_DISPLAY + 1] = {false};

    visit(0, visited, ops, n);
    int s = 0;

    for (int i = 0; i < MAX_DISPLAY + 1; i++) {
        if (!visited[i])
            continue;

        s += i;
    }

    printf("%d\n", s);

    return EXIT_SUCCESS;
}