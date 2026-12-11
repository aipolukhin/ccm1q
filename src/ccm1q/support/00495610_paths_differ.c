/* 00495610 paths_differ (READ: two path texts compared character by character: equal ones, with fold_path_case the same letter in either case (ascii_lower), and / against \ alike; the value 1 when they differ (a mismatch or a longer second), 0 when the same. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char fold_path_case __asm__("DAT_004b5ea0");
extern int __cdecl ascii_lower(int) __asm__("FUN_004925d0");
BOOL __cdecl paths_differ(_BYTE *first_path, _BYTE *second_path) __asm__("FUN_00495610");

BOOL __cdecl paths_differ(_BYTE *first_path, _BYTE *second_path)
{
  int first_folded; // ebx

  while ( *first_path )
  {
    if ( *first_path != *second_path )
    {
      if ( !fold_path_case || (first_folded = ascii_lower((char)*first_path), first_folded != ascii_lower((char)*second_path)) )
      {
        if ( (*first_path != 47 || *second_path != 92) && (*second_path != 47 || *first_path != 92) )
          return 1;
      }
    }
    ++first_path;
    ++second_path;
  }
  return *second_path != 0;
}
