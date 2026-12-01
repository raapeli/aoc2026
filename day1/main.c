#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct entry {
  ssize_t number;
  ssize_t count;
};

typedef struct entry Entry;

static int comp(const void *a, const void *b) {
  const Entry *l = a;
  const Entry *r = b;

  return (l->count < r->count) - (l->count > r->count);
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
  Entry map[1000] = {};
  long num;

  // get freqs
  while (getline(&line, &capacity, fd) != -1) {
    num = strtol(line, NULL, 10);
    map[num].number = num;
    map[num].count += 1;
  }

  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }
  free(line);

  // qsort
  size_t n = 0;
  for (size_t i = 0; i < 1000; ++i) {
    if (map[i].count > 0) {
      map[n++] = map[i];
    }
  }

  qsort(map, n, sizeof(Entry), comp);

  long res1 = 1;
  long res2 = 1;

  for (int i = 0; i < 3; i++) {
    res1 *= map[i].number;
    res2 *= map[n - 1 - i].number;
    printf("Res1: %ld  Res2: %ld\n", res1, res2);
  }

  fclose(fd);
  return 0;
}
