/* Inverse of parameter_bytes (00488125), from its code: from the descriptor each parameter
   record (next_parameter_record) up to the end symbol (class 115), its type copied
   (copy_words8 from the record's +24; int, kind 4, for none) and laid out as a parameter
   (allocate_member_offset mode 3, no context) into one byte count from 0; the count the value.
   So the trace of those calls (each layout's count before and after) and the value are a member
   when the code run on them gives them (inv_parameter_bytes_member: 1, or 0); each layout's own
   effects are allocate_member_offset's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parameter_bytes_member(unsigned int descriptor, int value, const InvDriverCall *calls, int count)
{
  unsigned int cursor = 0, record, counter = 0;
  int k = 0, bytes = 0;
  (void)descriptor;   /* (the first record is reached from it: the walk's own record) */
  for ( ;; )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_PARAMETER || (cursor && calls[k].a != cursor) )
      return 0;
    cursor = calls[k].a, record = calls[k++].b;
    if ( !inv_decay_operand_readable((const void *)record, 32) )
      return 0;
    if ( ((const unsigned char *)record)[20] == 115 )
      return k == count && value == bytes;
    if ( k + 1 >= count || calls[k].kind != INV_DRIVER_COPY8 || calls[k].b != record + 24 || calls[k + 1].kind != INV_DRIVER_ALLOCATE_OFFSET
         || calls[k + 1].b != calls[k].a || calls[k + 1].c != 3 || calls[k + 1].d || (counter && calls[k + 1].a != counter) || (int)calls[k + 1].e != bytes )
      return 0;
    counter = calls[k + 1].a, bytes = (int)calls[k + 1].out, k += 2;
  }
}
