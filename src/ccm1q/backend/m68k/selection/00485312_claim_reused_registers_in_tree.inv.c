/* Inverse of claim_reused_registers_in_tree (00485312), from its code: a subtree has its
   reused register searched (find_reused_register with the skip flag, 0, the parent opcode
   and the in-place flag), then, unless its opcode (read after: the search may make it a
   register) is a leaf (class flag 0x10), its left child (skip = the flags' 0x84, in place),
   unless unary (0x20) its right child, unless binary (0x40) its third, each with its opcode
   as the parent.  The recursion is the function's own call (not through its link label), so
   the trace is the searches' pre-order records of every visited node in that order; the
   subtree after gives the opcodes and children (inv_claim_reused_registers_in_tree_member:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char backend_opcode_class_flags_claim[98] __asm__("DAT_004bd5a0");

static int searched_in_order(const unsigned char *subtree, int skip_search, int parent_opcode, int operand_in_place, const InvDriverCall *calls, int count,
                             int *at)
{
  const unsigned int *children = (const unsigned int *)(subtree + 28);
  const InvDriverCall *search;
  int opcode, flags;
  if ( !subtree )
    return 1;
  if ( *at >= count )
    return 0;
  search = &calls[(*at)++];
  if ( search->kind != INV_DRIVER_FIND_REUSED || search->a != (unsigned int)subtree || (int)search->b != skip_search || search->c
       || (int)search->d != parent_opcode || (int)search->e != operand_in_place )
    return 0;
  opcode = (signed char)subtree[10], flags = backend_opcode_class_flags_claim[opcode];
  if ( flags & 0x10 )
    return 1;
  if ( !searched_in_order((const unsigned char *)children[0], flags & 0x84, opcode, 1, calls, count, at) )
    return 0;
  if ( flags & 0x20 )
    return 1;
  if ( !searched_in_order((const unsigned char *)children[1], 0, opcode, 0, calls, count, at) )
    return 0;
  return (flags & 0x40) || searched_in_order((const unsigned char *)children[2], 0, opcode, 0, calls, count, at);
}

int inv_claim_reused_registers_in_tree_member(const unsigned char *subtree, int skip_search, int parent_opcode, int operand_in_place,
                                               const InvDriverCall *calls, int count)
{
  int at = 0;
  return searched_in_order(subtree, skip_search, parent_opcode, operand_in_place, calls, count, &at) && at == count;
}
