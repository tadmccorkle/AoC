#include "base/base.h"

internal int
day02(Str8 input)
{
  input = str8_trim(input);

  // ===========================================================================
  // p1

  usize ans1 = 0;

  u8 positions[26];
  positions['r' - 'a'] = 0;
  positions['o' - 'a'] = 1;
  positions['y' - 'a'] = 2;
  positions['g' - 'a'] = 3;
  positions['b' - 'a'] = 4;
  positions['v' - 'a'] = 5;

  isize prev = 0;
  for (usize i = 0; i < input.len; i++)
  {
    isize pos_idx = input.buf[i] - 'a';
    if (pos_idx < 0 || (usize)pos_idx >= arr_count(positions))
    {
      printf("invalid program char: %c", input.buf[i]);
      return 1;
    }
    isize curr = positions[pos_idx];
    isize diff = curr - prev;
    if (diff <= 0) diff += 6;
    prev = curr;

    ans1 += (usize)diff;
  }

  // ===========================================================================
  // p2

  usize ans2 = 0;

  TmpArena scratch = scratch_begin(0);

  HashMap remaining;
  hash_map_init_count_t(&remaining, scratch.arena, usize, 5);

  for (usize i = 0; i < input.len; i++)
  {
    usize *count = hash_map_get_or_insert_t(&remaining, str8(&input.buf[i], 1), usize, 0);
    *count += 1;
  }

  usize const *r_count = hash_map_get_t(&remaining, str8_lit("r"), usize);
  if (r_count != 0) ans2 += *r_count * 6;

  u8 other_moves[] = { 'v', 'b', 'g', 'y', 'o' };

  usize next_furthest = 5;
  for (usize i = 0; i < arr_count(other_moves); i++)
  {
    usize const *move_count = hash_map_get_t(&remaining, str8(&other_moves[i], 1), usize);
    if (move_count != 0)
    {
      ans2 += ((*move_count - 1) * 6) + next_furthest;
      next_furthest = 5;
    }
    else
    {
      next_furthest--;
    }
  }

  scratch_end(scratch);

  // ===========================================================================

  printf("p1: %zu; p2: %zu\n", ans1, ans2);

  return 0;
}
