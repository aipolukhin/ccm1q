/* Inverse of reads_volatile (00485fd4), from its code: every call (a null tree too) counts
   poll_break_counter up (unsigned; 50 or more: poll_break, the counter 0); 0 for no tree;
   an indirection (19) gives 1 when its left's type is a pointer and volatile (ispvol), or
   not a pointer and the node's qualifier test (ccm_qualifier_test 0x80, 2) holds; then a
   leaf (0x10) the qualifier test; else the left, the right (not unary 0x20), for 96/97 the
   third, then the qualifier test.  The tree is not changed.  So for a tree its value and
   the number of calls (*visits) are read by those rules
   (inv_reads_volatile_holds: the value the last test's, as it returns it), and the counter
   before by inv_reads_volatile_poll_counter. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_volatile[98] __asm__("DAT_004bd5a0");
extern int __cdecl header_is_pointer_volatile(const void *header) __asm__("FUN_00485bb3");
extern int __cdecl ispvol_volatile(const void *header) __asm__("FUN_00485f64");
extern int __cdecl qualifier_test_volatile(const void *header, int qualifier_mask, int kind_mask) __asm__("FUN_00485dc3");
extern int poll_hook_pending_volatile __asm__("DAT_004bb904");
extern void *poll_hook_volatile __asm__("DAT_004bb90c");

static unsigned int calls;
static int too_deep;

static int reads(const InvNode *node, int depth)
{
  int op, f;
  ++calls;
  if ( !node )
    return 0;
  if ( depth > 4096 )
    return too_deep = 1, 0;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_volatile[op];
  if ( op == 19 )
  {
    InvType pointed = ((const InvNode *)node->left_1c)->type;
    if ( header_is_pointer_volatile(&pointed) ? ispvol_volatile(&pointed) : qualifier_test_volatile(node, 128, 2) )
      return 1;
  }
  if ( f & 0x10 )
    return qualifier_test_volatile(node, 128, 2);
  if ( reads((const InvNode *)node->left_1c, depth + 1) )
    return 1;
  if ( !(f & 0x20) && reads((const InvNode *)node->right_20, depth + 1) )
    return 1;
  if ( op == 96 || op == 97 )
    return reads((const InvNode *)node->third_24, depth + 1);
  return qualifier_test_volatile(node, 128, 2);
}

int inv_reads_volatile_holds(const InvNode *tree, int value, unsigned int *visits)
{
  int got;
  calls = 0, too_deep = 0, got = reads(tree, 0), *visits = calls;
  return too_deep ? -1 : got == value;
}

/* The counter before n counted calls ending at `after` (each: +1, 50 or more polled to 0):
   with no poll after - n (from -1 on: 0xffffffff counts to 0); with polls the last at call
   j = n - after: the counters whose first poll falls on j, j - 50, ...: b in 0..49 with
   b = 50 - j (mod 50), -1 when j = 51 (mod 50) and j >= 51, and 50..0xfffffffe (polled at
   the first call) when j = 1 (mod 50).  The values (polled[]: some poll ran) and the range
   (polled); their number, 0 for none (an after of 50 or more after a call). */
int inv_reads_volatile_poll_counter(unsigned int after, unsigned int visits, InvPollCounter *before)
{
  unsigned int j, r;
  memset(before, 0, sizeof(*before));
  if ( !visits )
    return before->values[0] = after, before->count = 1;
  if ( after >= 50 )
    return 0;
  if ( after + 1 >= visits )
    before->values[before->count] = after - visits, before->polled[before->count++] = 0;
  if ( after < visits )
  {
    j = visits - after, r = (50 - j % 50) % 50;
    before->values[before->count] = r, before->polled[before->count++] = 1;
    if ( r == 49 && j >= 51 )
      before->values[before->count] = 0xffffffffu, before->polled[before->count++] = 1;
    if ( j % 50 == 1 )
      before->range = 1, before->range_low = 50, before->range_high = 0xfffffffeu;
  }
  return before->count + before->range;
}

/* poll_break's hook: with a hook, a poll leaves its pending flag 0 (before any; nonzero:
   the hook ran, not modelled): 1 when the flag after is one a poll leaves, 0 not */
int inv_reads_volatile_poll_hook(int polled)
{
  return !polled || !poll_hook_volatile || !poll_hook_pending_volatile;
}
