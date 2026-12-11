/* Inverse of find_vars (00450f00), from its code: two record bitmaps (bv_new of
   DAT_004bd664: destination, source); along the blocks (by word 0), their statements (+0x18,
   by +4) and the scope owners (DAT_004bd650, by word 0) with a membership (+0x20 not -1):
   the statement's live sets +0x30 and +0x34 tested at it (bv_test).  Either set: for +0x30
   the destination the statement's records +0x20, for +0x34 the source its records +0x24,
   each and-ed with the owner's related records (+0x54; bv_and_any) and counted (1 and 2)
   when the owner has them and any is left, else the use bound (bind_use_life); counted:
   the owner's binding of the statement (+0x18) merged with them (merge_record_binding of
   the destination, the source, or both or-ed) and set on the use (set_objref_life).
   Neither: the statement's use of the owner (find_rewrite_use, none made); with one the
   destination the records +0x24: and-ed with the owner's and any left, merged with them;
   else with the use's flags +0x21, +0x20 and +0x22 the use's record indices (+0x1c chunks:
   count +4, indices from +8) set in it and merged; else the statement's own binding
   (statement_binding); each set on the use.  The callees change no word the code reads
   (they write bindings, a use's +0x14 and diagnostics' flags), so the state now is the
   state before for the decisions; their effects are their inverses'.  So the trace of the
   top calls (bind_use_life; merge_record_binding with the record words it was given;
   statement_binding; set_objref_life, each with its value) is a member when the code run
   on the state gives it, the merged words the and-ed or set ones, each set_objref_life
   given the binding just made (inv_find_vars_member: 1, or 0; -1 unmodelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *scope_owner_list_vars __asm__("DAT_004bd650");
extern unsigned int bit_masks_vars[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int destination[WORDS], source[WORDS], owner_records[WORDS];

static const InvDriverCall *trace;
static const unsigned int *trace_words;
static int trace_count, trace_at;

static const InvDriverCall *next_call(int kind, unsigned int a, unsigned int b)
{
  const InvDriverCall *t;
  if ( trace_at >= trace_count )
    return 0;
  t = &trace[trace_at++];
  return t->kind == kind && t->a == a && t->b == b ? t : 0;
}

/* a bitmap's words in order (bv_cpy's copy); its word count, -1 past the buffer */
static int flatten(const unsigned int *vector, unsigned int *flat)
{
  int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
  {
    if ( n + (int)vector[1] > WORDS )
      return -1;
    memcpy(flat + n, vector + 2, 4 * vector[1]);
    n += (int)vector[1];
  }
  return n;
}

/* bv_and_any: the words and-ed, whether any is left */
static int and_any(unsigned int *flat, int n)
{
  int k, any = 0;
  for ( k = 0; k < n; ++k )
    any |= (flat[k] &= owner_records[k]) != 0;
  return any;
}

/* the merge and its set_objref_life: the words given, the binding passed on */
static int merged(const unsigned int *statement, const unsigned int *owner, const unsigned int *flat, int n)
{
  const InvDriverCall *m = next_call(INV_DRIVER_MERGE_RECORD, (unsigned int)owner, statement[6]), *o;
  if ( !m || (int)m->e != n || memcmp(trace_words + m->d, flat, 4 * n) )
    return 0;
  o = next_call(INV_DRIVER_OBJREF, (unsigned int)statement, (unsigned int)owner);
  return o && o->c == m->value;
}

/* find_rewrite_use without making one: the first plain use of the identity, -1 not held */
static const unsigned int *use_of(const unsigned int *statement, const unsigned int *owner)
{
  const unsigned int *at;
  int ways;
  for ( at = (const unsigned int *)statement[7]; at && (at[3] || (const unsigned int *)at[4] != owner); at = (const unsigned int *)at[0] )
    ;
  return inv_find_rewrite_use((const unsigned char *)statement, owner, at, &ways) & (at ? 1 : 4) ? at : (const unsigned int *)-1;
}

int inv_find_vars_member(const unsigned int *first, const InvDriverCall *calls, int count, const unsigned int *words)
{
  const unsigned int *block, *statement, *owner;
  trace = calls, trace_count = count, trace_words = words, trace_at = 0;
  for ( block = first; block; block = (const unsigned int *)block[0] )
    for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1] )
      for ( owner = scope_owner_list_vars; owner; owner = (const unsigned int *)owner[0] )
      {
        unsigned int membership = owner[8];
        const unsigned int *records = (const unsigned int *)owner[21];
        int live_in, live_out, n = 0, counted = 0, k, records_n = 0;
        if ( membership == 0xffffffffu )
          continue;
        if ( (live_in = inv_bv_test_holds((const unsigned int *)statement[12], membership, 1)) < 0
          || (live_out = inv_bv_test_holds((const unsigned int *)statement[13], membership, 1)) < 0 )
          return -1;
        if ( records && (records_n = flatten(records, owner_records)) < 0 )
          return -1;
        if ( live_in || live_out )
        {
          if ( live_in )
          {
            if ( (n = flatten((const unsigned int *)statement[8], destination)) <= 0 || (records && n != records_n) )
              return -1;
            if ( records && and_any(destination, n) )
              counted = 1;
            else if ( !next_call(INV_DRIVER_BIND_USE_LIFE, (unsigned int)statement, (unsigned int)owner) )
              return 0;
          }
          if ( live_out )
          {
            if ( (n = flatten((const unsigned int *)statement[9], source)) <= 0 || (records && n != records_n) )
              return -1;
            if ( records && and_any(source, n) )
              counted += 2;
            else if ( !next_call(INV_DRIVER_BIND_USE_LIFE, (unsigned int)statement, (unsigned int)owner) )
              return 0;
          }
          if ( counted == 3 )
            for ( k = 0; k < n; ++k )
              destination[k] |= source[k];
          if ( counted && !merged(statement, owner, counted == 2 ? source : destination, n) )
            return 0;
        }
        else
        {
          const unsigned int *use = use_of(statement, owner), *chunk;
          if ( use == (const unsigned int *)-1 )
            return -1;
          if ( !use )
            continue;
          if ( (n = flatten((const unsigned int *)statement[9], destination)) <= 0 || (records && n != records_n) )
            return -1;
          if ( records && and_any(destination, n) )
          {
            if ( !merged(statement, owner, destination, n) )
              return 0;
          }
          else if ( ((const unsigned char *)use)[0x21] && ((const unsigned char *)use)[0x20] && ((const unsigned char *)use)[0x22] )
          {
            for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
              for ( k = 0; k < (int)chunk[1]; ++k )
              {
                if ( chunk[2 + k] >> 5 >= (unsigned int)n )
                  return -1;
                destination[chunk[2 + k] >> 5] |= bit_masks_vars[chunk[2 + k] & 31];
              }
            if ( !merged(statement, owner, destination, n) )
              return 0;
          }
          else
          {
            const InvDriverCall *s = next_call(INV_DRIVER_STATEMENT_BINDING, (unsigned int)owner, statement[6]), *o;
            if ( !s || !(o = next_call(INV_DRIVER_OBJREF, (unsigned int)statement, (unsigned int)owner)) || o->c != s->value )
              return 0;
          }
        }
      }
  return trace_at == trace_count;
}
