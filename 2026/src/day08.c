#include "base/base.h"

internal int
day08(Str8 input)
{
  TmpArena scratch = scratch_begin(0);

  Str8 ans1, ans2;

  usize read_cursor = 0;

  Str8 seed = str8_skip(str8_read_line(input, &read_cursor), str8_lit("seed: ").len);
  Str8 pw_start_text = str8_skip(str8_read_line(input, &read_cursor), str8_lit("password start: ").len);
  Str8 pw_len_text = str8_skip(str8_read_line(input, &read_cursor), str8_lit("password length: ").len);

  pw_start_text = str8_copy(scratch.arena, pw_start_text);
  pw_len_text   = str8_copy(scratch.arena, pw_len_text);

  u64 pw_start = u64_from_str8(pw_start_text);
  u64 pw_len   = u64_from_str8(pw_len_text);

  // minimum triangular root that has source string of index 10e14 + pw_start
  const u64 P2_SRC_STEP   = 14142136;
  const u64 P2_TRI_NUMBER = P2_SRC_STEP * (P2_SRC_STEP + 1) / 2;

  u64 p2_min_length = P2_SRC_STEP * 2 + seed.len;
  u64 p2_pw_start   = 100000000000000 + pw_start;
  u64 p2_src_offset = P2_SRC_STEP + (P2_TRI_NUMBER + seed.len) - (p2_pw_start + pw_len);

  Arena *arena = arena_create(usize_to_pow2(p2_min_length));

  StrBuilder8 b = str8_builder_create(arena, arena->current->size);
  str8_append(&b, seed);

  isize step = 1;

  for (;;)
  {
    for (isize start = step - 1, i = 2 * start; i >= start; i--)
    {
      str8_append_char(&b, b.buf[i]);
    }

    step += 1;

    if (b.len >= pw_start + pw_len)
    {
      ans1 = str8_copy(scratch.arena, str8(b.buf + (pw_start - 1), pw_len));
      break;
    }
  }

  while (b.len <= p2_min_length)
  {
    for (isize start = step - 1, i = 2 * start; i >= start; i--)
    {
      str8_append_char(&b, b.buf[i]);
    }

    step += 1;
  }

  ans2 = str8_reverse(scratch.arena, str8(b.buf + p2_src_offset, pw_len));

  printf("p1: %.*s; p2: %.*s\n", str8_va(ans1), str8_va(ans2));

  arena_free(arena);

  scratch_end(scratch);

  return 0;
}
