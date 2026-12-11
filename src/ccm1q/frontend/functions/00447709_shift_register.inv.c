/* Inverse of shift_register (00447709), from its code: a register already shifted (its
   entry in DAT_004bd400 not itself) gives the entry; else its scratch substitute
   (scratch_substitute of the scratch registers used DAT_004bdca4): none (-1) the register
   itself; one the entry, the substitute's mask added to the used ones and the register's
   taken off them and off DAT_004bdc24, the value the substitute.  So the entry, the used
   and taken words before and the trace (the one scratch_substitute call or none) are a
   member when the state now and the value are that rule's (inv_shift_register_member: 1,
   or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int shift_map_shift[24] __asm__("DAT_004bd400");
extern unsigned int scratch_used_shift __asm__("DAT_004bdca4");
extern unsigned int register_masks_shift[24] __asm__("DAT_004bc490");
extern unsigned int taken_shift __asm__("DAT_004bdc24");
int inv_shift_register_member(int reg, int value, int map_before, unsigned int used_before, unsigned int taken_before, const InvDriverCall *calls, int count)
{
  int sub;
  if ( reg < 0 || reg > 23 )
    return -1;
  if ( map_before != reg )
    return !count && value == map_before && shift_map_shift[reg] == map_before && scratch_used_shift == used_before && taken_shift == taken_before;
  if ( count != 1 || calls[0].kind != INV_DRIVER_SCRATCH || (int)calls[0].a != reg || calls[0].b != used_before )
    return 0;
  sub = (int)calls[0].value;
  if ( sub == -1 )
    return value == reg && shift_map_shift[reg] == reg && scratch_used_shift == used_before && taken_shift == taken_before;
  if ( sub < 0 || sub > 23 )
    return -1;
  return value == sub && shift_map_shift[reg] == sub && scratch_used_shift == ((used_before | register_masks_shift[sub]) & ~register_masks_shift[reg])
         && taken_shift == (taken_before & ~register_masks_shift[reg]);
}
