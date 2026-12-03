#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  const char *path = "./input";

  FILE *fd;

  if (!(fd = fopen(path, "r"))) {
    perror(path);
    return errno;
  }

  char ch = ' ';
  size_t capacity = 0;
  int n = 1;
  int curr = 0;
  size_t distance = 0;
  int count[6] = {0};

  while (fread(&ch, sizeof(char), n, fd) == n) {
    switch (ch) {
    case 'r':
      count[0] += 1;
      break;
    case 'o':

      count[1] += 1;
      break;
    case 'y':

      count[2] += 1;
      break;
    case 'g':

      count[3] += 1;
      break;
    case 'b':

      count[4] += 1;
      break;
    case 'v':

      count[5] += 1;
      break;
    case '\n':
      break;
    default:
      printf("Unknown char: %c", ch);
    }
  }

  if (!feof(fd)) {
    perror("Reading failed");
  }

  int tot = count[0] + count[1] + count[2] + count[3] + count[4] + count[5];
  for (int i = 0; i < tot; i++) {
    for (int j = 6; j >= 1; --j) {
      int next = (curr + j) % 6;

      if (count[next] > 0) {
        count[next] -= 1;
        distance += j;
        curr = next;
        break;
      }
    }
  }

  printf("Total distance is: %zu\n", distance);

  fclose(fd);
  return 0;
}
