/* Inverse of ccm_slot_type_matches (004853e1), from its code: the first reuse entry of the
   register; 0 without one, or when its expression is not an integer CONST without flag 8,
   or its class is smaller than the slot's; else its constant and the slot's under the
   slot class's size mask equal.  So for the slot and the reuse list the registers giving 1
   are those whose first entry is such a constant (inv_ccm_slot_type_matches_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void **reuse_entries_slot __asm__("DAT_004bb8a8");
extern int __cdecl header_is_integer_slot(void *header) __asm__("FUN_00485a6d");
extern int __cdecl backend_type_class_slot(void *header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes_slot(unsigned int type_class) __asm__("FUN_004863f0");

int inv_ccm_slot_type_matches_holds(int register_id, InvNode *slot, int value)
{
  void **entry;
  InvNode *e;
  int slot_size, in = 0;
  unsigned int mask;
  for ( entry = reuse_entries_slot; entry && *(short *)((char *)entry + 8) != register_id; entry = (void **)entry[0] )
    ;
  if ( entry && (e = (InvNode *)entry[3])->opcode_0a == 8 && !(e->flags_08 & 8) && header_is_integer_slot(e) )
  {
    slot_size = class_size_bytes_slot((unsigned int)backend_type_class_slot(slot));
    if ( class_size_bytes_slot((unsigned int)backend_type_class_slot(e)) >= slot_size )
    {
      mask = slot_size == 1 ? 0xffu : slot_size == 2 ? 0xffffu : 0xffffffffu;
      in = (mask & e->left_1c) == (mask & slot->left_1c);
    }
  }
  return in == (value != 0);
}
