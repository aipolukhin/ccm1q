/* 00431e23 find_identifier_in_record_list (READ: IDA checks every symbol name in the list of blocks. A signed count is at offset 4 and symbol pointers start at offset 8.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
extern char identifier_text __asm__("DAT_004be4e0");
SdsNominalRecordCandidate *__cdecl find_identifier_in_record_list(const void *) __asm__("FUN_00431e23");

SdsNominalRecordCandidate *__cdecl find_identifier_in_record_list(const void *head)
{
  for (const SdsNameListBlock *block = head; block; block = block->next)
  {
    for (int index = 0; index < block->count; ++index)
    {
      SdsNominalRecordCandidate *record = block->records[index];
      if (!lib_strcmp(&identifier_text, record->name_prefix_30))
        return record;
    }
  }
  return nullptr;
}
