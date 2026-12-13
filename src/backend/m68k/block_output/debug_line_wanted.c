#include "compiler_abi.h"
#include "options_file.h"
int __cdecl debug_line_wanted(int line_symbol);

int __cdecl debug_line_wanted(int line_symbol)
{
  int symbol_class;

  if ( line_symbol )
    symbol_class = *(char *)(line_symbol + 20);
  return compiler_options.emit_debug_info && (!compiler_options.limit_debug_info || line_symbol && (symbol_class < 32 || symbol_class > 79) && symbol_class != 80 && symbol_class != 101);
}
