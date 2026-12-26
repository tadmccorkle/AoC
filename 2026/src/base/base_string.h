#ifndef TAD_BASE_STRING_H
#define TAD_BASE_STRING_H

#include "base_core.h"
#include "base_arena.h"

// =============================================================================
// strings

/// UTF-8 byte slice (pointer + length), the core string type.
typedef struct Str8 Str8;
struct Str8
{
  u8 const *buf;
  usize len;
};

/// Expands to a `Str8` compound literal.
#define str8_lit(S) (Str8){ (u8 *)(S), sizeof(S) - 1 }
/// Expands to a `Str8` compile-time initializer.
#define str8_cti(S) { (u8 const *)(S), sizeof(S) - 1 }
/// Expands a `Str8` to var-args for the `%.*s` `printf` format specifier.
#define str8_va(S) (int)(S).len, (S).buf

internal Str8 str8(u8 const *value, usize length);
internal Str8 str8_from_cstr(char const *c);

internal Str8 str8_fv(Arena *arena, char const *fmt, va_list args) ATTRIB_FMT(2, 0);
internal Str8 str8_f(Arena *arena, char const *fmt, ...) ATTRIB_FMT(2, 3);
internal Str8 str8_copy(Arena *arena, Str8 s);
internal Str8 str8_concat(Arena *arena, Str8 s1, Str8 s2);
internal Str8 str8_reverse(Arena *arena, Str8 s);

internal bool str8_equal(Str8 a, Str8 b);
internal bool str8_startswith(Str8 s, Str8 prefix);
internal bool str8_endswith(Str8 s, Str8 suffix);

internal Str8 str8_trim_l(Str8 s);
internal Str8 str8_trim_r(Str8 s);
internal Str8 str8_trim(Str8 s);

/// Slices `s` using the provided indexes.
internal Str8 str8_slice(Str8 s, usize start_inclusive, usize end_exclusive);
/// Gets the first `len` bytes of of `s`.
internal Str8 str8_prefix(Str8 s, usize len);
/// Gets the last `len` bytes of of `s`.
internal Str8 str8_suffix(Str8 s, usize len);
/// Skips the beginning `count` bytes of `s`.
internal Str8 str8_skip(Str8 s, usize count);
/// Chops `count` off the end of `s`.
internal Str8 str8_chop(Str8 s, usize count);

internal Str8 str8_read_line(Str8 s, usize *cursor);

// =============================================================================
// conversion and parsing

internal u64 u64_from_str8(Str8 s);
internal u32 u32_from_str8(Str8 s);
internal u16 u16_from_str8(Str8 s);
internal u8 u8_from_str8(Str8 s);
internal s64 s64_from_str8(Str8 s);
internal s32 s32_from_str8(Str8 s);
internal s16 s16_from_str8(Str8 s);
internal s8 s8_from_str8(Str8 s);

internal bool try_u64_from_str8(Str8 s, u64 *value);
internal bool try_u32_from_str8(Str8 s, u32 *value);
internal bool try_u16_from_str8(Str8 s, u16 *value);
internal bool try_u8_from_str8(Str8 s, u8 *value);
internal bool try_s64_from_str8(Str8 s, s64 *value);
internal bool try_s32_from_str8(Str8 s, s32 *value);
internal bool try_s16_from_str8(Str8 s, s16 *value);
internal bool try_s8_from_str8(Str8 s, s8 *value);

// =============================================================================
// string builders

/// UTF-8 string builder.
typedef struct StrBuilder8 StrBuilder8;
struct StrBuilder8
{
  u8 *buf;
  usize len;
  usize cap;
  Arena *arena;
};

internal StrBuilder8 str8_builder_create(Arena *arena, usize capacity);
internal void str8_builder_reset(StrBuilder8 *builder);
internal void str8_ensure_capacity(StrBuilder8 *builder, usize required);
internal void str8_append(StrBuilder8 *builder, Str8 value);
internal void str8_append_char(StrBuilder8 *builder, u8 value);
internal void str8_append_fv(StrBuilder8 *builder, char const *fmt, va_list args) ATTRIB_FMT(2, 0);
internal void str8_append_f(StrBuilder8 *builder, char const *fmt, ...) ATTRIB_FMT(2, 3);
internal Str8 str8_build(StrBuilder8 *builder);
internal Str8 str8_dump(StrBuilder8 *builder, Arena *arena);

#define STR8_BUILDER_DEFAULT_CAPACITY 256

#define str8_builder_create_default(arena) \
  str8_builder_create((arena), STR8_BUILDER_DEFAULT_CAPACITY)
#define str8_append_lit(builder, value) str8_append((builder), str8_lit(value))

#endif // TAD_BASE_STRING_H
