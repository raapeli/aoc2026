#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define NODE_COUNT 10000

struct node {
  int id;
  size_t neigh_c;
  struct node **neigh;
};

typedef struct node Node;

struct point {
  int x;
  int y;
};

Node *create_node(Node *nodes, size_t id) {
  if (nodes[id].id != 0) {
    return &nodes[id];
  } else {
    nodes[id] = (Node){.id = id, .neigh_c = 0, .neigh = 0};
    nodes[id].neigh = malloc(4 * sizeof(Node));
    return &nodes[id];
  }
};

void dist_to_edge(Node *start, int *distance) {
  Node *queue[NODE_COUNT];
  for (size_t i = 0; i < NODE_COUNT; i++)
    distance[i] = -1;

  size_t head = 0, tail = 0;
  queue[tail++] = start;
  distance[start->id] = 0;

  while (head < tail) {
    Node *cur = queue[head++];

    for (size_t i = 0; i < cur->neigh_c; i++) {
      Node *next = cur->neigh[i];
      if (distance[next->id] != -1)
        continue;

      distance[next->id] = distance[cur->id] + 1;
      queue[tail++] = next;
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
  Node nodes[NODE_COUNT] = {0};

  while (getline(&line, &capacity, fd) != -1) {
    size_t id = strtol(line, &line, 10);
    Node cur = *create_node(nodes, id);
    while (*line != '\n' && *line != '\0') {
      if (*line == '-' || *line == ',') {
        line++;
        continue;
      }
      size_t neigh_id = strtol(line, &line, 10);
      Node neigh = *create_node(nodes, neigh_id);
      nodes[id].neigh[nodes[id].neigh_c++] = &nodes[neigh_id];
      nodes[neigh_id].neigh[nodes[neigh_id].neigh_c++] = &nodes[id];
    }
    line = NULL;
    capacity = 0;
  }

  int sum = 0, diff = 0;
  int count = 0;
  int distance[NODE_COUNT];
  for (int i = 0; i < NODE_COUNT; i++) {
    if (nodes[i].neigh_c == 2) {
      dist_to_edge(&nodes[i], distance);

      int d1 = distance[1], d2 = distance[2];
      int d12 = distance[2] - distance[1];
      int delta = distance[2026] - distance[1];

      if (d12 == 11) {
        sum = delta;
      } else if (d12 == -47) {
        diff = delta;
      }
    }
  }

  printf("x: %d, y: %d\n", 47 + (sum + diff) / 2, 30 + (sum - diff) / 2);

  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  fclose(fd);
  return 0;
}
