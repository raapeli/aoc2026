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

  while (fread(&ch, sizeof(char), n, fd) == n) {
    switch (ch) {
    case 'r':
      if (curr == 0) {
        distance += 6;
      } else {
        distance += (6 - curr);
      }
      curr = 0;
      break;
    case 'o':
      if (curr == 0) {
        distance += 1;
      } else {
        distance += (6 - (curr - 1));
      }
      curr = 1;
      break;
    case 'y':
      if (curr < 2) {
        distance += (2 - curr);
      } else {
        distance += (6 - (curr - 2));
      }
      curr = 2;
      break;
    case 'g':
      if (curr < 3) {
        distance += (3 - curr);
      } else {
        distance += (6 - (curr - 3));
      }
      curr = 3;
      break;
    case 'b':
      if (curr < 4) {
        distance += (4 - curr);
      } else {
        distance += (6 - (curr - 4));
      }
      curr = 4;
      break;
    case 'v':
      if (curr < 5) {
        distance += (5 - curr);
      } else {
        distance += (6 - (curr - 5));
      }
      curr = 5;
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

  printf("Total distance is: %zu\n", distance);

  fclose(fd);
  return 0;
}
