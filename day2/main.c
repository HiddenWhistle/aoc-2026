#include "hashmap.h"
#include <stddef.h>
#include <stdio.h>

#define WAYPOINT_LENGTH (6)

size_t part1(FILE *fp, const char *waypoints);
size_t part2(FILE *fp, const char *waypoints);

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s input_file\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == nullptr) {
    perror("fopen() failed");
    return 1;
  }

  [[gnu::nonstring]] const char waypoints[WAYPOINT_LENGTH] = "roygbv";

  size_t distance = part1(fp, waypoints);

  rewind(fp);
  size_t long_distance = part2(fp, waypoints);

  fclose(fp);

  printf("A robot with program given by '%s' would travel a total distance of %zu\n",
         argv[1], distance);
  printf(
      "A robot with optimized program would travel a total distance of %zu\n",
      long_distance);
  return 0;
}

size_t part1(FILE *fp, const char *waypoints) {
  size_t distance = 0;

  int c = 0;
  for (size_t idx = 0, curr_dist = 0; (c = fgetc(fp)) != EOF;) {
    if (waypoints[idx % WAYPOINT_LENGTH] == c) {
      distance += WAYPOINT_LENGTH;
      continue;
    }

    curr_dist = 0;
    for (size_t i = 0; i < WAYPOINT_LENGTH; ++i) {
      if (waypoints[idx % WAYPOINT_LENGTH] != c) {
        curr_dist += 1;
        idx += 1;
      } else {
        distance += curr_dist;
        break;
      }
    }
  }

  return distance;
}

size_t part2(FILE *fp, const char *waypoints) {
  size_t distance = 0;

  struct hashmap *map = hm_init();
  if (map == nullptr) {
    return 0;
  }

  for (int c = 0; (c = fgetc(fp)) != EOF;) {
    hm_upd(map, c);
  }

  size_t idx = 0;

  distance += WAYPOINT_LENGTH * hm_get(map, waypoints[idx]);
  hm_set(map, waypoints[idx], 0);

  for (size_t i = WAYPOINT_LENGTH - 1; i > 0;) {
    int occurances = hm_get(map, waypoints[(idx + i) % WAYPOINT_LENGTH]);
    if (occurances == 0) {
      i -= 1;
      continue;
    }

    distance += i + (WAYPOINT_LENGTH * (occurances - 1));

    hm_set(map, waypoints[idx], 0);
    idx = (idx + i) % WAYPOINT_LENGTH;
    i = WAYPOINT_LENGTH - 1;
  }

  hm_free(map);
  return distance;
}
