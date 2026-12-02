#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int dist(int c, int t) { return (t - c + 5) % 6 + 1; }

static const char COLORS[] = "roygbv";

int main(void) {
  int counts[6] = {0};
  FILE *fp = fopen("./input.txt", "r");

  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  int c;
  int cur = 0;
  int s1 = 0;
  int s2 = 0;

  while ((c = fgetc(fp)) != EOF) {
    const char *p = c != '\0' ? strchr(COLORS, c) : NULL;

    if (p == NULL)
      continue;

    int t = (int)(p - COLORS);

    s1 += dist(cur, t);
    cur = t;

    counts[t]++;
  }

  fclose(fp);

  cur = 0;
  for (int i = 0; i < 6; i++) {
    int t = (6 - i) % 6;
    if (counts[t] == 0)
      continue;

    s2 += dist(cur, t) + (counts[t] - 1) * 6;

    cur = t;
  }

  printf("%d\n", s1);
  printf("%d\n", s2);

  return 0;
}