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
  int seen[1000] = {};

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
  for (int i = 0; i < in; i++) {
    char disp[10000] = "0";
    int len = 1;

    But but1 = buttons[i];
    switch (but1.op) {
    case APPEND:
      if (disp[0] == '0') {
        disp[0] = but1.value;
      } else {
        disp[len++] = but1.value;
        disp[len] = '\0';
      }
      break;
    case TIMES:
      if (disp[0] != '0') {
        long base = strtol(&disp[0], NULL, 10);
        long times = strtol(&but1.value, NULL, 10);
        snprintf(disp, sizeof(disp), "%ld", base * times);
        len = strlen(disp);
      }
      break;
    case DIV:
      if (disp[0] != '0') {
        long base = strtol(&disp[0], NULL, 10);
        long divisor = strtol(&but1.value, NULL, 10);
        snprintf(disp, sizeof(disp), "%ld", base / divisor);
        len = strlen(disp);
      }
      break;
    case OCT:
      if (disp[0] != '0') {
        long base = strtol(&disp[0], NULL, 10);
        snprintf(disp, sizeof(disp), "%lo", base);
        len = strlen(disp);
      }
      break;
    case REP: {
      char *c = disp;
      while (*c != '\0') {
        if (*c == but1.bef)
          *c = but1.value;
        c++;
      }
      break;
    }
    case BKSP:
      if (len == 1) {
        strcpy(disp, "0\0");
        int len = 1;
      } else {
        disp[--len] = '\0';
      }

      break;
    }
    seen[strtol(disp, NULL, 10)] = 1;
    for (int j = 0; j < in; j++) {
      But but2 = buttons[j];
      char disp2[10000] = "0";
      strcpy(disp2, disp);
      int len2 = len;
      switch (but2.op) {
      case APPEND:
        if (disp2[0] == '0') {
          disp2[0] = but2.value;
        } else {
          disp2[len2++] = but2.value;
          disp2[len2] = '\0';
        }
        break;
      case TIMES:
        if (disp2[0] != '0') {
          long base = strtol(&disp2[0], NULL, 10);
          long times = strtol(&but2.value, NULL, 10);
          snprintf(disp2, sizeof(disp2), "%ld", base * times);
          len2 = strlen(disp2);
        }
        break;
      case DIV:
        if (disp2[0] != '0') {
          long base = strtol(&disp2[0], NULL, 10);
          long divisor = strtol(&but2.value, NULL, 10);
          snprintf(disp2, sizeof(disp2), "%ld", base / divisor);
          len2 = strlen(disp2);
        }
        break;
      case OCT:
        if (disp2[0] != '0') {
          long base = strtol(&disp2[0], NULL, 10);
          snprintf(disp2, sizeof(disp2), "%lo", base);
          len2 = strlen(disp2);
        }
        break;
      case REP: {
        char *c = disp2;
        while (*c != '\0') {
          if (*c == but2.bef)
            *c = but2.value;
          c++;
        }
        break;
      }
      case BKSP:
        if (len2 == 1) {
          strcpy(disp2, "0\0");
          int len2 = 1;
        } else {
          disp2[--len2] = '\0';
        }
        break;
      }
      seen[strtol(disp2, NULL, 10)] = 1;
      printf("Op1: %d, val1: %c,\n Op2: %d, val2: %c, disp = %ld\n\n", but1.op,
             but1.value, but2.op, but2.value, strtol(disp2, NULL, 10));
      for (int k = 0; k < in; k++) {
        char disp3[10000] = "0";
        strcpy(disp3, disp2);
        int len3 = len2;
        But but3 = buttons[k];
        switch (but3.op) {
        case APPEND:
          if (disp3[0] == '0') {
            disp3[0] = but3.value;
          } else {
            disp3[len3++] = but3.value;
            disp3[len3] = '\0';
          }
          break;
        case TIMES:
          if (disp3[0] != '0') {
            long base = strtol(&disp3[0], NULL, 10);
            long times = strtol(&but3.value, NULL, 10);
            snprintf(disp3, sizeof(disp3), "%ld", base * times);
            len3 = strlen(disp3);
          }
          break;
        case DIV:
          if (disp3[0] != '0') {
            long base = strtol(&disp3[0], NULL, 10);
            long divisor = strtol(&but3.value, NULL, 10);
            snprintf(disp3, sizeof(disp3), "%ld", base / divisor);
            len3 = strlen(disp3);
          }
          break;
        case OCT:
          if (disp3[0] != '0') {
            long base = strtol(&disp3[0], NULL, 10);
            snprintf(disp3, sizeof(disp3), "%lo", base);
            len3 = strlen(disp3);
          }
          break;
        case REP: {
          char *c = disp3;
          while (*c != '\0') {
            if (*c == but3.bef)
              *c = but3.value;
            c++;
          }
          break;
        }
        case BKSP:
          if (len3 == 1) {
            strcpy(disp3, "0\0");
            int len3 = 1;
          } else {
            disp3[--len3] = '\0';
          }

          break;
        }
        seen[strtol(disp3, NULL, 10)] = 1;
      }
    }
  }

  int sum = 0;
  for (int i = 0; i < 1000; i++) {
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
