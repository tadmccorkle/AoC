#include "base_hash_map.h"

internal bool
hash_map_is_empty(HashMap const *hm, u32 idx)
{
  return hm->keys[idx].buf == 0;
}

internal u8 *
hash_map_value_at(HashMap const *hm, u32 idx)
{
  return hm->values + (usize)idx * hm->value_size;
}

internal u32
hash_map_hash(Str8 key)
{
  u32 hash = 2166136261;
  for (usize i = 0; i < key.len; i++)
  {
    hash ^= (u32)key.buf[i];
    hash *= 16777619;
  }
  return hash;
}

internal void
hash_map_init(HashMap *hm, Arena *arena, u32 initial_capacity, usize value_size, usize value_align)
{
  u32 cap = max(initial_capacity, 16);

  debug_assert(value_size > 0);
  debug_assert(value_align > 0);
  debug_assert(value_size % value_align == 0);
  debug_assert(cap <= SIZE_MAX / value_size);

  hm->arena       = arena;
  hm->cnt         = 0;
  hm->cap         = cap;
  hm->value_size  = value_size;
  hm->value_align = value_align;
  hm->keys        = arena_alloc_tn(arena, Str8, cap);
  hm->values      = (u8 *)arena_alloc(arena, cap * value_size, value_align, ArenaOpt_NoZero);
}

internal u32
hash_map_find(HashMap const *hm, Str8 key)
{
  u32 cap  = hm->cap;
  u32 hash = hash_map_hash(key) % cap;

  for (;;)
  {
    if (hash_map_is_empty(hm, hash) || str8_equal(hm->keys[hash], key))
    {
      return hash;
    }

    hash = (hash + 1) % cap;
  }
}

internal void
hash_map_grow(HashMap *hm)
{
  debug_assert(hm->cap <= UINT32_MAX / 2);

  u32 old_cap = hm->cap;
  u32 new_cap = old_cap * 2;

  debug_assert(new_cap <= SIZE_MAX / hm->value_size);

  Str8 *old_keys = hm->keys;
  u8 *old_values = hm->values;

  hm->keys = arena_alloc_tn(hm->arena, Str8, new_cap);
  hm->values = (u8 *)arena_alloc(hm->arena, new_cap * hm->value_size, hm->value_align, ArenaOpt_NoZero);
  hm->cap = new_cap;

  for (u32 i = 0; i < old_cap; i++)
  {
    if (old_keys[i].buf != 0)
    {
      u32 idx = hash_map_find(hm, old_keys[i]);

      hm->keys[idx] = old_keys[i];

      memcpy(hash_map_value_at(hm, idx), old_values + (usize)i * hm->value_size, hm->value_size);
    }
  }
}

internal void *
hash_map_get(HashMap const *hm, Str8 key)
{
  u32 idx = hash_map_find(hm, key);
  return hash_map_is_empty(hm, idx) ? 0 : hash_map_value_at(hm, idx);
}

internal void *
hash_map_set(HashMap *hm, Str8 key, void const *value)
{
  assert(key.buf != 0);
  assert(value != 0);

  u32 idx = hash_map_find(hm, key);

  if (hash_map_is_empty(hm, idx))
  {
    if (hm->cnt + 1 > hm->cap * HASH_MAP_LOAD_FACTOR)
    {
      hash_map_grow(hm);
      idx = hash_map_find(hm, key);
    }

    hm->cnt += 1;
  }

  hm->keys[idx] = key;
  return memmove(hash_map_value_at(hm, idx), value, hm->value_size);
}

internal void *
hash_map_get_or_insert(HashMap *hm, Str8 key, void const *value)
{
  assert(key.buf != 0);
  assert(value != 0);

  void *result;

  u32 idx = hash_map_find(hm, key);

  if (hash_map_is_empty(hm, idx))
  {
    if (hm->cnt + 1 > hm->cap * HASH_MAP_LOAD_FACTOR)
    {
      hash_map_grow(hm);
      idx = hash_map_find(hm, key);
    }

    hm->cnt += 1;

    hm->keys[idx] = key;
    result        = memmove(hash_map_value_at(hm, idx), value, hm->value_size);
  }
  else
  {
    result = hash_map_value_at(hm, idx);
  }

  return result;
}

internal bool
hash_map_next(HashMap const *hm, HashMapIter *iter)
{
  while (iter->idx < hm->cap)
  {
    u32 idx = iter->idx++;

    if (!hash_map_is_empty(hm, idx))
    {
      iter->key   = hm->keys[idx];
      iter->value = hash_map_value_at(hm, idx);
      return true;
    }
  }

  return false;
}
