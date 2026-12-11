/* Inverse of new_binding_at (004048f4) and binding_at_or_new (004048a6), one recursion, from
   their code.  binding_at_or_new: the owner's binding at the position (find_binding_at:
   the first of the list, 0x58 or 0x5c by the selector, without a bitmap or holding the
   position; no position: the head), else a new one (new_binding_at).  new_binding_at: a
   binding of the owner (new_owner_binding: its ordinal the lifetime list's next, the
   owner's scales, kind and key) pushed on the list; on the second list for an owner with
   a membership (+0x20) its kind 19, its scales DAT_004a4c08/0c and its key the grouping
   key (ccm_header_grouping_key) of a pointer to the source's type (+0x24, its +0x18:
   make_pointer_type); a kind-18 binding's parent (+0x34) the parent owner's (+0x34)
   binding at the position on the second list (binding_at_or_new again), else none.  So a
   value is read by ways: (1) found: find_binding_at's on the lists now; (2) made: the
   list's head, none after it the search would take (so it was the list's state before),
   and inv_new_binding_at: the list's head, its fields so (its ordinal the lifetime list's entry at it: later bindings move the
   count), its parent read the same way.  The ways (inv_binding_at_or_new),
   inv_new_binding_at: way 2's test. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int lifetime_list_binding_at[2] __asm__("DAT_004b85f8");
extern int member_scale_first_binding_at __asm__("DAT_004a4c08");
extern int member_scale_second_binding_at __asm__("DAT_004a4c0c");
extern unsigned int grouping_keys_binding_at[32] __asm__("DAT_004b7f40");
extern char grouping_built_binding_at __asm__("DAT_004a5d9c");
extern int __cdecl backend_type_class_binding_at(const void *header) __asm__("FUN_00486135");
extern int __cdecl derivation_entry_count_binding_at(const InvType *header) __asm__("FUN_00487afe");

/* the pointer type make_pointer_type makes (its fresh table a local one) */
static int pointer_type(const InvType *source, InvType *type)
{
  static int table[2 * 256];
  int n = derivation_entry_count_binding_at(source);
  type->kind_qualifiers = source->kind_qualifiers, type->derivation_count = (unsigned char)(source->derivation_count + 1);
  if ( !((source->derivation_count || n) && source->derivation_index) )
    return type->derivation_table = source->derivation_table, type->derivation_index = -4, 1;
  if ( n + 2 > 256 )
    return 0;
  type->derivation_table = table, type->derivation_index = 0, table[0] = 4, table[1] = 0;
  if ( source->derivation_count && source->derivation_index < 0 )
  {
    table[2] = -source->derivation_index, table[3] = 0;
    if ( n )
      memcpy(table + 4, source->derivation_table, 8u * (unsigned int)n);
  }
  else if ( n )
    memcpy(table + 2, (const int *)source->derivation_table + 2 * source->derivation_index, 8u * (unsigned int)n);
  return 1;
}

/* the lifetime list's entry at the ordinal (chunks of 62: count +4, entries +8) */
static int listed_at(const unsigned int *binding, unsigned int ordinal)
{
  const unsigned int *chunk;
  for ( chunk = (const unsigned int *)lifetime_list_binding_at[0]; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int count = ((const unsigned short *)chunk)[2];
    if ( ordinal < count )
      return chunk[2 + ordinal] == (unsigned int)binding;
    ordinal -= count;
  }
  return 0;
}

static int found_at(const unsigned int *binding, unsigned int position)
{
  return !binding[11] || inv_bv_test_holds((const unsigned int *)binding[11], position, 1) == 1;
}

static int at_or_new(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value, int depth);

static int made(const unsigned char *owner, unsigned int position, int selector, const unsigned int *b, int depth, int rewritten)
{
  if ( !b || depth > 256 || *(const unsigned int *const *)(owner + (selector ? 0x58 : 0x5c)) != b )
    return 0;
  if ( (const unsigned char *)b[6] != owner || b[14] || b[15] || b[18] || b[19] || ((const unsigned char *)b)[0x30] || b[8] || !listed_at(b, b[9])
       || (!(rewritten & 1) && (b[10] || b[11])) )
    return 0;
  if ( !selector && *(const unsigned int *)(owner + 0x20) != 0xffffffffu )
  {
    InvType pointer;
    int c;
    if ( ((const signed char *)b)[0x31] != 19 || (int)b[16] != member_scale_first_binding_at || (int)b[17] != member_scale_second_binding_at )
      return 0;
    if ( !grouping_built_binding_at || !pointer_type((const InvType *)(*(const unsigned char *const *)(owner + 0x24) + 24), &pointer)
         || (c = backend_type_class_binding_at(&pointer)) < 0 || c > 31 || b[21] != grouping_keys_binding_at[c] )
      return 0;
  }
  else if ( b[16] != *(const unsigned int *)(owner + 0x38) || b[17] != *(const unsigned int *)(owner + 0x3c) || ((const unsigned char *)b)[0x31] != owner[0x30]
            || b[21] != *(const unsigned int *)(owner + 0x48) )
    return 0;
  if ( ((const signed char *)b)[0x31] == 18 )
    return at_or_new(*(const unsigned char *const *)(owner + 0x34), position, 0, (const unsigned int *)b[13], depth + 1) != 0;   /* (the parent's own words not rewritten) */
  return !b[13];
}

static int at_or_new(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value, int depth)
{
  const unsigned int *rest;
  int ways = 0, none = value != 0;
  if ( inv_find_binding_at_holds(owner, position, selector, value) == 1 && value )
    ways |= 1;
  /* made: find_binding_at found none before, so none after the new head it would take */
  for ( rest = value ? (const unsigned int *)value[1] : 0; rest && none; rest = (const unsigned int *)rest[1] )
    if ( position == 0xffffffffu || found_at(rest, position) )
      none = 0;
  if ( none && made(owner, position, selector, value, depth, 0) )
    ways |= 2;
  return ways;
}

int inv_binding_at_or_new(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value)
{
  return at_or_new(owner, position, selector, value, 0);
}

int inv_new_binding_at(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value)
{
  return made(owner, position, selector, value, 0, 0);
}

/* the same with its tie (+0x28) and statement bitmap (+0x2c) rewritten by the caller after
   (the search over the rest still the code's) */
int inv_new_binding_at_rewritten(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value)
{
  return made(owner, position, selector, value, 0, 1);
}
