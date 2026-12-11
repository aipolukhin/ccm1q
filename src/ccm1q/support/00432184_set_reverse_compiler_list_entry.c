/* 00432184 set_reverse_compiler_list_entry (READ: IDA. Stores a value in a reverse-ordered chain of 16-entry blocks.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_vlput[] __asm__("s_vlput_004a5ab8");
SdsNominalRecordCandidate *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsNominalRecordCandidate *value) __asm__("FUN_00432184");

SdsNominalRecordCandidate *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsNominalRecordCandidate *value)
{
  if ( count <= index )
    ccm_template_error(str_vlput);
  int block_index = index / 16;
  while ( ++block_index < (count + 15) / 16 )
    block = block->next;
  block->records[index % 16] = value;
  return value;
}
