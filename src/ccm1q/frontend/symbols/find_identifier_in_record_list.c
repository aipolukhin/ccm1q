#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl lib_strcmp(const char *, const char *);
extern char identifier_text;
SdsSymbol *__cdecl find_identifier_in_record_list(const void *);

SdsSymbol *__cdecl find_identifier_in_record_list(const void *head)
{
  for (const SdsNameListBlock *block = head; block; block = block->next)
  {
    for (int index = 0; index < block->count; ++index)
    {
      SdsSymbol *record = block->records[index];
      if (!lib_strcmp(&identifier_text, record->name))
        return record;
    }
  }
  return 0;
}
