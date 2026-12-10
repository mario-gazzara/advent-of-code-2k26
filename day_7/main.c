#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 1009

typedef enum { IS_AT, IS_FROM, IS_BETWEEN } OpType;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    OpType op;
    int A;
    int B;
    Point point;
} Directions;

typedef struct Node {
    int key;
    Directions dirs;
    struct Node *next;
} Node;

/* Genera un numero intero convertendo la stringa nella sua rappresentazione in
 * base 27. Essendo che s è al massimo 6 caratteri lunga, allora la funzione di
 hash tornerà un numero che potrà essere al massimo 27^6=387420489 e ci entra
 già benissimo in un intero normale */
int name_to_key(const char *s) {
    int h = 0;

    while (*s >= 'A' && *s <= 'Z') {
        h = h * 27 + (*s - 'A' + 1);
        s++;
    }

    return h;
}

int hash(int key) { return key % TABLE_SIZE; }

static Node *hash_t[TABLE_SIZE];

/* primo nodo con quella chiave, NULL se non ce ne sono */
Node *ht_first(int key) {
    for (Node *n = hash_t[hash(key)]; n != NULL; n = n->next)
        if (n->key == key)
            return n;

    return NULL;
}

/* nodo successivo a prev con la stessa chiave, NULL se non ce ne sono altri */
Node *ht_next(const Node *prev) {
    for (Node *n = prev->next; n != NULL; n = n->next)
        if (n->key == prev->key)
            return n;

    return NULL;
}
Node *ht_insert(int key, Directions dirs) {
    int idx = hash(key);

    Node *n = malloc(sizeof *n);

    if (n == NULL)
        return NULL;

    n->key = key;
    n->dirs = dirs;
    n->next = hash_t[idx];
    hash_t[idx] = n;

    return n;
}

int ht_find_refs(int key, Node **out, int max) {
    int k = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        for (Node *n = hash_t[i]; n != NULL; n = n->next) {
            int in_a = (n->dirs.op == IS_FROM || n->dirs.op == IS_BETWEEN) &&
                       n->dirs.A == key;

            int in_b = n->dirs.op == IS_BETWEEN && n->dirs.B == key;

            if (in_a || in_b) {
                if (k < max)
                    out[k] = n;

                k++;
            }
        }
    }
    return k;
}

void ht_free(void) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *n = hash_t[i];

        while (n != NULL) {
            Node *next = n->next; /* salvo il successivo prima di liberare */
            free(n);
            n = next;
        }

        hash_t[i] = NULL;
    }
}

/* riconverte una chiave in base 27 nel nome, out deve avere almeno 7 caratteri
 */
void key_to_name(int key, char *out) {
    char tmp[7];
    int n = 0;

    while (key > 0 && n < 6) {
        tmp[n++] =
            (char)('A' + key % 27 - 1); /* ultima cifra = ultima lettera */
        key /= 27;
    }
    for (int i = 0; i < n; i++)
        out[i] = tmp[n - 1 - i]; /* le cifre escono al contrario */
    out[n] = '\0';
}

void print_node(const Node *n) {
    char name[7], a[7], b[7];
    key_to_name(n->key, name);

    switch (n->dirs.op) {
    case IS_AT:
        printf("%s is at %d,%d\n", name, n->dirs.point.x, n->dirs.point.y);
        break;
    case IS_FROM:
        key_to_name(n->dirs.A, a);
        printf("%s is %+d,%+d from %s\n", name, n->dirs.point.x,
               n->dirs.point.y, a);
        break;
    case IS_BETWEEN:
        key_to_name(n->dirs.A, a);
        key_to_name(n->dirs.B, b);
        printf("%s is between %s and %s\n", name, a, b);
        break;
    }
}

/* interpreta una riga e la inserisce nella tabella,
   restituisce 0 se ok o se la riga va saltata, -1 se l'allocazione fallisce */
int parse_line(const char *line) {
    char name[7], a[7], b[7];
    int x, y;
    Directions d = {0};

    if (sscanf(line, "%6[A-Z] is at %d,%d", name, &x, &y) == 3) {
        d.op = IS_AT;
        d.point = (Point){x, y};
    } else if (sscanf(line, "%6[A-Z] is %d,%d from %6[A-Z]", name, &x, &y, a) ==
               4) {
        d.op = IS_FROM;
        d.point = (Point){x, y};
        d.A = name_to_key(a);
    } else if (sscanf(line, "%6[A-Z] is between %6[A-Z] and %6[A-Z]", name, a,
                      b) == 3) {
        d.op = IS_BETWEEN;
        d.A = name_to_key(a);
        d.B = name_to_key(b);
    } else {
        return 0; /* riga vuota o non riconosciuta */
    }

    if (ht_insert(name_to_key(name), d) == NULL) {
        perror("malloc");
        return -1;
    }

    return 0;
}

/* legge tutte le righe del file nella tabella, restituisce 0 se ok, -1 in caso
 * di errore */
int load_input(FILE *fp) {
    char line[128];

    while (fgets(line, sizeof line, fp) != NULL)
        if (parse_line(line) != 0)
            return -1;

    return 0;
}

Directions *get_directions(int key) {
    Node *n = ht_first(key);

    if (n == NULL)
        return NULL;

    return &n->dirs;
}

Point solve(Directions *s) {
    if (s->op == IS_AT) {
        return s->point;
    }

    if (s->op == IS_BETWEEN) {
        Point a = solve(get_directions(s->A));
        Point b = solve(get_directions(s->B));

        return (Point){(a.x + b.x) / 2, (a.y + b.y) / 2};
    }

    // Altrimenti è IS_FROM
    Point a = solve(get_directions(s->A));
    return (Point){a.x + s->point.x, a.y + s->point.y};
}

int main(void) {
    FILE *fp = fopen("./input.txt", "r");

    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    if (load_input(fp) != 0) {
        ht_free();
        fclose(fp);
        return EXIT_FAILURE;
    }

    Directions *ss = get_directions(name_to_key("SHOVEL"));
    Directions *sx = get_directions(name_to_key("X"));

    if (ss == NULL || sx == NULL) {
        fprintf(stderr, "SHOVEL e/o X non trovati\n");
        ht_free();
        fclose(fp);
        return EXIT_FAILURE;
    }

    Point res = solve(ss);
    Point ress = solve(sx);

    printf("the SHOVEL is at %d,%d.\n", res.x, res.y);
    printf("the X is at %d,%d.\n", ress.x, ress.y);
}