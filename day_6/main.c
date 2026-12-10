#include <stdio.h>
#include <stdlib.h>

#define MAXID 4096

typedef struct {
    int neighbors[4]; /* ID dei vicini */
    int cnt;          /* numero di vicini, non cambia */
    int deg;          /* vicini ancora presenti, usato dalla parte 1 */
    int deleted;      /* usato dalla parte 1 */
    int placed;       /* usato dalla parte 2 */
    int x, y;         /* posizione nella griglia, parte 2 */
} Node;

/* punti di riferimento della parte 2 e luce richiesta */
static const int REF_ID[3] = {1, 2, 3};
static const int REF_X[3] = {47, 29, 56};
static const int REF_Y[3] = {30, 59, 35};
#define QUERY_ID 2026

/* ---------- parsing ---------- */

int add_edge(Node *nodes, long u, long v) {
    if (nodes[u].cnt >= 4 || nodes[v].cnt >= 4) {
        fprintf(stderr, "piu' di 4 vicini per %ld o %ld\n", u, v);
        return -1;
    }

    nodes[u].neighbors[nodes[u].cnt++] = (int)v;
    nodes[v].neighbors[nodes[v].cnt++] = (int)u;
    nodes[u].deg++;
    nodes[v].deg++;

    return 0;
}

int check_id(long id, int *max_id) {
    if (id < 0 || id >= MAXID) {
        fprintf(stderr, "ID fuori range: %ld\n", id);
        return -1;
    }

    if (id > *max_id)
        *max_id = (int)id;

    return 0;
}

int parse_line(const char *line, Node *nodes, int *max_id) {
    char *end;

    long u = strtol(line, &end, 10);

    if (end == line || *end != '-')
        return 0;

    if (check_id(u, max_id) != 0)
        return -1;

    const char *p = end + 1;

    for (;;) {
        long v = strtol(p, &end, 10);

        if (end == p)
            break;

        if (check_id(v, max_id) != 0 || add_edge(nodes, u, v) != 0)
            return -1;

        if (*end != ',')
            break;

        p = end + 1;
    }

    return 0;
}

/* ---------- parte 1 ---------- */

int find_center(Node *nodes, int max_id) {
    static int to_remove[MAXID];
    int remaining = 0;

    for (int i = 0; i <= max_id; i++) {
        if (nodes[i].cnt == 0)
            nodes[i].deleted = 1;
        else
            remaining++;
    }

    while (remaining > 1) {
        int k = 0;

        for (int i = 0; i <= max_id; i++)
            if (!nodes[i].deleted && nodes[i].deg < 4)
                to_remove[k++] = i;

        if (k == 0)
            return -1;

        for (int j = 0; j < k; j++) {
            Node *n = &nodes[to_remove[j]];
            n->deleted = 1;
            remaining--;

            for (int t = 0; t < n->cnt; t++)
                nodes[n->neighbors[t]].deg--;
        }
    }

    for (int i = 0; i <= max_id; i++)
        if (!nodes[i].deleted)
            return i;

    return -1;
}

/* ---------- parte 2, posizioni nella griglia ---------- */

int is_neighbor(const Node *nodes, int a, int b) {
    for (int t = 0; t < nodes[a].cnt; t++)
        if (nodes[a].neighbors[t] == b)
            return 1;

    return 0;
}

/* vicino in comune tra a e b diverso da exclude, se only_placed solo tra quelli
   piazzati, -1 se non c'e' */
int common_neighbor(const Node *nodes, int a, int b, int exclude,
                    int only_placed) {
    for (int t = 0; t < nodes[a].cnt; t++) {
        int c = nodes[a].neighbors[t];

        if (c == exclude)
            continue;

        if (only_placed && !nodes[c].placed)
            continue;

        if (is_neighbor(nodes, b, c))
            return c;
    }

    return -1;
}

void place(Node *nodes, int id, int x, int y) {
    nodes[id].x = x;
    nodes[id].y = y;
    nodes[id].placed = 1;
}

/* prova a piazzare n, vicino del nodo p gia' piazzato, restituisce 1 se ci
 * riesce */
