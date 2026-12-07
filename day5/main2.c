#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

enum Operation { APPEND, TIMES, DIV, REP, OCT, BKSP };

struct button {
  enum Operation op;
  char value;
  char bef;
};

typedef struct button But;

void recurse(int *seen, char *disp, But *buttons, size_t but_size) {
  for (int i = 0; i < but_size; i++) {
    char ldisp[8] = "0";
    strcpy(ldisp, disp);
    int len = strlen(ldisp);
    But but1 = buttons[i];
    switch (but1.op) {
    case APPEND:
      if (ldisp[0] == '0') {
        ldisp[0] = but1.value;
      } else {
        ldisp[len++] = but1.value;
        ldisp[len] = '\0';
      }
      break;
    case TIMES:
      if (ldisp[0] != '0') {
        long base = strtol(&ldisp[0], NULL, 10);
        long times = strtol(&but1.value, NULL, 10);
        snprintf(ldisp, sizeof(ldisp), "%ld", base * times);
        len = strlen(ldisp);
      }
      break;
    case DIV:
      if (ldisp[0] != '0') {
        long base = strtol(&ldisp[0], NULL, 10);
        long divisor = strtol(&but1.value, NULL, 10);
        snprintf(ldisp, sizeof(ldisp), "%ld", base / divisor);
        len = strlen(ldisp);
      }
      break;
    case OCT:
      if (ldisp[0] != '0') {
        long base = strtol(&ldisp[0], NULL, 10);
        snprintf(ldisp, sizeof(ldisp), "%lo", base);
        len = strlen(ldisp);
      }
      break;
    case REP: {
      char *c = ldisp;
      while (*c != '\0') {
        if (*c == but1.bef)
          *c = but1.value;
        c++;
      }
      break;
    }
    case BKSP:
      if (len == 1) {
        strcpy(ldisp, "0\0");
        int len = 1;
      } else {
        ldisp[--len] = '\0';
      }
      break;
    }
    long num = strtol(ldisp, NULL, 10);
    if (num >= 0 && num < 10000 && !seen[num]) {
      seen[num] = 1;
      recurse(seen, ldisp, buttons, but_size);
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

  char *c = NULL;
  size_t capacity = 0;
  c = malloc(1000 * sizeof(char));
  But buttons[100] = {};
  int in = 0;
  int seen[10000] = {};

  while (fread(c, sizeof(char), 1, fd) == 1) {
    if (*c == '[') {
      fread(c, sizeof(char), 1, fd);
      switch (*c) {
      case '*':
        fread(c, sizeof(char), 1, fd);
        buttons[in] = (But){.op = TIMES, .value = *c};
        in++;
        break;
      case '/':
        fread(c, sizeof(char), 1, fd);
        buttons[in] = (But){.op = DIV, .value = *c};
        in++;
        break;
      case 'o':
        buttons[in] = (But){.op = OCT, .value = 0};
        in++;
        break;
      case 'b':
        buttons[in] = (But){.op = BKSP, .value = 0};
        in++;
        break;
      default: {
        char cur = *c;
        fread(c, sizeof(char), 1, fd);
        if (*c == '-') {
          fread(c, sizeof(char), 1, fd);
          fread(c, sizeof(char), 1, fd);
          buttons[in] = (But){.op = REP, .value = *c, .bef = cur};
          in++;
        } else {
          buttons[in] = (But){.op = APPEND, .value = cur};
          in++;
        }
      }
      }
    }
  }

  // Try out all the buttons
  char disp[8] = "0";
  seen[0] = 1;
  recurse(seen, disp, buttons, in);

  int sum = 0;
  for (int i = 0; i < 10000; i++) {
    if (seen[i] == 1)
      sum += i;
  }

  printf("Sum: %d", sum);

  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  free(c);
  fclose(fd);
  return 0;
}
