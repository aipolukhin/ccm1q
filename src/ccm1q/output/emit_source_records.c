#include "compiler_abi.h"
extern unsigned int __cdecl toobj(int, unsigned int);
extern int internal_symbol_head;
int emit_source_records();

int emit_source_records()
{
  int result;
  int *source_symbol;
  int directory_symbol;

  toobj(internal_symbol_head, 0);
  source_symbol = (int *)internal_symbol_head;
  *(unsigned int *)(internal_symbol_head + 8) |= 8u;
  result = *source_symbol;
  directory_symbol = *source_symbol;
  if ( *source_symbol )
  {
    result = *(char *)(directory_symbol + 20);
    if ( result == 101 )
    {
      result = *source_symbol;
      if ( (*(unsigned char *)(directory_symbol + 8) & 8) == 0 )
      {
        toobj(directory_symbol, 0);
        *(unsigned int *)(directory_symbol + 8) |= 8u;
        return directory_symbol;
      }
    }
  }
  return result;
}
