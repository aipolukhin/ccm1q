/* 0049554e file_accessible (READ: a file that exists (and has the access asked) and is not a directory (0049ec70, stat)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm1q_ref_0049ec70(const char *FileName, int AccessMode) __asm__("FUN_0049ec70");
extern int __cdecl lib_stat(const char *const FileName, struct _stat32 *const Stat) __asm__("__stat");
BOOL __cdecl file_accessible(char *FileName, int AccessMode) __asm__("FUN_0049554e");

BOOL __cdecl file_accessible(char *FileName, int AccessMode)
{
  struct _stat32 Stat; // [esp+10h] [ebp-24h] BYREF

  if ( ccm1q_ref_0049ec70(FileName, 0) )
    return 0;
  if ( AccessMode && ccm1q_ref_0049ec70(FileName, AccessMode) )
    return 0;
  lib_stat(FileName, &Stat);
  return (HIBYTE(Stat.st_mode) & 0xF0) != 0x40;
}
