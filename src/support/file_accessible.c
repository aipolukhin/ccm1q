#include "compiler_abi.h"
extern int __cdecl lib_access(const char *FileName, int AccessMode);
extern int __cdecl lib_stat(const char *const FileName, struct _stat32 *const Stat);
int __cdecl file_accessible(char *FileName, int AccessMode);

int __cdecl file_accessible(char *FileName, int AccessMode)
{
  struct _stat32 Stat;

  if ( lib_access(FileName, 0) )
    return 0;
  if ( AccessMode && lib_access(FileName, AccessMode) )
    return 0;
  lib_stat(FileName, &Stat);
  return (CCM1Q_HIGH_U8(Stat.st_mode) & 0xF0) != 0x40;
}
