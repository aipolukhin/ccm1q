/* Stores a value in a reverse-ordered chain of 16-entry blocks. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *);
extern char str_vlput[];
SdsSymbol *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsSymbol *value);

SdsSymbol *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsSymbol *value)
{
  if ( count <= index )
    ccm_template_error(str_vlput);
  int block_index = index / 16;
  while ( ++block_index < (count + 15) / 16 )
    block = block->next;
  block->records[index % 16] = value;
  return value;
}
