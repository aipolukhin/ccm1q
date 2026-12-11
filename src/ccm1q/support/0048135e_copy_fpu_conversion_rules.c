/* 0048135e copy_fpu_conversion_rules (READ: conversion_rules = a copy (to the zero) of fpu_conversion_rules (FINTRZ.X inline) when target_cpu_flags byte 3 bit 3, else of fpu_library_fintrz_conversion_rules (__fintrz/__fuintrz); the value the last slot written (the zero). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *fpu_conversion_rules __asm__("PTR_DAT_004b46a8");
extern _UNKNOWN *fpu_library_fintrz_conversion_rules __asm__("PTR_DAT_004b46e0");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern _UNKNOWN *conversion_rules __asm__("PTR_DAT_004b42d4");
_DWORD *copy_fpu_conversion_rules() __asm__("FUN_0048135e");

_DWORD *copy_fpu_conversion_rules()
{
  _DWORD *last_slot; // eax
  _DWORD *destination_slot; // [esp+Ch] [ebp-Ch]
  _DWORD *source_cursor; // [esp+10h] [ebp-8h]
  _UNKNOWN **destination_cursor; // [esp+14h] [ebp-4h]

  if ( (target_cpu_flags_3 & 8) != 0 )
    source_cursor = &fpu_conversion_rules;
  else
    source_cursor = &fpu_library_fintrz_conversion_rules;
  destination_cursor = &conversion_rules;
  do
  {
    destination_slot = destination_cursor++;
    *destination_slot = *source_cursor++;
    last_slot = destination_slot;
  }
  while ( *destination_slot );
  return last_slot;
}
