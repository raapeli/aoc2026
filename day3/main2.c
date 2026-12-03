#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  const char *path = "./input";

  FILE *fd;

  if (!(fd = fopen(path, "r"))) {
    perror(path);
    return errno;
  }

  char *line = NULL;
  size_t capacity = 0;
  int tree[1000][1000] = {};
  int count = 0;
  int cols = 0;

  int row = 0;
  while (getline(&line, &capacity, fd) != -1) {
    int c = 0;
    while (line[c] != '\0') {
      if (line[c] == '#')
        tree[row][c] = 1;
      c++;
    }
    row++;
  }

  rewind(fd);
  getline(&line, &capacity, fd);
  fseek(fd, 0, SEEK_END);
  cols = strlen(line) - 1;
  printf("%d %d\n", row, cols);

  for (int r = 0; r < row; r++) {
    for (int c = 0; c < cols; c++) {
      if (tree[r][c] == 1) {
        int dr = 0, dc = 1;
        for (int restc = c + 1; restc < cols; restc++) {
          dr = 0;
          for (size_t restr = r; restr < row; restr++) {
            if (tree[restr][restc] == 1) {
              int dr = restr - r, dc = restc - c;
              if (restr + dc >= row || restc - dr < 0 || restr + dc - dr < 0 ||
                  restc - dr - dc < 0)
                continue;
              if (tree[restr + dc][restc - dr] == 1 &&
                  tree[restr + dc - dr][restc - dr - dc] == 1) {
                count++;
              }
            }
            dr++;
          }
          dc++;
        }
      }
    }
  }

  printf("Total: %d", count);
  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  fclose(fd);
  return 0;
}
