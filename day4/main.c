#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int can_print(const char *s, size_t n, size_t p) {
  char seen[p];

  for (size_t r = 0; r < p; r++) {
    seen[r] = '?';
  }

  for (size_t i = 0; i < n; i++) {
    size_t r = i % p;

    char c = s[i];
    if (c == '?')
      continue;

    if (seen[r] == '?') {
      seen[r] = c;
    } else if (seen[r] != c) {
      return 0;
    }
  }
  return 1;
}

size_t shortest_period_len(const char *s) {

  size_t n = strlen(s);

  if (n == 0)
    return 0;

  for (size_t p = 1; p <= n; p++) {
    if (can_print(s, n, p))
      return p;
  }
  return n;
}

int main() {
  const char *path = "./input2";

  FILE *fd;

  if (!(fd = fopen(path, "r"))) {
    perror(path);
    return errno;
  }

  char *line = NULL;
  size_t capacity = 0;
  size_t sum = 0;

  while (getline(&line, &capacity, fd) != -1) {
    size_t len = strlen(line);

    if (len > 0 && line[len - 1] == '\n')
      line[len - 1] = '\0';

    sum += shortest_period_len(line);
  }

  printf("%zu", sum);
  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  free(line);
  fclose(fd);
  return 0;
}
