#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *register_names;
int __cdecl format_register_list(char *list_at, int mask, int first_register, int last_register);

int __cdecl format_register_list(char *list_at, int mask, int first_register, int last_register)
{
  int first_name;
  int names;

  first_name = 1;
  names = 0;
  while ( last_register >= first_register )
  {
    if ( ((1 << first_register) & mask) != 0 )
    {
      ++names;
      if ( !first_name )
        *list_at++ = 47;
      first_name = 0;
      lib_strcpy(list_at, (&register_names)[first_register]);
      while ( *list_at )
        ++list_at;
    }
    ++first_register;
  }
  return names > 1;
}
