#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl set_diagnostic_position(int);
extern int last_statement_symbol;
int __cdecl set_statement_position(int symbol);

int __cdecl set_statement_position(int symbol)
{
  if ( *(char *)(symbol + 20) < 32 || *(char *)(symbol + 20) > 79 )
    return set_diagnostic_position(0);
  if ( compiler_options.emit_debug_info )
  {
    if ( !compiler_options.limit_debug_info )
      last_statement_symbol = symbol;
  }
  return set_diagnostic_position(*(unsigned short *)(symbol + 18));
}
