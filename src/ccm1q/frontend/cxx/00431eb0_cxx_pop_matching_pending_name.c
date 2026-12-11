/* 00431eb0 cxx_pop_matching_pending_name (READ: IDA. Removes the final pending member name when it has the same spelling as the current identifier. Its only caller overwrites EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl lib_strcmp(const char *first, const char *second) __asm__("_strcmp");
extern char identifier_text[256] __asm__("DAT_004be4e0");
void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *pending_names) __asm__("FUN_00431eb0");

void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *pending_names)
{
  if ( pending_names && pending_names->count &&
       !lib_strcmp(identifier_text, pending_names->records[pending_names->count - 1]->name_prefix_30) )
    --pending_names->count;
}