int try_place(Node *nodes, int p, int n) {
    const Node *P = &nodes[p];

    /* caso 1, quarto angolo: n ha un altro vicino piazzato x che con p forma un
     * angolo */
    for (int t = 0; t < nodes[n].cnt; t++) {
        int x = nodes[n].neighbors[t];

        if (x == p || !nodes[x].placed)
            continue;

        int r = common_neighbor(nodes, p, x, n, 1);

        if (r >= 0) {
            place(nodes, n, P->x + nodes[x].x - nodes[r].x,
                  P->y + nodes[x].y - nodes[r].y);

            return 1;
        }
    }

    /* caso 2, prolungamento: r, p e n sono in fila */
    for (int t = 0; t < P->cnt; t++) {
        int r = P->neighbors[t];

        if (r == n || !nodes[r].placed)
            continue;

        if (common_neighbor(nodes, r, n, p, 0) < 0) {
            place(nodes, n, 2 * P->x - nodes[r].x, 2 * P->y - nodes[r].y);
            return 1;
        }
    }

    return 0;
}

/* assegna una posizione a ogni luce, restituisce 0 se ok, -1 se qualcosa non
 * torna */
int layout(Node *nodes, int max_id) {
    static int queue[MAXID];
    int head = 0, tail = 0;

    int a = -1;

    for (int i = 0; i <= max_id; i++)
        if (nodes[i].cnt == 2) {
            a = i;
            break;
        }

    if (a < 0)
        return -1;

    int b = nodes[a].neighbors[0];
    int c = nodes[a].neighbors[1];

    int d = common_neighbor(nodes, b, c, a, 0);
    if (d < 0)
        return -1;

    place(nodes, a, 0, 0);
    place(nodes, b, 1, 0);
    place(nodes, c, 0, 1);
    place(nodes, d, 1, 1);

    queue[tail++] = b;
    queue[tail++] = c;
    queue[tail++] = d;

    while (head < tail) {
        int p = queue[head++];
        for (int t = 0; t < nodes[p].cnt; t++) {
            int n = nodes[p].neighbors[t];
            if (nodes[n].placed)
                continue;
            if (try_place(nodes, p, n))
                queue[tail++] = n;
        }
    }

    for (int i = 0; i <= max_id; i++)
        if (nodes[i].cnt > 0 && !nodes[i].placed) {
            fprintf(stderr, "luce %d non piazzata\n", i);
            return -1;
        }
    return 0;
}

/* ---------- parte 2, orientamento ---------- */

void transform(int x, int y, int rot, int flip, int *ox, int *oy) {
    if (flip)
        x = -x;

    for (int i = 0; i < rot; i++) {
        int tmp = x;
        x = -y;
        y = tmp;
    }

    *ox = x;
    *oy = y;
}

int orient(const Node *nodes, int *qx, int *qy) {
    for (int flip = 0; flip < 2; flip++) {
        for (int rot = 0; rot < 4; rot++) {
            int x1, y1, x2, y2, x3, y3;

            transform(nodes[REF_ID[0]].x, nodes[REF_ID[0]].y, rot, flip, &x1,
                      &y1);

            transform(nodes[REF_ID[1]].x, nodes[REF_ID[1]].y, rot, flip, &x2,
                      &y2);

            transform(nodes[REF_ID[2]].x, nodes[REF_ID[2]].y, rot, flip, &x3,
                      &y3);

            /* spostamento che porta la luce 1 sul suo punto */
            int dx = REF_X[0] - x1;
            int dy = REF_Y[0] - y1;

            if (x2 + dx == REF_X[1] && y2 + dy == REF_Y[1] &&
                x3 + dx == REF_X[2] && y3 + dy == REF_Y[2]) {
                int x, y;
                transform(nodes[QUERY_ID].x, nodes[QUERY_ID].y, rot, flip, &x,
                          &y);
                *qx = x + dx;
                *qy = y + dy;
                return 0;
            }
        }
    }
    return -1;
}

/* ---------- main ---------- */

int main(void) {
    FILE *fp = fopen("./input.txt", "r");

    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    static Node nodes[MAXID];
    int max_id = -1;

    char line[1024];

    while (fgets(line, sizeof line, fp) != NULL) {
        if (parse_line(line, nodes, &max_id) != 0) {
            fclose(fp);
            return EXIT_FAILURE;
        }
    }

    fclose(fp);

    int center = find_center(nodes, max_id);

    if (center < 0) {
        fprintf(stderr, "griglia non valida\n");
        return EXIT_FAILURE;
    }

    printf("%d\n", center);

    if (layout(nodes, max_id) != 0) {
        fprintf(stderr, "impossibile ricostruire la griglia\n");
        return EXIT_FAILURE;
    }

    int qx, qy;

    if (QUERY_ID > max_id || orient(nodes, &qx, &qy) != 0) {
        fprintf(stderr, "nessuna orientazione valida\n");
        return EXIT_FAILURE;
    }

    printf("%d,%d\n", qx, qy);

    return EXIT_SUCCESS;
}