#include "compiler_abi.h"
extern void *derivation_cache;
int clear_derivation_cache();

int clear_derivation_cache()
{
  int result;
  int i;

  for ( i = 0; i < 128; ++i )
  {
    result = i;
    *(&derivation_cache + i) = 0;
  }
  return result;
}
