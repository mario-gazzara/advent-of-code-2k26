#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TREE '#'

#define MAXR 200
#define MAXC 200

int main(void) {
    FILE *fp = fopen("./input.txt", "r");

    char grid[MAXR][MAXC + 2];
    int squares = 0;

    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    int rows = 0, cols = 0;

    while (rows < MAXR && fgets(grid[rows], sizeof grid[rows], fp) != NULL) {
        size_t len = strcspn(grid[rows], "\r\n");
        grid[rows][len] = '\0';
        cols = len;
        rows++;
    }

    fclose(fp);

    for (int i = 0; i < rows; i++) {
        for (int s = 0; s < cols; s++) {
            if (grid[i][s] != TREE)
                continue;

            for (int l = 1; i + l < rows; l++) {
                for (int d = 0; d < l; d++) {
                    int cr =
                        s + l - d; /* colonna dell'angolo in alto a destra */
                    int cl =
                        s - d; /* colonna dell'angolo in basso a sinistra */
                    if (cr >= cols || cl < 0)
                        continue;
                    if (grid[i + d][cr] == TREE &&
                        grid[i + l - d][cl] == TREE &&
                        grid[i + l][cr - d] == TREE)
                        squares++;
                }
            }
        }
    }

    printf("%d\n", squares);

    return 0;
}
