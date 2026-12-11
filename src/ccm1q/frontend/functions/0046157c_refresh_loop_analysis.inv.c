/* Inverse of refresh_loop_analysis (0046157c), from its code: an all-ones statement bitmap
   (bv_new of the statement count DAT_004bd648); every scope owner's (DAT_004bd650) two
   binding lists (+0x58, +0x5c) emptied; an owner with flag 4 (+0x14): its payload's (+0x24)
   descriptor (+0x2c) bitmap (+0x10) and count (+0x14): with the payload's flag 2 a first-
   list binding (binding_at_or_new of -1, list 1) of that bitmap and count; a second-list
   one (list 0) of a copy of it without the last statement and the count less that bit
   (bv_test); the owner's +0x18 0; another owner: the second-list binding and those after
   it by +0x34 the all-ones bitmap and the statement count, their owners' (+0x18) +0x18 0;
   then every second-list binding of cost kind 19 (+0x31) the same; then
   order_dominator_tree(0) and find_loops(0); the value the dump flag (opt_5b: the dumps
   not followed, -1).  So the trace (the bitmaps made (bv_new) and cleared (bv_set), the
   binding_at_or_new calls with their bindings, the two calls) and the bindings now are a
   member when they are that rule's (the kind-19
   rewrite applied last) (inv_refresh_loop_analysis_member: 1, or 0); each call's own state
   is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int statement_count_refresh __asm__("DAT_004bd648");
extern const unsigned int *scope_owner_list_refresh __asm__("DAT_004bd650");
extern char opt_5b_refresh __asm__("DAT_004be69b");
#define WORDS 4096
static unsigned int flat_source[WORDS], flat_copy[WORDS];
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static const unsigned int *all_ones;
static const InvDriverCall *expect(int kind, unsigned int a, unsigned int b, unsigned int c)
{
  const InvDriverCall *t;
  if ( broken || trace_at >= trace_count || (t = &trace[trace_at])->kind != kind || t->a != a || t->b != b || t->c != c )
    return broken = 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
static const unsigned int *made(const unsigned int *owner, int selector)
{
  const InvDriverCall *c;
  if ( broken || trace_at >= trace_count || (c = &trace[trace_at])->kind != INV_DRIVER_BINDING_AT_OR_NEW || c->a != (unsigned int)owner || c->b != 0xffffffffu
       || (int)c->c != selector )
    return broken = 1, (const unsigned int *)0;
  return (const unsigned int *)trace[trace_at++].value;
}
static int flatten(const unsigned int *bitmap, unsigned int *flat)
{
  int n = 0;
  for ( ; bitmap; bitmap = (const unsigned int *)bitmap[0] )
  {
    if ( n + (int)bitmap[1] > WORDS )
      return -1;
    memcpy(flat + n, bitmap + 2, 4 * bitmap[1]), n += (int)bitmap[1];
  }
  return n;
}
/* the all-ones bitmap (the first bv_new's; its words bv_new's inverse's) */
static int ones(const unsigned int *bitmap)
{
  return bitmap == all_ones;
}
static int kind19(const unsigned int *binding)
{
  return ((const signed char *)binding)[0x31] == 19;
}
int inv_refresh_loop_analysis_member(int value, const InvDriverCall *calls, int count)
{
  const unsigned int *owner, *binding;
  unsigned int last = statement_count_refresh - 1;
  const InvDriverCall *t;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, all_ones = 0;
  if ( opt_5b_refresh )
    return -1;
  if ( !(t = expect(INV_DRIVER_BV_NEW, statement_count_refresh, 1, 0)) )
    return 0;
  all_ones = (const unsigned int *)t->value;
  for ( owner = scope_owner_list_refresh; owner && !broken; owner = (const unsigned int *)owner[0] )
    if ( owner[5] & 4 )
    {
      const unsigned int *payload = (const unsigned int *)owner[9], *descriptor = (const unsigned int *)payload[11], *source = (const unsigned int *)descriptor[4], *copy;
      unsigned int words = (unsigned int)descriptor[5];
      int n, k, bit;
      if ( payload[2] & 2 )
      {
        if ( !(binding = made(owner, 1)) || (const unsigned int *)binding[11] != source || binding[10] != words )
          return 0;
      }
      if ( !(t = expect(INV_DRIVER_BV_NEW, statement_count_refresh, 0, 0)) || !expect(INV_DRIVER_BV_SET, t->value, last, 0) || !(binding = made(owner, 0)) )
        return 0;
      if ( (bit = inv_bv_test_holds(source, last, 1)) < 0 )
        return -1;
      copy = (const unsigned int *)binding[11];
      if ( !kind19(binding) && copy != (const unsigned int *)t->value )
        return 0;
      if ( kind19(binding) ? !ones(copy) || binding[10] != statement_count_refresh : binding[10] != words - (unsigned int)bit )
        return 0;
      if ( !kind19(binding) )
      {
        if ( copy == source || (n = flatten(source, flat_source)) < 0 || flatten(copy, flat_copy) != n )
          return -1;
        flat_source[last >> 5] &= ~(1u << (last & 31));
        for ( k = 0; k < n; ++k )
          if ( flat_copy[k] != flat_source[k] )
            return 0;
      }
      if ( owner[6] )
        return 0;
    }
    else
      for ( binding = made(owner, 0); binding; binding = (const unsigned int *)binding[13] )
        if ( !ones((const unsigned int *)binding[11]) || binding[10] != statement_count_refresh || ((const unsigned int *)binding[6])[6] )
          return 0;
  if ( broken )
    return 0;
  for ( owner = scope_owner_list_refresh; owner; owner = (const unsigned int *)owner[0] )
    for ( binding = (const unsigned int *)owner[23]; binding; binding = (const unsigned int *)binding[1] )
      if ( kind19(binding) && (!ones((const unsigned int *)binding[11]) || binding[10] != statement_count_refresh || ((const unsigned int *)binding[6])[6]) )
        return 0;
  if ( trace_at + 2 != count || calls[trace_at].kind != INV_DRIVER_ORDER_DOMINATORS || calls[trace_at].a || calls[trace_at + 1].kind != INV_DRIVER_FIND_LOOPS
       || calls[trace_at + 1].a )
    return 0;
  return value == 0;
}
