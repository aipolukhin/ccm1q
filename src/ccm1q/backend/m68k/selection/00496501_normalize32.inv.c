/* Inverse of normalize32 (00496501), from its code: 0 for a record whose hi word has its top
   bit set or is 0 (the record left); else the hi word's leading zeros (leading_zero_count) and
   the hi word shifted left by them (shift_word_left, fill 0: its top bit now set).  So a record
   is a member of a value's preimage when it gives that value (inv_normalize32: 1, or 0), and
   the hi word after is the record's shifted by the value (inv_normalize32_after). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_normalize32(int value, const InvRecord16 *record)
{
  if ( record->hi >> 31 || !record->hi )
    return value == 0;
  return value == __builtin_clz(record->hi);
}

unsigned int inv_normalize32_after(int value, const InvRecord16 *record)
{
  return value ? record->hi << value : record->hi;
}
