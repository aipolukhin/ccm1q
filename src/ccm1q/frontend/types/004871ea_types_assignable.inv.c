/* Inverse of types_assignable (004871ea) and parameters_assignable (00487704), from their
   code (a relation of two types under a mode, read by the same rules: assignable(),
   parameters()).  types_assignable walks both derivations in step: equal kinds, or (no
   0x21 in the mode) pointer-like kinds whose 0x1c bits agree (under mode 0x20 the first
   level's 1/2 difference remembered); a function level compares the parameter lists
   (parameters_assignable) and with mode 0x40 merges the descriptors (fcnargmrg); an array
   level the dimensions (ccm_header_mode_word: unset or equal); aggregate kinds 16..19 the
   descriptors; else (mode 4, one level of kind 1 under a non-0x08 kind) 1; at the end the
   qualifier masks and the base kinds (struct/union/enum descriptors: unset_or_equal, bit
   fields their mode words).  parameters_assignable walks both parameter chains
   (next_parameter_record) to their 's' records, each pair types_assignable (with the
   0x02 retries: one side's array level stepped), mode 8's leading names (DAT_004b4bf4,
   DAT_004b4bfc, DAT_004b4c04) skipped with their qualifier check, the 's' records' flag 1
   equal.  The types are not changed but by fcnargmrg: the source's function descriptor
   word after a merge.  So for a value the pairs are read by those rules on the state
   before: inv_types_assignable_holds reads them, a merge's descriptor word before taken
   from inv_fcnargmrg's ways (those under which the parameters compare as they did: their
   number in *merges, the ways in ways[]); two merges of one descriptor in a call are not
   followed (-2). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_kind_assign(const InvType *header) __asm__("FUN_004856d0");
extern unsigned int __cdecl function_descriptor_assign(const InvType *header) __asm__("FUN_004857aa");
extern unsigned int __cdecl header_mode_word_assign(const InvType *header) __asm__("FUN_004857d4");
extern void *__cdecl struct_descriptor_assign(const InvType *header) __asm__("FUN_00486495");
extern void __cdecl base_step_assign(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern int __cdecl unset_or_equal_assign(void *first, void *second) __asm__("FUN_004876c8");
extern unsigned char **__cdecl next_parameter_record_assign(unsigned char **cursor, unsigned char **start) __asm__("FUN_004870a2");
extern char leading_name_a[] __asm__("DAT_004b4bf4");
extern char leading_name_b[] __asm__("DAT_004b4bfc");
extern char leading_name_c[] __asm__("DAT_004b4c04");

typedef struct { InvMergeWay *ways; int max, count, merges, nested, zero_too; unsigned int *descriptor; } Merges;   /* zero_too: no merge, 0 */

static int parameters(unsigned char *cursor, unsigned char *start, int mode, Merges *m, int depth);

