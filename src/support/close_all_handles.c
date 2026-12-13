#include "compiler_abi.h"
extern int __cdecl lib_close(int FileHandle);
int close_all_handles();

int close_all_handles()
{
  int result;
  int FileHandle;

  for ( FileHandle = 3; FileHandle < 512; ++FileHandle )
    result = lib_close(FileHandle);
  return result;
}
