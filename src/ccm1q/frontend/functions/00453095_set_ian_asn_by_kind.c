/* 00453095 set_ian_asn_by_kind (READ: kind 1: set_ian_asn(record, 0, register_masks[index]); else set_ian_asn(record, index, 0) (extend_lives)) */
#include "ccm1q_raw.h"
extern int __cdecl set_ian_asn(int, int, int) __asm__("FUN_00406678");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
int __cdecl set_ian_asn_by_kind(int statement_address, int location_kind, int location_index) __asm__("FUN_00453095");

int __cdecl set_ian_asn_by_kind(int statement_address, int location_kind, int location_index)
{
  if ( location_kind == 1 )
    return set_ian_asn(statement_address, 0, register_masks[location_index]);
  else
    return set_ian_asn(statement_address, location_index, 0);
}
