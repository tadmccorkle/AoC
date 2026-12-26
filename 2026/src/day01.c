#include "base/base.h"
#include <stdlib.h>

typedef struct Item Item;
struct Item
{
  Str8 id;
  usize count;
};

internal int
item_cmp(void const *a, void const *b)
{
  Item x = *(Item const *)a;
  Item y = *(Item const *)b;
  return (x.count > y.count) - (x.count < y.count);
}

internal int
day01(Str8 input)
{
  TmpArena scratch = scratch_begin(0);

  HashMap map;
  hash_map_init_t(&map, scratch.arena, usize, 10000);

  usize read_cursor = 0;
  while (read_cursor < input.len)
  {
    Str8 id      = str8_read_line(input, &read_cursor);
    usize *count = hash_map_get_or_insert_t(&map, id, usize, 0);
    *count += 1;
  }

  Item *items = arena_alloc_tn_nz(scratch.arena, Item, map.cnt);

  usize idx = 0;
  for (HashMapIter iter = { 0 }; hash_map_next(&map, &iter);)
  {
    items[idx] = (Item){ iter.key, *(usize const *)(iter.value) };
    idx += 1;
  }

  qsort(items, map.cnt, sizeof(Item), item_cmp);

  u32 ans1 = 1, ans2 = 1;
  for (usize i = 0; i < 3; i++)
  {
    ans1 *= u32_from_str8(items[map.cnt - 1 - i].id);
    ans2 *= u32_from_str8(items[i].id);
  }

  printf("p1: %u; p2: %u\n", ans1, ans2);

  scratch_end(scratch);
  return 0;
}
