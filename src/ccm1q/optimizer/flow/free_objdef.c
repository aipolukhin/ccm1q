#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_free_objdef[];
int *__cdecl free_objdef(int owner_address, int definition_index);

int *__cdecl free_objdef(int owner_address, int definition_index)
{
  int *definition;

  for ( definition = *(int **)(owner_address + 80); definition && (*((unsigned char *)definition + 20) || definition[1] != definition_index); definition = (int *)*definition )
    ;
  if ( !definition )
    ccm_template_error(str_free_objdef);
  *((unsigned char *)definition + 20) = 1;
  return definition;
}
