#include "compiler_abi.h"
extern char name_list_kept;
extern int name_list_head;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
int __cdecl name_in_list(char *Str2);

int __cdecl name_in_list(char *Str2)
{
  int i;

  if ( !name_list_kept )
    return 0;
  for ( i = name_list_head; i; i = *(unsigned int *)(i + 32) )
  {
    if ( !lib_strcmp((const char *)(i + 48), Str2) )
      return 1;
  }
  return 0;
}