static int assignable(const InvType *first, const InvType *second, int mode, Merges *m, int depth)
{
  InvType type_header = *first, source = *second;
  int v16 = 0, v17 = 0, v15, v14, v18;
  if ( depth > 64 )
    return -1;
  for ( ;; )
  {
    if ( !type_header.derivation_count )
      break;
    v15 = derivation_kind_assign(&type_header), v14 = derivation_kind_assign(&source);
    if ( mode & 0x20 )
    {
      v18 = v15 ^ v14;
      if ( v18 == 1 || v18 == 2 )
        v16 = v18 ^ 3, mode &= ~0x20;
    }
    if ( !(v14 == v15 || (!(mode & 0x21) && !((v15 ^ v14) & 0x1c) && (v15 & 0x1c) && (v14 & 0x1c) && (!v16 || !((v14 | v16) & (v15 ^ v14))))) )
      break;
    if ( mode & 0x10 )
      mode |= 1;
    switch ( derivation_kind_assign(&type_header) - 2 )
    {
      case 0:
        {
          unsigned int *ds = (unsigned int *)function_descriptor_assign(&source), *dt = (unsigned int *)function_descriptor_assign(&type_header);
          int compared;
          if ( !(mode & 0x40) )
          {
            if ( (compared = parameters((unsigned char *)dt, (unsigned char *)ds, mode, m, depth + 1)) <= 0 )
              return compared;
            break;
          }
          /* a merge: the source descriptor's word before from fcnargmrg's ways, the
             parameters comparing true with it; or no merge (they compared false: 0) */
          {
            InvMergeWay ways[32];
            int n, k, unmodelled, any = 0;
            unsigned int after = ds ? ds[1] : 0;
            if ( !ds || !dt )
              return -1;
            if ( m->descriptor == ds )
              return -2;
            n = inv_fcnargmrg(&type_header, &source, ways, 32, &unmodelled);
            for ( k = 0; k < n; ++k )
            {
              ds[1] = (after & ~ways[k].care) | ways[k].bits;
              if ( ways[k].count_nonzero && !(ds[1] & 0x1fffc) )
                ds[1] |= 4;   /* (a count: the least one stands for the rest of the way) */
              compared = parameters((unsigned char *)dt, (unsigned char *)ds, mode, m, depth + 1);
              ds[1] = after;
              if ( compared > 0 && m->count < m->max )
                m->ways[m->count++] = ways[k], any = 1;
            }
            m->merges += any, m->descriptor = any ? ds : m->descriptor;
            /* no merge: the word as it is, the parameters comparing false (the value 0) */
            compared = parameters((unsigned char *)dt, (unsigned char *)ds, mode, m, depth + 1);
            if ( !any )
              return compared > 0 ? -1 : 0;
            if ( !compared && !depth )
              m->zero_too = 1;
          }
        }
        break;
      case 1:
        if ( header_mode_word_assign(&type_header) && header_mode_word_assign(&source) && header_mode_word_assign(&source) != header_mode_word_assign(&type_header) )
          return 0;
        break;
      case 14: case 15: case 16: case 17:
        if ( struct_descriptor_assign(&source) != struct_descriptor_assign(&type_header) )
          return 0;
        break;
      default:
        if ( !((v15 & 8) || !(mode & 4) || type_header.derivation_count != 1 || source.derivation_count != 1
               || ((type_header.kind_qualifiers & 0xf) != 1 && (source.kind_qualifiers & 0xf) != 1)) )
          return 1;
        break;
    }
    v17 = derivation_kind_assign(&type_header) & 4;
    base_step_assign(&type_header, &type_header), base_step_assign(&source, &source);
  }
  if ( type_header.derivation_count || source.derivation_count )
  {
    if ( !(mode & 4) || !v17 )
      return 0;
    if ( type_header.derivation_count || (type_header.kind_qualifiers & 0xf) != 1 )
      return !source.derivation_count && (source.kind_qualifiers & 0xf) == 1 && derivation_kind_assign(&type_header) != 2;
    return derivation_kind_assign(&source) != 2;
  }
  v18 = mode & 0x21 ? 239 : 47;
  if ( (type_header.kind_qualifiers & 0xf) == 2 || (source.kind_qualifiers & 0xf) == 2 )
    v18 |= 0x10;
  if ( mode & 0x20 )
    v18 ^= type_header.kind_qualifiers & 0xc0;
  else if ( v16 == 1 )
    v18 |= 0x40;
  else if ( v16 == 2 )
    v18 |= 0x80;
  type_header.kind_qualifiers &= (unsigned char)v18, source.kind_qualifiers &= (unsigned char)v18;
  if ( source.kind_qualifiers != type_header.kind_qualifiers )
    return 0;
  switch ( type_header.kind_qualifiers & 0xf )
  {
    case 9: case 10: case 12:
      return unset_or_equal_assign(struct_descriptor_assign(&type_header), struct_descriptor_assign(&source)) != 0;
    case 11:
      return header_mode_word_assign(&source) == header_mode_word_assign(&type_header);
  }
  return 1;
}

