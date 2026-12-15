#include "base/base.h"

internal Str8
day04_read_line(Str8 s, usize *cursor)
{
  if (*cursor >= s.len) return (Str8){ 0 };

  usize start = *cursor, end = start;

  for (; end < s.len; end++)
  {
    if (s.buf[end] == '\n') break;
  }

  *cursor = s.buf[end] == '\n' ? end + 1 : end;

  return str8_slice(s, start, end);
}

internal bool
is_instruction_match(Arena *arena, Str8 barcode, usize instruction_len)
{
  u8 *instruction = arena_alloc_tn_nz(arena, u8, instruction_len);
  memcpy(instruction, barcode.buf, min(instruction_len, barcode.len));

  for (usize part_start = 0, part_end = instruction_len; part_start < barcode.len;
       part_start = part_end, part_end += instruction_len)
  {
    Str8 part = str8_slice(barcode, part_start, part_end);

    for (usize i = 0; i < part.len; i++)
    {
      if (part.buf[i] == '?') continue;

      if (instruction[i] == '?')
      {
        instruction[i] = part.buf[i];
      }
      else if (part.buf[i] != instruction[i])
      {
        return false;
      }
    }
  }

  return true;
}

internal int
day04(Str8 input)
{
  TmpArena scratch = scratch_begin(0);

  usize ans1 = 0, ans2 = 0;

  usize read_cursor              = 0;
  StrBuilder8 p2_barcode_builder = str8_builder_create(scratch.arena, input.len);

  while (read_cursor < input.len)
  {
    Str8 barcode = str8_trim(day04_read_line(input, &read_cursor));
    str8_append(&p2_barcode_builder, barcode);

    usize i = 1;
    while (i < barcode.len && !is_instruction_match(scratch.arena, barcode, i))
    {
      i += 1;
    }
    ans1 += i;
  }

  Str8 barcode = str8_build(&p2_barcode_builder);

  usize i = 1;
  while (i < barcode.len && !is_instruction_match(scratch.arena, barcode, i))
  {
    i += 1;
  }
  ans2 = i;

  printf("p1: %zu; p2: %zu\n", ans1, ans2);

  scratch_end(scratch);

  return 0;
}
