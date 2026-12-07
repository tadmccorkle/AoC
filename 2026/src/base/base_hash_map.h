#ifndef AOC_BASE_HASH_MAP_H
#define AOC_BASE_HASH_MAP_H

#include "base_core.h"
#include "base_arena.h"
#include "base_string.h"

#define HASH_MAP_LOAD_FACTOR 0.75

typedef struct HashMap HashMap;
struct HashMap
{
  Arena *arena;

  u32 cnt;
  u32 cap;

  usize value_size;
  usize value_align;

  Str8 *keys;
  u8 *values;
};

typedef struct HashMapIter HashMapIter;
struct HashMapIter
{
  u32 idx;
  Str8 key;
  void *value;
};

internal void
hash_map_init(HashMap *hm, Arena *arena, u32 initial_capacity, usize value_size, usize value_align);
internal void *hash_map_get(HashMap const *hm, Str8 key);
internal void *hash_map_set(HashMap *hm, Str8 key, void const *value);
internal void *hash_map_get_or_insert(HashMap *hm, Str8 key, void const *value);
internal bool hash_map_next(HashMap const *hm, HashMapIter *iter);

#define hash_map_init_t(hm, arena, T, initial_capacity) \
  hash_map_init((hm), (arena), (initial_capacity), sizeof(T), _Alignof(T))
#define hash_map_init_count_t(hm, arena, T, initial_count) \
  hash_map_init_t((hm), (arena), T, ceil_pos(u32, (initial_count) / HASH_MAP_LOAD_FACTOR))

#define hash_map_get_t(hm, key, T)        ((T *)hash_map_get((hm), (key)))
#define hash_map_set_t(hm, key, T, value) ((T *)hash_map_set((hm), (key), (T[1]){ (value) }))
#define hash_map_get_or_insert_t(hm, key, T, value) \
  ((T *)hash_map_get_or_insert((hm), (key), (T[1]){ (value) }))

#endif // AOC_BASE_HASH_MAP_H
