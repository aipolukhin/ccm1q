#include "compiler_abi.h"
int __cdecl single_use_reference(unsigned int *item);

int __cdecl single_use_reference(unsigned int *item)
{
  int *reference;
  int *only_use;

  if ( !item[1] && *(unsigned char *)(item[3] + 36) == 7 )
    return 0;
  only_use = 0;
  for ( reference = (int *)item[7]; reference; reference = (int *)*reference )
  {
    if ( reference[3] && *((unsigned char *)reference + 38) )
    {
      if ( *((char *)reference + 38) > 1 || only_use )
        return 0;
      only_use = reference;
    }
    if ( !reference[3] && *((unsigned char *)reference + 33) )
    {
      if ( *((unsigned char *)reference + 33) > 1u || only_use )
        return 0;
      only_use = reference;
    }
  }
  return only_use != 0;
}
