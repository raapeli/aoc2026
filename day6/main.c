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

Node *create_node(Node *nodes, size_t id) {
  if (nodes[id].id != 0) {
    return &nodes[id];
  } else {
    nodes[id] = (Node){.id = id, .neigh_c = 0, .neigh = 0};
    nodes[id].neigh = malloc(4 * sizeof(Node));
    return &nodes[id];
  }
};

int dist_to_edge(Node *start, Node *blocked) {
  Node *queue[NODE_COUNT];
  int distance[NODE_COUNT];
  for (size_t i = 0; i < NODE_COUNT; i++)
    distance[i] = -1;

  size_t head = 0, tail = 0;
  queue[tail++] = start;
  distance[start->id] = 0;

  while (head < tail) {
    Node *cur = queue[head++];

    if (cur->neigh_c < 4) {
      return distance[cur->id];
    }

    for (size_t i = 0; i < cur->neigh_c; i++) {
      Node *next = cur->neigh[i];
      if (next == blocked || distance[next->id] != -1)
        continue;

      distance[next->id] = distance[cur->id] + 1;
      queue[tail++] = next;
    }
  }
  return -1;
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

  // Find middle
  Node mid = {0};
  for (int i = 0; i < NODE_COUNT; i++) {
    int min = 0;
    Node cur = nodes[i];
    // Skip invalid
    if (cur.neigh_c != 4)
      continue;

    // Cur has 4 neighbours
    for (int j = 0; j < 4; j++) {
      if (j == 0) {
        min = dist_to_edge(cur.neigh[j], &nodes[i]);
      } else if (dist_to_edge(cur.neigh[j], &nodes[i]) != min) {
        min = -1;
      }
    }
    if (min >= 0) {
      mid = nodes[i];
    }
  }

  printf("Mid is: %d", mid.id);

  if (!feof(fd)) {
    perror("Reading failed");
    return errno;
  }

  fclose(fd);
  return 0;
}
