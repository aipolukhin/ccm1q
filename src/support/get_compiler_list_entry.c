/* Reads a slot from 16-entry blocks stored in either forward or reverse order. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char ccm_template_error(char *);
extern char str_vlget[];
int get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward)
{
  if ( count <= index )
    ccm_template_error(str_vlget);

  int block_index = index / 16;
  if ( forward )
  {
    for (; block_index > 0; --block_index)
      block = block->next;
  }
  else
  {
    while ( (count + 15) / 16 > ++block_index )
      block = block->next;
  }
  return (int)block->records[index % 16];
}
