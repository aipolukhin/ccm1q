#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "driver_unit.h"
#include "symbol_kinds.h"

extern char labels_used;
int lib_strcmp(const char *Str1, const char *Str2);
extern char source_file_name[1032];
extern char str_system[];
void close_unit_symbol(void)
{
  SdsSymbol *next_symbol;

  if ( unit_symbol )
  {
    if ( !labels_used && !lib_strcmp(source_file_name, str_system) )
    {
      unit_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
      next_symbol = unit_symbol->next;
      if ( next_symbol )
      {
        if ( next_symbol->record_class == SDS_SYMBOL_SOURCE_DIRECTORY )
          next_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
      }
    }
    else
    {
      ccm_create_internal_symbol(0, SDS_SYMBOL_UNIT_END, 0);
    }
  }
}
