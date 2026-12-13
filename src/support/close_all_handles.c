#include "compiler_abi.h"

int lib_close(int FileHandle);
int close_all_handles(void)
{
  int result;
  int FileHandle;

  for ( FileHandle = 3; FileHandle < 512; ++FileHandle )
    result = lib_close(FileHandle);
  return result;
}
