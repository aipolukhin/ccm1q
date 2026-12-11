/* Inverse of find_reused_register (00484db6), from its code: no reuse entries, or an operand
   in place under opcode 59, give -1; the expression's opcode (at entry: a claim makes it a
   register) decides: a constant (8) unflagged and not under 33 gives -1 under 92 / 93,
   while crunching_stack_pop, or as an operand not in place of 57 / 58; a register (10) -1;
   a reference (12/13) -1 unless reuse_address_nodes; the others are searched.  Unless
   skipped, each entry whose register is not busy (ccm_busy_register_mask) is compared
   (ccm_same_expression, compare_saw_volatile cleared): the first equal one without a
   volatile read whose register the expression root does not use (tree_uses_register_mask)
   is claimed for it in lookup mode 0 (claim_reused_register, not kept), the value its
   register (-1 in lookup mode 2 when it is taken: registers_taken).  An indirection (19)
   through a register then tries, for each entry of that register, the indirection rebased
   on a copy of its expression typed as the pointer (backend_copy_expression_node twice)
   against every entry the same way.  Not found: -1, in lookup mode 0 after claiming the
   indirection's operand tree (claim_reused_registers_in_tree) for an unflagged (9) one.  So
   the expression before, the entries at entry, the busy mask before and the trace (the
   compares with their volatile flag, the root tests, the copies, the claims' pre-order
   records) give the value (inv_find_reused_register_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_find[24] __asm__("DAT_004bc490");
extern unsigned int registers_taken_find __asm__("DAT_004bdc24");
extern char crunching_stack_pop_find __asm__("DAT_004bc460");
extern char reuse_address_nodes_find __asm__("DAT_004ac110");
extern void *codegen_expression_root_find __asm__("DAT_004bdca0");

/* one walk over the entries: 1 found (its register), 0 not found, -1 another trace */
static int compared_in_order(unsigned int expression, unsigned int searched_expression, const InvReuseEntrySnapshot *entries, int entry_count,
                             unsigned int busy_before, int lookup_mode, const InvDriverCall *calls, int count, int *at, int *found_register)
{
  int j;
  for ( j = 0; j < entry_count; ++j )
  {
    int reg = entries[j].register_id;
    if ( reg < 0 || reg >= 24 )
      return -1;
    if ( register_masks_find[reg] & busy_before )
      continue;
    if ( *at >= count || calls[*at].kind != INV_DRIVER_SAME_EXPRESSION || calls[*at].a != expression || calls[*at].b != entries[j].expression )
      return -1;
    if ( !calls[*at].value || calls[*at].c )
    {
      ++*at;
      continue;
    }
    ++*at;
    if ( *at >= count || calls[*at].kind != INV_DRIVER_TREE_USES || calls[*at].a != (unsigned int)codegen_expression_root_find || (int)calls[*at].b != reg )
      return -1;
    if ( calls[(*at)++].value )
      continue;
    if ( !lookup_mode )
    {
      if ( *at >= count || calls[*at].kind != INV_DRIVER_CLAIM || calls[*at].a != searched_expression || (short)calls[*at].b != (short)reg || calls[*at].c )
        return -1;
      ++*at;
    }
    *found_register = lookup_mode == 2 && (register_masks_find[reg] & registers_taken_find) ? -1 : reg;
    return 1;
  }
  return 0;
}

int inv_find_reused_register_member(const unsigned char *expression_before, unsigned int searched_expression, int skip_search, int lookup_mode,
                                    int context_opcode, int operand_in_place, const InvReuseEntrySnapshot *entries, int entry_count, unsigned int busy_before,
                                    int value, const InvDriverCall *calls, int count)
{
  int opcode = (signed char)expression_before[10], flags = *(const unsigned short *)(expression_before + 8), at = 0, got, reg;
  if ( !entry_count || (context_opcode == 59 && operand_in_place) )
    return count == 0 && value == -1;
  switch ( opcode )
  {
  case 8:
    if ( !(flags & 8) && context_opcode != 33
         && (context_opcode == 93 || context_opcode == 92 || crunching_stack_pop_find || ((context_opcode == 57 || context_opcode == 58) && !operand_in_place)) )
      return count == 0 && value == -1;
    break;
  case 10:
    return count == 0 && value == -1;
  case 12:
  case 13:
    if ( !reuse_address_nodes_find )
      return count == 0 && value == -1;
    break;
  }
  if ( !skip_search )
  {
    got = compared_in_order(searched_expression, searched_expression, entries, entry_count, busy_before, lookup_mode, calls, count, &at, &reg);
    if ( got )
      return got == 1 && at == count && value == reg;
    if ( opcode == 19 )
    {
      const unsigned char *pointer = (const unsigned char *)*(const unsigned int *)(expression_before + 28);
      int j;
      if ( pointer[10] == 10 )
        for ( j = 0; j < entry_count; ++j )
        {
          if ( entries[j].register_id != *(const int *)(pointer + 28) )
            continue;
          if ( at + 1 >= count || calls[at].kind != INV_DRIVER_COPY_NODE || calls[at].a != entries[j].expression || calls[at + 1].kind != INV_DRIVER_COPY_NODE
               || calls[at + 1].a != searched_expression )
            return 0;
          at += 2;
          got = compared_in_order(calls[at - 1].value, searched_expression, entries, entry_count, busy_before, lookup_mode, calls, count, &at, &reg);
          if ( got )
            return got == 1 && at == count && value == reg;
        }
    }
  }
  if ( value != -1 )
    return 0;
  if ( !lookup_mode && opcode == 19 && !(flags & 9) )
    return count == at + 1 && calls[at].kind == INV_DRIVER_CLAIM_TREE && calls[at].a == *(const unsigned int *)(expression_before + 28) && !calls[at].b
           && (int)calls[at].c == opcode && calls[at].d == 1;
  return count == at;
}

/* the generating direction: the registers an emission reads holding a value the reuse list tracks
   (inv_codexp_cached_set, the incoming registers only).  find_reused_register in lookup mode 0 claims the register it
   finds (claim_reused_register: busy for the expression, ccm_busy_register_mask), so the expression's own loads take
   another one (the recorded example's switch selector: A0 holds *HWD.Cursor from the statement before, the
   sum's load MOVE.L _HWD+0x1FA,A1; traced: the original compiler trace
   analysis/phase12/traces/reused-busy-v1.txt).  The busy mask, 0 with the switch off.  O(registers) */
unsigned int inv_find_reused_register_claimed(void)
{
  unsigned int busy = 0;
  int r;
  if ( inv_rules_off("find_reused_register_claimed") )
    return 0;
  for ( r = 0; r < 16; ++r )
    if ( inv_codexp_cached_set[r] )
      busy |= 1u << r;
  return busy;
}
