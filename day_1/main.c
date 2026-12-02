#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXN 1000

int main(void) {
  int maxA = INT_MIN, maxAIdx = -1;
  int maxB = INT_MIN, maxBIdx = -1;
  int maxC = INT_MIN, maxCIdx = -1;

  int minA = INT_MAX, minAIdx = -1;
  int minB = INT_MAX, minBIdx = -1;
  int minC = INT_MAX, minCIdx = -1;

  FILE *fp = fopen("./input.txt", "r");

  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  int x;
  int V[MAXN] = {0};

  while (fscanf(fp, "%d", &x) == 1) {
    if (x < 0 || x >= MAXN) {
      fprintf(stderr, "ID fuori range: %d\n", x);
      fclose(fp);
      return EXIT_FAILURE;
    }
    V[x]++;
  }

  fclose(fp);

  for (int i = 0; i < MAXN; i++) {
    if (V[i] == 0)
      continue;

    if (V[i] > maxA) {
      maxC = maxB;
      maxCIdx = maxBIdx;
      maxB = maxA;
      maxBIdx = maxAIdx;
      maxA = V[i];
      maxAIdx = i;
    } else if (V[i] > maxB) {
      maxC = maxB;
      maxCIdx = maxBIdx;
      maxB = V[i];
      maxBIdx = i;
    } else if (V[i] > maxC) {
      maxC = V[i];
      maxCIdx = i;
    }

    if (V[i] < minA) {
      minC = minB;
      minCIdx = minBIdx;
      minB = minA;
      minBIdx = minAIdx;
      minA = V[i];
      minAIdx = i;
    } else if (V[i] < minB) {
      minC = minB;
      minCIdx = minBIdx;
      minB = V[i];
      minBIdx = i;
    } else if (V[i] < minC) {
      minC = V[i];
      minCIdx = i;
    }
  }

  printf("%lld\n", (long long)maxAIdx * maxBIdx * maxCIdx);
  printf("%lld\n", (long long)minAIdx * minBIdx * minCIdx);

  return 0;
}