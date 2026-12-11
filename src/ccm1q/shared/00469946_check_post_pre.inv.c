/* Inverse of check_post_pre (00469946), from its code: nothing without opt_67; over the
   pending post/pre increments (the list reset_counter_once(0) gives, by +0x18): the read (the
   increment's statement +0x14, its +0x1c) copied (backend_copy_expression_node) into a post or
   pre increment node (92 with flag 1, else 93) of the read and the step (make_typed_constant
   of +0x1c in long) matched against the increment rules (backend_match_operand_rule_list of
   004aa0b0): matched, the read and the new node swap their words (the read the increment, its
   operand the read's old words) and the increment is flagged 2; else the statement's flags
   0x30 cleared and the read replaced by a += of its copy and +-1 (make_int_constant,
   make_assignment 52), for a post one less the step again in the read's type
   (ccm1q_construct_72, backend_convert_expression_type), flagged 4.  So the trace and the
   state after give the increments' flags before (bits 2 and 4 free where set), the statements'
   flags before (bits 0x30 free) and the reads' words before (a matched one: its operand's
   words now; another: its copy's) (inv_check_post_pre_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_67_post_pre __asm__("DAT_004be6a7");
extern unsigned int long_type_header_post_pre[2] __asm__("DAT_004b4b78");
extern unsigned int increment_rules_post_pre __asm__("PTR_DAT_004aa0b0");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_check_post_pre_member(const InvDriverCall *calls, int count, InvPostPreEntry *entries, int max, int *entry_count)
{
  unsigned int increment, read, copy, step;
  int k = 0, post;
  *entry_count = 0;
  if ( !opt_67_post_pre )
    return count == 0;
  if ( !record_is(calls, count, k, INV_DRIVER_RESET_ONCE, 0) )
    return 0;
  for ( increment = calls[k++].value; increment; increment = *(const unsigned int *)(increment + 24) )
  {
    InvPostPreEntry *e;
    if ( *entry_count >= max )
      return 0;
    e = &entries[(*entry_count)++];
    read = *(const unsigned int *)(*(const unsigned int *)(increment + 20) + 28), post = ((const unsigned char *)increment)[32] & 1;
    step = *(const unsigned int *)(increment + 28);
    if ( !record_is(calls, count, k, INV_DRIVER_COPY_NODE, read) || !record_is(calls, count, k + 1, INV_DRIVER_TYPED_CONSTANT, step)
         || calls[k + 1].b != (unsigned int)long_type_header_post_pre || !record_is(calls, count, k + 2, INV_DRIVER_MATCH_RULES, (unsigned int)&increment_rules_post_pre)
         || calls[k + 2].b != calls[k].value || calls[k + 2].c != 0 || calls[k + 2].d != 0xffffffffu || calls[k + 2].e != 0 )
      return 0;
    copy = calls[k].value, e->increment = increment, e->read = read, e->statement = *(const unsigned int *)(increment + 20);
    if ( calls[k + 2].value )
    {
      const InvNode *r = (const InvNode *)read;
      k += 3;
      if ( r->opcode_0a != (post ? 92 : 93) || r->left_1c != copy || r->right_20 != calls[k - 2].value || !(((const unsigned char *)increment)[32] & 2) )
        return 0;
      e->words_from = copy, e->matched = 1;   /* (the read's words before: the copy's now, swapped) */
      continue;
    }
    k += 3;
    if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, (int)step <= 0 ? 0xffffffffu : 1u) || !record_is(calls, count, k + 1, INV_DRIVER_COPY_NODE, read)
         || !record_is(calls, count, k + 2, INV_DRIVER_MAKE_ASSIGNMENT, 52) || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != calls[k].value )
      return 0;
    e->words_from = calls[k + 1].value, e->matched = 0, k += 3;   /* (the read's words before: its copy's) */
    if ( post )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, (int)step <= 0 ? 1u : 0xffffffffu) || !record_is(calls, count, k + 1, INV_DRIVER_CONSTRUCT, 0x40d422)
           || calls[k + 1].b != calls[k - 1].value || calls[k + 1].c != calls[k].value || !record_is(calls, count, k + 2, INV_DRIVER_CONVERT, calls[k + 1].value) )
        return 0;
      k += 3;
    }
    if ( !(((const unsigned char *)increment)[32] & 4) || (*(const unsigned short *)(e->statement + 8) & 0x30) )
      return 0;
  }
  return k == count;
}
