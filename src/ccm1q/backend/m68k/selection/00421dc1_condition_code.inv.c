/* Inverse of condition_code (00421dc1), from its code: under opt_1c the value is
   condition_never_code and nothing else; otherwise the node becomes the expression root
   (codegen_expression_root) and is tested (test_condition with the jump pair), the value
   the test's.  So the trace (the test's pre-order record) and the root after give the node
   and the pair; the root before is overwritten: any (inv_condition_code_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_1c_condition __asm__("DAT_004be65c");
extern int condition_never_code_condition __asm__("DAT_004bc790");
extern unsigned int codegen_expression_root_condition __asm__("DAT_004bdca0");
int inv_condition_code_member(unsigned int node, unsigned int jump_pair, int value, const InvDriverCall *calls, int count)
{
  if ( opt_1c_condition )
    return count == 0 && value == condition_never_code_condition;
  return count == 1 && calls[0].kind == INV_DRIVER_TEST_CONDITION && calls[0].a == node && calls[0].b == jump_pair && (int)calls[0].value == value
         && codegen_expression_root_condition == node;
}

/* The generating inverse (phase 12.2 task 7): a block's condition lines and the branch's condition code -> the
   condition trees (inv_condition_code_generate): condition_code (00421dc1) is test_condition (00421e02): crunch of the
   tree under flag 1, the code it leaves the node's (5); the branch genblk prints takes that code or its negation
   (condition_code_map DAT_004bd460, the false target's jump): the trees whose crunch leaves the code (link 6, a view
   after of node 5 with it) or, `negated` (the caller does not know which target the branch takes), one the map gives
   it.  O(link 6) */
extern int condition_code_map_condition[] __asm__("DAT_004bd460");
int inv_condition_code_generate(char (*lines)[INV_LINE], int count, int cc, int negated, const InvGenState *state, InvGenTree *out, int max,
                                int *total)
{
  InvGenTree after;
  InvGenNode n;
  int w, found = 0, part;
  *total = 0;
  for ( w = 0; w < 32 && found < max; ++w )
  {
    if ( w != cc && (!negated || condition_code_map_condition[w] != cc) )
      continue;
    memset(&n, 0, sizeof(n));
    n.opcode = 5, n.value = w, n.classes = 0xffffffffu, n.left = n.right = -1, n.sign = -1;
    after.count = 0, after.after = -1, after.root = inv_gen_add(&after, &n);
    found += inv_crunch_generate(lines, count, &after, after.root, state, out + found, max - found, &part);
    *total += part;
  }
  return found;
}
