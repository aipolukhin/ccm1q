/* Inverse of type_alignment (00486713), from its code: a function derivation gives
   DAT_004bc7d0; an array its element's; a pointer to a function the alignment table
   (DAT_004ac120) at ptrf_option, another pointer at ccm_internal_object_unit; a base kind of
   a nonnegative width the table at its width; an enum (9) or a bit field (11) the table at
   the width of its kind code; a struct or union (1 at least) the largest of its members'
   (next_member_record's 'b' records; opt_36 makes 4 a 2; the opt_50 dialect's base records
   through 00430057, not in the build: -1); clamped to [DAT_004bd594, DAT_004bd60c].  So an
   alignment gives the clamp's raw range [*raw_low, *raw_high] and the ways (bits): 1
   functions, 2 pointers to functions, 4 other pointers (when their values lie in it), 8
   arrays of elements of that alignment, 16 the base kinds of *base_kinds (a nibble mask),
   32 enums of the codes *enum_codes, 64 bit fields of the codes *field_codes, 128 structs
   and unions whose largest member reads in it (inv_type_alignment_holds reads a type). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int function_alignment_types __asm__("DAT_004bc7d0");
extern char alignment_table_types[] __asm__("DAT_004ac120");
extern short ptrf_option_types __asm__("DAT_004bdb7a");
extern short object_unit_types __asm__("DAT_004bdb78");
extern short type_widths_alignment[16] __asm__("DAT_004bdb80");
extern int alignment_ceiling_types __asm__("DAT_004bd60c");
extern int alignment_floor_types __asm__("DAT_004bd594");
extern char opt_36_alignment __asm__("DAT_004be676");
extern char opt_50_dialect_alignment __asm__("DAT_004be690");
extern int __cdecl derivation_kind_alignment(const InvType *header) __asm__("FUN_004856d0");
extern int __cdecl derivation_kind_at_alignment(const InvType *header, int depth) __asm__("FUN_0048572d");
extern void __cdecl base_step_alignment(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern int __cdecl enum_kind_code_alignment(const InvType *header) __asm__("FUN_00486d8f");
extern int __cdecl bit_field_kind_code_alignment(const InvType *header) __asm__("FUN_00486dfd");
extern void *__cdecl complete_struct_descriptor_alignment(const InvType *header) __asm__("FUN_004864ef");
extern void **__cdecl next_member_record_alignment(void **cursor, void **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function_alignment(const InvType *header) __asm__("FUN_00485c39");

static int clamp(int v)
{
  if ( alignment_ceiling_types < v )
    v = alignment_ceiling_types;
  return alignment_floor_types > v ? alignment_floor_types : v;
}

/* the alignment the code gives a type (-1: the dialect's base records) */
int inv_type_alignment_value(const InvType *header, int depth)
{
  int kind = derivation_kind_alignment(header), v, k;
  InvType step;
  if ( depth > 256 )
    return -1;
  if ( kind == 2 )
    v = function_alignment_types;
  else if ( kind == 3 )
  {
    base_step_alignment(header, &step);
    if ( (v = inv_type_alignment_value(&step, depth + 1)) < 0 )
      return -1;
  }
  else if ( kind )
    v = alignment_table_types[derivation_kind_at_alignment(header, 1) == 2 ? ptrf_option_types : object_unit_types];
  else if ( type_widths_alignment[k = header->kind_qualifiers & 15] >= 0 )
    v = alignment_table_types[type_widths_alignment[k]];
  else if ( k == 9 )
    v = alignment_table_types[type_widths_alignment[enum_kind_code_alignment(header) & 15]];
  else if ( k == 11 )
    v = alignment_table_types[type_widths_alignment[bit_field_kind_code_alignment(header) & 15]];
  else
  {
    unsigned char *record = complete_struct_descriptor_alignment(header);
    v = 1;
    if ( *(unsigned int *)(record + 4) )
    {
      if ( opt_50_dialect_alignment && k == 10 )
        return -1;
      for ( ;; )
      {
        unsigned char *member = *(unsigned char **)next_member_record_alignment((void **)&record, (void **)&record), w;
        InvType type;
        int m;
        if ( (signed char)member[20] != 98 )
          break;
        if ( opt_50_dialect_alignment && ((*(unsigned int *)(member + 8) & 0x2000000) || header_is_function_alignment((const InvType *)(member + 24))) )
          continue;
        memcpy(&type, member + 24, sizeof(type));
        if ( (m = inv_type_alignment_value(&type, depth + 1)) < 0 )
          return -1;
        w = (unsigned char)(opt_36_alignment && m == 4 ? 2 : m);
        if ( w > v )
          v = w;
      }
    }
  }
  return clamp(v);
}

int inv_type_alignment_holds(const InvType *header, int alignment)
{
  int v = inv_type_alignment_value(header, 0);
  return v < 0 ? -1 : v == alignment;
}

int inv_type_alignment_ways(int alignment, int *raw_low, int *raw_high, unsigned int *base_kinds, unsigned int *enum_codes, unsigned int *field_codes)
{
  int ways = 8 | 128, k, low = alignment, high = alignment;
  *base_kinds = *enum_codes = *field_codes = 0;
  if ( clamp(alignment) != alignment )
    return 0;
  if ( alignment == alignment_ceiling_types )
    high = 0x7fffffff;
  if ( alignment == alignment_floor_types )
    low = (int)0x80000000;
  if ( alignment_ceiling_types < alignment_floor_types )
    low = (int)0x80000000, high = 0x7fffffff;   /* (every value clamps to the floor) */
  *raw_low = low, *raw_high = high;
#define IN(x) ((x) >= low && (x) <= high)
  if ( IN(function_alignment_types) )
    ways |= 1;
  if ( IN(alignment_table_types[ptrf_option_types]) )
    ways |= 2;
  if ( IN(alignment_table_types[object_unit_types]) )
    ways |= 4;
  for ( k = 0; k < 16; ++k )   /* (the nibble's table of widths) */
    if ( type_widths_alignment[k] >= 0 && IN(alignment_table_types[type_widths_alignment[k]]) )
      *base_kinds |= 1u << k, *enum_codes |= 1u << k, *field_codes |= 1u << k;
#undef IN
  if ( *base_kinds )
    ways |= 16 | 32 | 64;
  return ways;
}
