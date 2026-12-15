#include <stdio.h>
#include <stdlib.h>

#include "base/base.h"

#if defined(_WIN32) || defined(_WIN64)
#  include <io.h>
#  define is_term(stream) _isatty(_fileno(stream))
#else
#  include <errno.h>
#  include <sys/errno.h>
#  include <unistd.h>
#  define is_term(stream) isatty(fileno(stream))
#endif

// =============================================================================
typedef int (*SolutionFn)(Str8);

internal int day01(Str8 input);
internal int day02(Str8 input);
internal int day03(Str8 input);
internal int day04(Str8 input);
internal int day05(Str8 input);
internal int day06(Str8 input);
internal int day07(Str8 input);
internal int day08(Str8 input);
internal int day09(Str8 input);
internal int day10(Str8 input);
internal int day11(Str8 input);
internal int day12(Str8 input);

global const SolutionFn solutions[] = {
  day01, day02, day03, day04, day05, day06, day07, day08, day09, day10, day11, day12,
};

internal bool file_open(Str8 path, FILE **f);
internal Str8 file_read(FILE *f);
internal Str8 stdin_read(void);

// =============================================================================
// main

int
main(int argc, char *argv[])
{
  if (argc <= 1)
  {
    printf("usage: %s <day>\n", argv[0]);
    return 0;
  }

  char *end;
  errno = 0;

  s64 day = strtoll(argv[1], &end, 10);

  bool is_out_of_range = errno == ERANGE || day < 1 || (u64)day > arr_count(solutions);
  bool is_not_number   = end == argv[1];
  if (is_out_of_range || is_not_number)
  {
    printf("invalid day input\n");
    return 1;
  }

  Str8 input;
  if (!is_term(stdin))
  {
    input = stdin_read();
  }
  else
  {
    TmpArena scratch = scratch_begin(0);
    Str8 input_path  = str8_f(scratch.arena, "./input/day%02lld.txt", day);

    FILE *f;
    if (!file_open(input_path, &f))
    {
      perror("failed to read input file");
      return 1;
    }
    input = file_read(f);

    scratch_end(scratch);
  }

  if (input.len == 0)
  {
    printf("no input provided\n");
    return 1;
  }

  return solutions[day - 1](str8_trim(input));
}

// =============================================================================
// helpers

internal bool
file_open(Str8 path, FILE **f)
{
  *f = fopen((char const *)path.buf, "rb");
  return *f != NULL;
}

internal Str8
file_read(FILE *f)
{
  Str8 content = { 0 };

  fseek(f, 0, SEEK_END);
  s64 size = ftell(f);
  fseek(f, 0, SEEK_SET);
  content.len = (usize)size;

  u8 *buf = malloc(content.len);
  fread(buf, content.len, 1, f);
  content.buf = buf;
  fclose(f);

  return content;
}

internal Str8
stdin_read(void)
{
  Str8 input = { 0 };
  usize cap  = KiB(4);
  usize len  = 0;
  u8 *buf    = malloc(cap);

  usize bytes_read;
  while ((bytes_read = fread(buf + len, 1, cap - len, stdin)) > 0)
  {
    len += bytes_read;

    if (len == cap)
    {
      cap *= 2;

      u8 *new_buf = realloc(buf, cap);
      if (!new_buf)
      {
        perror("Failed to read stdin");
        free(buf);
        return input;
      }
      buf = new_buf;
    }
  }

  if (len >= cap)
  {
    u8 *new_buf = realloc(buf, len + 1);
    if (!new_buf)
    {
      perror("Failed to read stdin");
      free(buf);
      return input;
    }
    buf = new_buf;
  }

  buf[len] = '\0';

  input.buf = buf;
  input.len = len;

  return input;
}

// =============================================================================
#include "base/base.c"
#include "day01.c"
#include "day02.c"
#include "day03.c"
#include "day04.c"
#include "day05.c"
#include "day06.c"
#include "day07.c"
#include "day08.c"
#include "day09.c"
#include "day10.c"
#include "day11.c"
#include "day12.c"
