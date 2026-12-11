/* 00461d2e free_objdef (BINARY_TAG: string free_objdef) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_free_objdef[] __asm__("s_free_objdef_004a86ec");
int *__cdecl free_objdef(int owner_address, int definition_index) __asm__("FUN_00461d2e");

int *__cdecl free_objdef(int owner_address, int definition_index)
{
  int *definition; // [esp+Ch] [ebp-4h]

  for ( definition = *(int **)(owner_address + 80); definition && (*((_BYTE *)definition + 20) || definition[1] != definition_index); definition = (int *)*definition )
    ;
  if ( !definition )
    ccm_template_error(str_free_objdef);
  *((_BYTE *)definition + 20) = 1;
  return definition;
}
