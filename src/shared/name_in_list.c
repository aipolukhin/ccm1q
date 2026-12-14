#include "compiler_abi.h"

extern char name_list_kept;
extern SdsSymbol *name_list_head;
int lib_strcmp(const char *Str1, const char *Str2);
int name_in_list(char *Str2)
{
  if ( !name_list_kept )
    return 0;
  for ( const SdsSymbol *symbol = name_list_head; symbol; symbol = symbol->name_list_next )
  {
    if ( !lib_strcmp(symbol->name, Str2) )
      return 1;
  }
  return 0;
}
