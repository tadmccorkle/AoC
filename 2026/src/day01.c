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

  for (usize start = 0, end = 0; end < input.len;)
  {
    if (input.buf[end] == '\n' && start != end)
    {
      Str8 id = str8_slice(input, start, end);
      end += 1;

      usize *count = hash_map_get_or_insert_t(&map, id, usize, 0);
      *count += 1;

      start = end;
    }

    end += 1;
  }

  Item *items = arena_alloc_tn_nz(scratch.arena, Item, map.cnt);

  usize idx = 0;
  for (HashMapIter iter = { 0 }; hash_map_next(&map, &iter);)
  {
    items[idx] = (Item){ iter.key, *(usize const *)(iter.value) };
    idx += 1;
  }

  qsort(items, map.cnt, sizeof(Item), item_cmp);

  usize ans1 = 1, ans2 = 1;
  for (usize i = 0; i < 3; i++)
  {
    ans1 *= strtoull((char const *)items[map.cnt - 1 - i].id.buf, 0, 10);
    ans2 *= strtoull((char const *)items[i].id.buf, 0, 10);
  }

  printf("p1: %zu; p2: %zu\n", ans1, ans2);

  scratch_end(scratch);
  return 0;
}
