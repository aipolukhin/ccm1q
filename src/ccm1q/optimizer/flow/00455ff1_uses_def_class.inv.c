/* Inverse of uses_def_class (00455ff1), from its code: 3 for a record without +4 whose block
   (+0xc) ends with kind 7; along the uses (by word 0): one with an alias class (+0xc) 3;
   one with an owner (+0x10) counts its byte +0x21, 3 past one such or with its +0x20 too;
   with +0x20 its definitions scanned (scan_defs: 1 makes the class 1, 3 gives 3); at the
   end 3 for no counted use, else 2 (1 after a scan of 1, 3 for no uses).  The state is
   not changed.  So the value is read by the same rule (the scans' values by
   inv_scan_defs_holds: the one of 1, 2, 3 that holds): 1 when it is the value, 0 not,
   -1 for a scan none of them holds. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int scan_value(const unsigned int *record, const unsigned int *owner)
{
  int v;
  for ( v = 1; v <= 3; ++v )
    if ( inv_scan_defs_holds(record, owner, v) == 1 )
      return v;
  return -1;
}

int inv_uses_def_class_holds(const unsigned int *record, const unsigned int *uses, int value)
{
  int counted = 0, result = uses ? 2 : 3, scanned;
  const unsigned char *bytes;
  if ( !record[1] && ((const unsigned char *)record[3])[36] == 7 )
    return value == 3;
  for ( ; uses; uses = (const unsigned int *)uses[0] )
  {
    bytes = (const unsigned char *)uses;
    if ( uses[3] )
      return value == 3;
    if ( !uses[4] )
      continue;
    counted += bytes[33];
    if ( counted > 1 || (bytes[33] && bytes[32]) )
      return value == 3;
    if ( !bytes[32] )
      continue;
    if ( (scanned = scan_value(record, (const unsigned int *)uses[4])) < 0 )
      return -1;
    if ( scanned == 1 )
      result = 1;
    else if ( scanned == 3 )
      return value == 3;
  }
  return value == (counted ? result : 3);
}
