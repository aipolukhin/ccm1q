/* 0045528d make_tagged_type (READ: a type header for the tag record (+0x14 't' struct 10, 'v' union 12, 'x' enum 9): no derivations, a one-entry table (allocate_derivation_table), index 0, entry 0 {0, the record} (set_derivation_at)) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern _DWORD __cdecl set_derivation_at(int, _DWORD, _DWORD, int) __asm__("FUN_0048587c");
int __cdecl make_tagged_type(int type_address, int tag_address) __asm__("FUN_0045528d");

int __cdecl make_tagged_type(int type_address, int tag_address)
{
  int record_class; // [esp+Ch] [ebp-4h]

  record_class = *(char *)(tag_address + 20);
  switch ( record_class )
  {
    case 't':
      *(_BYTE *)type_address = 10;
      break;
    case 'v':
      *(_BYTE *)type_address = 12;
      break;
    case 'x':
      *(_BYTE *)type_address = 9;
      break;
  }
  *(_BYTE *)(type_address + 1) = 0;
  allocate_derivation_table((_DWORD *)(type_address + 4), 1);
  *(_WORD *)(type_address + 2) = 0;
  return set_derivation_at(type_address, 0, 0, tag_address);
}
