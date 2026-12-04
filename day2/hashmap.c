#include "hashmap.h"
#include <stdlib.h>

static inline size_t hash(int key) {
  // I know it looks bad lol, but we won't ever have (key < 0) && (key > 999)
  return key;
}

struct hashmap *hm_init(void) {
  struct hashmap *map = malloc(sizeof(struct hashmap));
  if (map == nullptr) {
    return nullptr;
  }

  map->capacity = INITIAL_CAPACITY;
  map->buckets = calloc(map->capacity, sizeof(struct entry *));
  if (map->buckets == nullptr) {
    return nullptr;
  }

  return map;
}

void hm_upd(struct hashmap *map, int key) {
  size_t idx = hash(key);
  struct entry *curr = map->buckets[idx];

  // Because of our hash() function we expect keys to collide,
  // so that we can count amount of duplicates found
  if (curr != nullptr) {
    curr->value += 1;
    return;
  }

  struct entry *new_entry = malloc(sizeof(struct entry));
  new_entry->key = key;
  new_entry->value = 1;
  map->buckets[idx] = new_entry;
}

void hm_set(struct hashmap *map, int key, int value) {
  size_t idx = hash(key);
  struct entry *curr = map->buckets[idx];

  if (curr != nullptr) {
    curr->value = value;
    return;
  }
}

int hm_get(struct hashmap *map, int key) {
  size_t idx = hash(key);
  struct entry *curr = map->buckets[idx];

  if (curr != nullptr) {
    return curr->value;
  }

  return 0;
}

void hm_free(struct hashmap *map) {
  for (size_t i = 0; i < map->capacity; ++i) {
    struct entry *curr = map->buckets[i];
    if (curr != nullptr) {
      free(curr);
    }
  }

  free(map->buckets);
  free(map);
}
