/* 00491670 close_all_handles (READ: the runtime's file handles 3..511 closed (0049c010)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm1q_ref_0049c010(int FileHandle) __asm__("FUN_0049c010");
int close_all_handles() __asm__("FUN_00491670");

int close_all_handles()
{
  int result; // eax
  int FileHandle; // [esp+Ch] [ebp-4h]

  for ( FileHandle = 3; FileHandle < 512; ++FileHandle )
    result = ccm1q_ref_0049c010(FileHandle);
  return result;
}
