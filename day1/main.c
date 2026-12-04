#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>

int *part1(struct hashmap *map);
int *part2(struct hashmap *map);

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

  struct hashmap *map = hm_init();
  if (map == nullptr) {
    fprintf(stderr, "hm_init() failed\n");
    return 1;
  }

  int key = 0;
  while (fscanf(fp, "%d", &key) != EOF) {
    hm_upd(map, key);
  }

  fclose(fp);

  int *nums = part1(map);
  if (nums == nullptr) {
    fprintf(stderr, "part1() failed\n");
    return 1;
  }

  printf("[part 1]: %d * %d * %d = %d\n", nums[0], nums[1], nums[2],
         nums[0] * nums[1] * nums[2]);
  free(nums);

  nums = part2(map);
  if (nums == nullptr) {
    fprintf(stderr, "part2() failed\n");
    return 1;
  }

  printf("[part 2]: %d * %d * %d = %d\n", nums[0], nums[1], nums[2],
         nums[0] * nums[1] * nums[2]);
  free(nums);

  hm_free(map);
  return 0;
}

int *part1(struct hashmap *map) {
  int *nums = calloc(3, sizeof(int));
  if (nums == nullptr) {
    return nullptr;
  }

  for (int key = 0; (size_t)key < map->capacity; ++key) {
    int value = hm_get(map, key);
    if (value == 0)
      continue;

    if (nums[0] == 0) {
      nums[0] = key;
    }

    if (value > hm_get(map, nums[0])) {
      int tmp = nums[1]; // a, b, c <- key
      nums[1] = nums[0]; // a, a, c <- key
      nums[0] = key;     // key, a, c
      nums[2] = tmp;     // key, a, b
    } else if (value > hm_get(map, nums[1])) {
      nums[2] = nums[1]; // a, b, b <- key
      nums[1] = key;     // a, key, b
    } else if (value > hm_get(map, nums[2])) {
      nums[2] = key; // a, b, key
    }
  }

  return nums;
}

int *part2(struct hashmap *map) {
  int *nums = calloc(3, sizeof(int));
  if (nums == nullptr) {
    return nullptr;
  }

  for (int key = 0; (size_t)key < map->capacity; ++key) {
    int value = hm_get(map, key);
    if (value == 0)
      continue;

    if (nums[0] == 0) {
      nums[0] = key;
    }

    if (value < hm_get(map, nums[0])) {
      int tmp = nums[1]; // a, b, c <- key
      nums[1] = nums[0]; // a, a, c <- key
      nums[0] = key;     // key, a, c
      nums[2] = tmp;     // key, a, b
    } else if (value < hm_get(map, nums[1]) || nums[1] == 0) {
      nums[2] = nums[1]; // a, b, b <- key
      nums[1] = key;     // a, key, b
    } else if (value < hm_get(map, nums[2]) || nums[2] == 0) {
      nums[2] = key; // a, b, key
    }
  }

  return nums;
}
