/* 004320d0 get_compiler_list_entry (READ: IDA. Reads a slot from 16-entry blocks stored in either forward or reverse order.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_vlget[] __asm__("s_vlget_004a5ab0");
int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");

int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward)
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
