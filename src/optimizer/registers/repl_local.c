#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_repl_local[];
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned int __cdecl allocate_action_bytes(int, size_t);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
char *__cdecl repl_local(int action);

char *__cdecl repl_local(int action)
{
  size_t name_length;
  int variable;

  if ( !*(unsigned int *)(action + 24) )
    ccm_template_error(str_repl_local);
  variable = *(unsigned int *)(action + 24);
  if ( *(unsigned char *)(variable + 20) == 102 && *(unsigned int *)(variable + 4) )
  {
    *(unsigned char *)(action + 21) = 20;
    return (char *)action;
  }
  else
  {
    *(unsigned char *)(action + 21) = 10;
    if ( *(unsigned char *)(variable + 20) == 97 )
    {
      *(unsigned int *)(action + 28) = *(unsigned int *)(variable + 4);
      *(unsigned char *)(action + 24) = 1;
    }
    else if ( *(unsigned int *)(variable + 4) )
    {
      *(unsigned int *)(action + 28) = -*(unsigned int *)(variable + 4);
      *(unsigned char *)(action + 24) = 2;
    }
    else
    {
      *(unsigned char *)(action + 24) = 4;
    }
    name_length = lib_strlen((const char *)(variable + 48));
    allocate_action_bytes(action + 32, name_length + 1);
    return lib_strcpy(*(char **)(action + 32), (const char *)(variable + 48));
  }
}
