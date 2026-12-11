/* Inverse of shift_record_registers (004477a3), from its code: a register home (+0x14 97)
   has its register (+4) shifted (shift_register), the word set when it moved, the value
   the shifted one; else along its cells (+0, while of kind 81) each register cell (tag 1
   at bit 28 of +4) has its register (the low 28 bits sign-extended from bit 27) shifted,
   the word made the new register with tag 1 when it moved; the value the first cell's
   kind byte not 81 (signed), else 0.  So the trace of the shift_register calls gives each
   register before (its argument): a member when the calls are the walk's and the words now
   are the rule's (a moved cell's word before: the old register's low 28 bits, tag 1, bit
   31 any) (inv_shift_record_registers_member: 1, or 0); each shift's own state is its
   inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
static int register_of(unsigned int word)
{
  return (int)((word & 0x0fffffffu) | (word & 0x08000000u ? 0xf0000000u : 0));
}
int inv_shift_record_registers_member(const unsigned int *record, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *cell;
  int at = 0;
  if ( ((const unsigned char *)record)[20] == 97 )
  {
    if ( count != 1 || calls[0].kind != INV_DRIVER_SHIFT || (int)calls[0].value != value )
      return 0;
    return record[1] == calls[0].value;   /* (the register before the call's argument) */
  }
  for ( cell = (const unsigned int *)record[0]; cell; cell = (const unsigned int *)cell[0] )
  {
    if ( ((const unsigned char *)cell)[20] != 81 )
      return at == count && value == ((const signed char *)cell)[20];
    if ( (cell[1] >> 28 & 7) == 1 )
    {
      const InvDriverCall *s;
      if ( at >= count || (s = &calls[at++])->kind != INV_DRIVER_SHIFT )
        return 0;
      if ( (int)s->value != (int)s->a ? cell[1] != ((s->value & 0x0fffffffu) | 0x10000000u) : register_of(cell[1]) != (int)s->a )
        return 0;
    }
  }
  return at == count && value == 0;
}
