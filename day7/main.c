#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

enum command { AT, FROM, BETWEEN };

struct instruction {
  char *id;
  enum command type;
  char *neighs;
  size_t n_count;
  int x;
  int y;
};

typedef struct instruction Inst;

void find_pos(Inst *insts, size_t ilen, size_t ind) {
  Inst *cur = &insts[ind];

  switch (cur->type) {
  case AT:
    return;
  case FROM: {
    int nind = 0;
    for (nind; nind < ilen; nind++) {
      if (strcmp(insts[nind].id, cur->neighs) == 0) {
        break;
      }
    }
    find_pos(insts, ilen, nind);
    cur->x = insts[nind].x + cur->x;
    cur->y = insts[nind].y + cur->y;
    cur->type = AT;
    return;
  }
  case BETWEEN: {
    int n1 = ilen, n2 = ilen;
    char *fir = strtok(cur->neighs, "|");
    char *sec = strtok(NULL, "\n");
    for (int i = 0; i < ilen; i++) {
      if (strcmp(fir, insts[i].id) == 0) {
        n1 = i;
      } else if (strcmp(sec, insts[i].id) == 0) {
        n2 = i;
      }
    }
    if (n1 == ilen || n2 == ilen) {
      fprintf(stderr, "ERROR: Did not find %s:%d or %s:%d with ilen %d\n", fir,
              n1, sec, n2, ilen);
    }
    find_pos(insts, ilen, n1);
    find_pos(insts, ilen, n2);
    int x = (insts[n1].x + insts[n2].x) / 2,
        y = (insts[n1].y + insts[n2].y) / 2;
    cur->x = x;
    cur->y = y;
    cur->type = AT;
    return;
  }
  }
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
  Inst insts[10000];
  size_t ilen = 0;

  while (getline(&line, &capacity, fd) != -1) {
    char *id = malloc(sizeof(char) * 100);
    strcpy(id, strtok(line, " \t\r\n"));
    char *comm = strtok(NULL, " \t\r\n");
    if (comm == NULL) {
      fprintf(stderr, "Missing command after %s", id);
      continue;
    }
    if (strcmp(comm, "is") == 0) {
      char *next = strtok(NULL, " ");
      if (strcmp(next, "at") == 0) {
        insts[ilen++] = (Inst){id,
                               AT,
                               NULL,
                               0,
                               strtol(strtok(NULL, ","), NULL, 10),
                               strtol(strtok(NULL, ","), NULL, 10)};
        continue;
      }
      if (strcmp(next, "between") == 0) {
        char *first = strtok(NULL, " ");
        strtok(NULL, " ");
        char *sec = strtok(NULL, " \n");

        char *ng = malloc(sizeof(char) * 5000);
        ng[0] = '\0';
        strcat(ng, first);
        strcat(ng, "|");
        strcat(ng, sec);
        insts[ilen++] = (Inst){id, BETWEEN, ng, 2, 0, 0};
        continue;
      }
      // FROM
      strtok(NULL, " ");
      char *neigh = strtok(NULL, " \n");
      insts[ilen] = (Inst){id,
                           FROM,
                           malloc(sizeof(char) * 5000),
                           1,
                           strtol(strtok(next, ","), NULL, 10),
                           strtol(strtok(NULL, " "), NULL, 10)};
      strcpy(insts[ilen].neighs, neigh);
      ilen++;
      continue;
    }
  }

  for (int i = 0; i < ilen; i++) {
    if (strcmp(insts[i].id, "SHOVEL") == 0) {
      find_pos(insts, ilen, i);
      printf("SHOVEL: x: %d, y: %d", insts[i].x, insts[i].y);
      break;
    }
  }
  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  fclose(fd);
  return 0;
}
