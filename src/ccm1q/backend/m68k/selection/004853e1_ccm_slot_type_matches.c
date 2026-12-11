/* 004853e1. Find a register reuse entry and compare integer constants under the slot's byte,
 * halfword or word mask. */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type) __asm__("FUN_00485a6d");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
BOOL __cdecl ccm_slot_type_matches(int register_id, SdsNodeCandidate *slot_expression) __asm__("FUN_004853e1");

BOOL __cdecl ccm_slot_type_matches(int register_id, SdsNodeCandidate *slot_expression)
{
  SdsReuseEntryCandidate *entry = reuse_entries;
  while ( entry && entry->register_id != register_id )
    entry = entry->next;
  if ( !entry )
    return 0;

  SdsNodeCandidate *cached = entry->expression;
  if ( cached->opcode != 8 || (cached->flags_candidate & 8)
       || !ccm_header_is_integer(&cached->type_header) )
    return 0;

  int slot_width = class_size_bytes(backend_type_class(&slot_expression->type_header));
  if ( class_size_bytes(backend_type_class(&cached->type_header)) < slot_width )
    return 0;

  /* Rule expansion (0046ddc0) passes a constant with the matched node's type.
     The selector-9 rules admit only classes of width 1, 2 or 4 (004863f0). */
  unsigned int mask;
  switch ( slot_width )
  {
    case 1:
      mask = 0xffu;
      break;
    case 2:
      mask = 0xffffu;
      break;
    case 4:
      mask = 0xffffffffu;
      break;
    default:
      __builtin_unreachable();
  }
  return (cached->value_or_left_1c & mask) == (slot_expression->value_or_left_1c & mask);
}
