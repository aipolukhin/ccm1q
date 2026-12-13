#include "compiler_abi.h"
extern int unit_symbol;
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern char labels_used;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char source_file_name[1032];
extern char str_system[];
void close_unit_symbol();

void close_unit_symbol()
{
  int *unit;
  int next_symbol;

  if ( unit_symbol )
  {
    if ( !labels_used && !lib_strcmp(source_file_name, str_system) )
    {
      unit = (int *)unit_symbol;
      *(unsigned int *)(unit_symbol + 8) |= 8u;
      next_symbol = *unit;
      if ( next_symbol )
      {
        if ( *(unsigned char *)(next_symbol + 20) == 101 )
          *(unsigned int *)(next_symbol + 8) |= 8u;
      }
    }
    else
    {
      ccm_create_internal_symbol(&next_symbol, 0, 111, 0);
    }
  }
}
