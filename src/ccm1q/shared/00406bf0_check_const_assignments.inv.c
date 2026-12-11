/* Inverse of check_const_assignments (00406bf0), from its code: every call (a null tree too)
   counts poll_break_counter up, polling (poll_break: the counter 0) at 10; a leaf (0x10) is
   left; another node checks its pending list (+0x10) first; an assignment (class 4) is
   reported ("assigning to a variable declared const": report_message_0x12, under opt_50 a
   trap stub) when const_assignment_allowed is clear and its left's type is const
   (ccm_qualifier_test 0x40, 1), then the flag cleared, its right checked, its left's symbol
   found (find_flagged_symbol, mask 0x100): 0 or 1 checks the left, 2 marks the symbol
   (+8 |= 0x4000); another node clears the flag and checks its left, its right (not unary),
   for 96 / 97 its third; the value the tree.  So the trace (the qualifier tests, the
   reports, the finds, in the recursion's order) and the tree give the flag, the counter and
   the marks after for the flag and counter before (inv_check_const_assignments_member: 1, or
   0; -1 for the trap stub's case). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char backend_opcode_class_flags_const[98] __asm__("DAT_004bd5a0");
extern char opt_50_dialect_const __asm__("DAT_004be690");
extern int const_assignment_allowed_const __asm__("DAT_004be884");
extern unsigned int poll_break_counter_const __asm__("DAT_004bedc0");
static const InvDriverCall *trace;
static int trace_count, cursor, allowed, failed;
static unsigned int counter;
static void check(const unsigned char *node, int depth)
{
  int op, f;
  if ( failed )
    return;
  if ( ++counter >= 10 )
    counter = 0;   /* (poll_break) */
  if ( !node )
    return;
  if ( depth > 4096 )
  {
    failed = -1;
    return;
  }
  op = (signed char)node[10], f = backend_opcode_class_flags_const[op];
  if ( f & 0x10 )
    return;
  check(*(const unsigned char *const *)(node + 16), depth + 1);
  if ( f & 4 )
  {
    const unsigned char *left = *(const unsigned char *const *)(node + 28);
    int found;
    if ( !allowed )
    {
      if ( cursor >= trace_count || trace[cursor].kind != INV_DRIVER_QUALIFIER || trace[cursor].a != (unsigned int)left || trace[cursor].b != 0x40
           || trace[cursor].c != 1 )
      {
        failed = 1;
        return;
      }
      if ( trace[cursor++].value )
      {
        if ( opt_50_dialect_const )
        {
          failed = -1;
          return;
        }
        if ( cursor >= trace_count || trace[cursor++].kind != INV_DRIVER_MESSAGE12 )
        {
          failed = 1;
          return;
        }
      }
    }
    allowed = 0;
    check(*(const unsigned char *const *)(node + 32), depth + 1);
    if ( failed )
      return;
    if ( cursor >= trace_count || trace[cursor].kind != INV_DRIVER_FIND_FLAGGED || trace[cursor].a != (unsigned int)left || trace[cursor].b != 256 )
    {
      failed = 1;
      return;
    }
    found = (int)trace[cursor].value;
    if ( found == 2 && !(((const unsigned int *)trace[cursor].c)[2] & 0x4000) )
    {
      failed = 1;
      return;
    }
    ++cursor;
    if ( found >= 0 && found <= 1 )
      check(left, depth + 1);
  }
  else
  {
    allowed = 0;
    check(*(const unsigned char *const *)(node + 28), depth + 1);
    if ( !(f & 0x20) )
      check(*(const unsigned char *const *)(node + 32), depth + 1);
    if ( op == 96 || op == 97 )
      check(*(const unsigned char *const *)(node + 36), depth + 1);
  }
}
int inv_check_const_assignments_member(const unsigned char *tree, const void *value, int allowed_before, unsigned int counter_before,
                                       const InvDriverCall *calls, int count)
{
  trace = calls, trace_count = count, cursor = 0, allowed = allowed_before, failed = 0, counter = counter_before;
  check(tree, 0);
  if ( failed )
    return failed < 0 ? -1 : 0;
  return cursor == count && value == tree && allowed == const_assignment_allowed_const && counter == poll_break_counter_const;
}
