#pragma once

#include <stddef.h>

#define INITIAL_CAPACITY (128)

struct entry {
  int key;
  int value;
};

struct hashmap {
  struct entry **buckets;
  size_t capacity;
};

struct hashmap *hm_init(void);

void hm_upd(struct hashmap *map, int key);
void hm_set(struct hashmap *map, int key, int value);
int  hm_get(struct hashmap *map, int key);

void hm_free(struct hashmap *map);
