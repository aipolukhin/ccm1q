/* Removes the final pending member name when it has the same spelling as the current identifier. Its only caller overwrites EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl lib_strcmp(const char *first, const char *second);
extern char identifier_text[256];
void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *pending_names);

void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *pending_names)
{
  if ( pending_names && pending_names->count &&
       !lib_strcmp(identifier_text, pending_names->records[pending_names->count - 1]->name) )
    --pending_names->count;
}
