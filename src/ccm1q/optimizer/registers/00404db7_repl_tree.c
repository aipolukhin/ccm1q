/* 00404db7 repl_tree (READ: repl_auto on every node of a tree (an INDIRECT as the load parent of its address), children unless class 0x10/0x20, a conditional's third) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern void __cdecl repl_auto(unsigned int event_index, SdsNodeCandidate *load_parent, SdsNodeCandidate *address_node, int allow_direct) __asm__("FUN_00404ec3");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl repl_tree(unsigned int event_index, SdsNodeCandidate *load_parent, int allow_direct) __asm__("FUN_00404db7");

void __cdecl repl_tree(unsigned int event_index, SdsNodeCandidate *load_parent, int allow_direct)
{
  int opcode; // [esp+Ch] [ebp-4h]

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( load_parent )
  {
    if ( load_parent->opcode == 19 )
      repl_auto(event_index, load_parent, (SdsNodeCandidate *)load_parent->value_or_left_1c, allow_direct);
    else
      repl_auto(event_index, nullptr, load_parent, allow_direct);
    opcode = (char)load_parent->opcode;
    if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
    {
      repl_tree(event_index, (SdsNodeCandidate *)load_parent->value_or_left_1c, allow_direct);
      if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
        repl_tree(event_index, (SdsNodeCandidate *)load_parent->value_hi_or_right_20, allow_direct);
      if ( opcode == 96 || opcode == 97 )
        repl_tree(event_index, (SdsNodeCandidate *)load_parent->flags_or_third_24, allow_direct);
    }
  }
}