static int parameters(unsigned char *cursor, unsigned char *start, int mode, Merges *m, int depth)
{
  unsigned char *v7 = 0, *v8;
  int v9, v6, r;
  InvType type_header, source;
#define CLASS(record) ((signed char)(record)[20])
#define WORD(record) (*(unsigned int *)((record) + 4))
  if ( !cursor || !start )
    return 1;
  if ( (cursor[7] & 0x80) || (start[7] & 0x80) )
    return 1;
  if ( !(cursor[4] & 1) && !(start[4] & 1) )
    return 1;
  v9 = (mode & 8) != 0;
  for ( ;; )
  {
    v8 = *next_parameter_record_assign(&cursor, &cursor);
    if ( CLASS(v8) == 115 )
      break;
    if ( v9 && !strcmp((const char *)v8 + 48, leading_name_a) )
    {
      v7 = cursor;
      v8 = *next_parameter_record_assign(&cursor, &cursor);
      if ( CLASS(v8) == 115 )
        break;
    }
    if ( CLASS(*next_parameter_record_assign(&start, &start)) == 115 )
      return 0;
    if ( v9 && !strcmp((const char *)start + 48, leading_name_b) )
    {
      if ( (mode & 1) && v7 && ((start[24] ^ v7[24]) & 0xc0) )
        return 0;
      if ( CLASS(*next_parameter_record_assign(&start, &start)) == 115 )
        return 0;
    }
    v9 = 0;
    memcpy(&type_header, cursor + 24, sizeof(type_header)), memcpy(&source, start + 24, sizeof(source));
    if ( (r = assignable(&type_header, &source, mode & ~0xa, m, depth + 1)) < 0 )
      return r;
    if ( !r )
    {
      if ( !(mode & 2) )
        return 0;
      if ( type_header.derivation_count || source.derivation_count || (r = assignable(&type_header, &source, mode & ~1, m, depth + 1)) <= 0 )
      {
        if ( r < 0 )
          return r;
        if ( type_header.derivation_count == 1 && (derivation_kind_assign(&type_header) & 8) && !source.derivation_count )
          base_step_assign(&type_header, &type_header);
        else
        {
          if ( source.derivation_count != 1 || !(derivation_kind_assign(&source) & 8) || type_header.derivation_count )
            return 0;
          base_step_assign(&source, &source);
        }
        if ( (r = assignable(&type_header, &source, mode, m, depth + 1)) <= 0 )
          return r;
      }
    }
  }
  v6 = WORD(v8) & 1;
  v8 = *next_parameter_record_assign(&start, &start);
  if ( v9 && CLASS(v8) != 115 && !strcmp((const char *)v8 + 48, leading_name_c) )
  {
    if ( (mode & 1) && v7 && ((start[24] ^ v7[24]) & 0xc0) )
      return 0;
    v8 = *next_parameter_record_assign(&start, &start);
  }
  return CLASS(v8) == 115 && (int)(WORD(v8) & 1) == v6;
#undef CLASS
#undef WORD
}

int inv_types_assignable_holds(const InvType *first, const InvType *second, int mode, int value, InvMergeWay *ways, int max, int *merges)
{
  Merges m;
  int r;
  m.ways = ways, m.max = max, m.count = 0, m.merges = 0, m.nested = 0, m.descriptor = 0, m.zero_too = 0;
  r = assignable(first, second, mode, &m, 0);
  *merges = m.count;
  return r < 0 ? r : r == (value != 0) || (!value && m.zero_too);
}

int inv_parameters_assignable_holds(unsigned char *cursor, unsigned char *start, int mode, int value)
{
  Merges m;
  InvMergeWay ways[32];
  int r;
  m.ways = ways, m.max = 32, m.count = 0, m.merges = 0, m.nested = 0, m.descriptor = 0, m.zero_too = 0;
  r = parameters(cursor, start, mode, &m, 0);
  return r < 0 ? r : r == (value != 0);
}
