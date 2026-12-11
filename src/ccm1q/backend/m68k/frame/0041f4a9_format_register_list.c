/* 0041f4a9 format_register_list (READ: appends the register list of a mask between two register indices; false for a single register) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *register_names __asm__("PTR_DAT_004abf78");
BOOL __cdecl format_register_list(char *list_at, int mask, int first_register, int last_register) __asm__("FUN_0041f4a9");

BOOL __cdecl format_register_list(char *list_at, int mask, int first_register, int last_register)
{
  int first_name; // [esp+10h] [ebp-8h]
  int names; // [esp+14h] [ebp-4h]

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
