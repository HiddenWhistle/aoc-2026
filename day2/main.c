#include <stdio.h>

#define WAYPOINT_LENGTH (6)

size_t part1(FILE *fp);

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

  size_t distance = part1(fp);

  fclose(fp);

  printf("A robot with program given by '%s' would travel a total distance of %zu\n", argv[1], distance);
  return 0;
}

size_t part1(FILE *fp) {
  [[gnu::nonstring]] const char waypoints[WAYPOINT_LENGTH] = "roygbv";
  size_t distance = 0;

  int c = 0;
  for (size_t idx = 0, curr_dist = 0; (c = fgetc(fp)) != EOF;) {
    if (waypoints[idx % WAYPOINT_LENGTH] == c) {
      distance += 6;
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
