/* 00452fad home_fits_entry (READ: a variable home (+0x5c kind 97 a register, else a frame offset +0x58) checked against the record's entry (get_ian_asn_entry): the register's mask free of its flags, or the offset plus the type's size (sizeof_units) within its minimum; a positive offset fits) */
#include "ccm1q_raw.h"
extern __int64 __cdecl get_ian_asn_entry(int a1) __asm__("FUN_004065e7");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
int __cdecl home_fits_entry(int symbol, int home, int record, _DWORD *kind_out, int *place_out) __asm__("FUN_00452fad");

int __cdecl home_fits_entry(int symbol, int home, int record, _DWORD *kind_out, int *place_out)
{
  __int64 entry; // [esp+14h] [ebp-8h]

  if ( *(_BYTE *)(home + 92) == 97 )
    *kind_out = 1;
  else
    *kind_out = 2;
  *place_out = *(_DWORD *)(home + 88);
  if ( *kind_out == 2 && *place_out > 0 )
    return 1;
  entry = get_ian_asn_entry(record);
  if ( *kind_out == 1 )
    return (register_masks[*place_out] & HIDWORD(entry)) == 0;
  else
    return sizeof_units((SdsTypeHeaderCandidate *)(*(_DWORD *)(symbol + 36) + 24)) + *place_out <= (int)entry;
}
