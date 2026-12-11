/* Inverse of init_generation (0040acd1), from its code: the analysis state reset
   (reset_analysis_state: its pool freed back, vfree of DAT_004a2b40); with no block a new
   first block (new_block; DAT_004bd670, flags 8 or-ed, +0x18 and +0x1c none), the current
   block (DAT_004bd66c) it; the first block: when alone its target (+0x28) none and its
   tail anew (init_block_tail), the current block it; the second: the pools freed back
   (vfree of DAT_004a2b30 to the block, of the others while not the same pool, to 0), the
   reset hooks (004617f0, 0046a200, not traced), the first block's tail anew, the current
   block it, its next none, the index chunks none; a later one: the list cut at its
   predecessor (the template error without one), the current block it; then
   clear_globals_70b8, reuse_entries_clear(1) (the value its), shift_registers 0.  So the
   block list before (the first, its next, the block's predecessor) and the trace of those
   calls are a member when they are that rule's and the state now its
   (inv_init_generation_member: 1, or 0; -1 for the template error). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *first_block_initgen __asm__("DAT_004bd670");
extern unsigned int *current_block_initgen __asm__("DAT_004bd66c");
extern void *pool_2b30_initgen __asm__("DAT_004a2b30");
extern void *pool_2b38_initgen __asm__("DAT_004a2b38");
extern void *pool_2b40_initgen __asm__("DAT_004a2b40");
extern void *pool_2b5c_initgen __asm__("DAT_004a2b5c");
extern void *pool_2b3c_initgen __asm__("DAT_004a2b3c");
extern void *pool_2b4c_initgen __asm__("DAT_004a2b4c");
extern void *pool_2b44_initgen __asm__("DAT_004a2b44");
extern void *pool_2b48_initgen __asm__("DAT_004a2b48");
extern void *pool_2b50_initgen __asm__("DAT_004a2b50");
extern void *pool_2b54_initgen __asm__("DAT_004a2b54");
extern unsigned int index_chunks_initgen __asm__("DAT_004bd668");
extern char shift_registers_initgen __asm__("DAT_004bd6a0");
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static const InvDriverCall *expect(int kind, unsigned int a, unsigned int b)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a || trace[trace_at].b != b )
    return broken = 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
int inv_init_generation_member(const unsigned int *block, int value, const InvInitgenBefore *before, const InvDriverCall *calls, int count)
{
  const InvDriverCall *r;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  expect(INV_DRIVER_VFREE, (unsigned int)pool_2b40_initgen, 0);
  if ( !block )
  {
    const InvDriverCall *b = expect(INV_DRIVER_NEW_BLOCK, 0, 0);
    if ( !b || (unsigned int)first_block_initgen != b->value || !(first_block_initgen[1] & 8) || first_block_initgen[6] || first_block_initgen[7]
         || current_block_initgen != first_block_initgen )
      return 0;
  }
  else if ( block == before->first )
  {
    if ( !before->first_next && (first_block_initgen[10] || !expect(INV_DRIVER_INIT_TAIL, (unsigned int)first_block_initgen, 0) || current_block_initgen != first_block_initgen) )
      return 0;
  }
  else if ( block == before->first_next )
  {
    expect(INV_DRIVER_VFREE, (unsigned int)pool_2b30_initgen, (unsigned int)block);
    if ( pool_2b38_initgen != pool_2b30_initgen )
      expect(INV_DRIVER_VFREE, (unsigned int)pool_2b38_initgen, 0);
    if ( pool_2b30_initgen != pool_2b40_initgen )
      expect(INV_DRIVER_VFREE, (unsigned int)pool_2b40_initgen, 0);
    if ( pool_2b30_initgen != pool_2b5c_initgen )
      expect(INV_DRIVER_VFREE, (unsigned int)pool_2b5c_initgen, 0);
    expect(INV_DRIVER_VFREE, (unsigned int)pool_2b3c_initgen, 0), expect(INV_DRIVER_VFREE, (unsigned int)pool_2b4c_initgen, 0);
    expect(INV_DRIVER_VFREE, (unsigned int)pool_2b44_initgen, 0), expect(INV_DRIVER_VFREE, (unsigned int)pool_2b48_initgen, 0);
    expect(INV_DRIVER_VFREE, (unsigned int)pool_2b50_initgen, 0), expect(INV_DRIVER_VFREE, (unsigned int)pool_2b54_initgen, 0);
    expect(INV_DRIVER_INIT_TAIL, (unsigned int)first_block_initgen, 0);
    if ( broken || current_block_initgen != first_block_initgen || first_block_initgen[0] || index_chunks_initgen )
      return 0;
  }
  else
  {
    if ( !before->predecessor )
      return -1;
    if ( current_block_initgen != before->predecessor || before->predecessor[0] )
      return 0;
  }
  expect(INV_DRIVER_CLEAR_GLOBALS, 0, 0);
  r = expect(INV_DRIVER_REUSE_CLEAR, 1, 0);
  return !broken && trace_at == count && (int)r->value == value && !shift_registers_initgen;
}
