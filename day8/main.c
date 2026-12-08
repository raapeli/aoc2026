#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static uint64_t len_after(uint64_t seedlen, uint64_t step) {
  return seedlen + step * (step + 1) / 2;
}

static char char_at(const char *seed, uint64_t seedlen, uint64_t pos) {
  while (pos > seedlen) {
    uint64_t lo = 1, hi = 1;
    while (len_after(seedlen, hi) < pos) {
      hi *= 2;
    }

    while (lo < hi) {
      uint64_t mid = lo + (hi - lo) / 2;
      if (len_after(seedlen, mid) < pos)
        lo = mid + 1;
      else
        hi = mid;
    }

    uint64_t d = pos - len_after(seedlen, lo - 1);
    pos = 2 * lo - d;
  }

  return seed[pos - 1];
}

int main() {
  const char *path = "./input";

  FILE *fd;

  if (!(fd = fopen(path, "r"))) {
    perror(path);
    return errno;
  }

  char *line = NULL;
  size_t capacity = 0;
  size_t strcap = 50;
  size_t stlen = 0;
  size_t start = 0;
  size_t pwlen = 0;

  getline(&line, &capacity, fd);
  strtok(line, " ");
  char *seed = strtok(NULL, " \n\r");
  char *base = malloc(sizeof(char) * 50);
  strcpy(base, seed);
  stlen = strlen(base);
  getline(&line, &capacity, fd);
  strtok(line, ":");
  start = strtol(strtok(NULL, "\n\r"), NULL, 10);
  getline(&line, &capacity, fd);
  strtok(line, ":");
  pwlen = strtol(strtok(NULL, "\n\r"), NULL, 10);

  size_t start2 = start + 100000000000000;
  printf("%zu\n", start2);

  uint64_t starts[] = {start, start2};
  for (size_t p = 0; p < 2; p++) {
    printf("Password %zu: ", p + 1);
    for (size_t j = 0; j < pwlen; j++) {
      putchar(char_at(base, stlen, starts[p] + j));
    }
    putchar('\n');
  }

  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  fclose(fd);
  return 0;
}
