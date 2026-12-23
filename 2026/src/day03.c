#include "base/base.h"

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wvla"

internal usize
count_aligned_squares(usize grid_size, const u8 grid[][grid_size + 1], usize base_y, usize base_x)
{
  usize square_count = 0;

  if (grid[base_y][base_x] == '#')
  {
    for (usize y = base_y + 1, x = base_x + 1; y < grid_size && x < grid_size; y++, x++)
    {
      if (grid[base_y][x] == '#' && grid[y][base_x] == '#' && grid[y][x] == '#')
      {
        square_count += 1;
      }
    }
  }

  return square_count;
}

internal bool
is_tree(usize grid_size, const u8 grid[][grid_size + 1], usize y, usize x)
{
  return y < grid_size && x < grid_size && grid[y][x] == '#';
}

internal usize
count_rotated_squares(usize grid_size, const u8 grid[][grid_size + 1], usize base_y, usize base_x)
{
  usize square_count = 0;

  if (grid[base_y][base_x] == '#')
  {
    for (isize offset_y = (isize)base_y; offset_y > 0; offset_y--)
    {
      for (isize offset_x = (isize)((grid_size - 2) - base_x); offset_x > 0; offset_x--)
      {
        usize r1 = (usize)offset_y, r2 = (usize)offset_x;
        usize y1 = base_y - r1, x1 = base_x + r2;
        usize y2 = y1 + r2, x2 = x1 + r1;
        usize y3 = y2 + r1, x3 = x2 - r2;
        if (is_tree(grid_size, grid, y1, x1) &&
            is_tree(grid_size, grid, y2, x2) &&
            is_tree(grid_size, grid, y3, x3))
        {
          square_count += 1;
        }
      }
    }
  }

  return square_count;
}

internal int
day03(Str8 input)
{
  usize ans1 = 0, ans2 = 0;

  usize grid_size = 0;
  while (grid_size < input.len && input.buf[grid_size] != '\n' && input.buf[grid_size] != '\r')
  {
    grid_size += 1;
  }

  const u8(*grid)[grid_size + 1] = (u8 const(*)[grid_size + 1]) input.buf;

  for (usize y = 0; y < grid_size; y++)
  {
    for (usize x = 0; x < grid_size; x++)
    {
      ans1 += count_aligned_squares(grid_size, grid, y, x);
      ans2 += count_rotated_squares(grid_size, grid, y, x);
    }
  }
  ans2 += ans1;

  printf("p1: %zu; p2: %zu\n", ans1, ans2);

  return 0;
}

#pragma clang diagnostic pop
