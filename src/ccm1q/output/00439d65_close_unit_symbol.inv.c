/* Inverse of close_unit_symbol (00439d65), from its code: with a unit symbol, for the
   "<system>" source without labels used its flag 8 set and its next's when that one is of
   class 101 (101: the unit's first); else an internal symbol of class 111 without a name
   (ccm_create_internal_symbol, not hashed).  So the flags 8 before are lost (any) in the
   first case, the internal symbol list before is the one before the new symbol in the other
   (ccm_create_internal_symbol's inverse), nothing changed without a unit symbol
   (inv_close_unit_symbol: 1 when the state after is one of those with the tail before given,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *unit_symbol_close __asm__("DAT_004bdb7c");
extern char labels_used_close __asm__("DAT_004bd6f8");
extern char source_file_name_close[1032] __asm__("DAT_004a3238");
extern char str_system_close[] __asm__("s_<system>_004a6408");
extern unsigned int *internal_symbol_tail_close __asm__("DAT_004bc81c");
int inv_close_unit_symbol(const unsigned int *tail_before)
{
  const unsigned int *next;
  InvInternalSymbol before;
  if ( !unit_symbol_close )
    return internal_symbol_tail_close == tail_before;
  if ( !labels_used_close && !strcmp(source_file_name_close, str_system_close) )
  {
    next = (const unsigned int *)unit_symbol_close[0];
    return internal_symbol_tail_close == tail_before && (unit_symbol_close[2] & 8) && (!next || ((const unsigned char *)next)[20] != 101 || (next[2] & 8));
  }
  return internal_symbol_tail_close != tail_before && inv_ccm_create_internal_symbol((const unsigned int *const *)&internal_symbol_tail_close, &before)
         && ((const unsigned char *)internal_symbol_tail_close)[20] == 111 && !before.name
         && (before.tail_none ? !tail_before : before.predecessor ? before.predecessor == tail_before : tail_before && tail_before[0] == (unsigned int)internal_symbol_tail_close);
}
