#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_inveflag_eflag_0x[];
extern SdsReuseEntry *reuse_entries;
extern char str_inveflag[];
extern char *register_names;
extern int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
extern int __cdecl count_flagged_nodes(SdsExpression *node, short node_flags);
SdsReuseEntry *__cdecl invalidate_flagged_expressions(short node_flags);

SdsReuseEntry *__cdecl invalidate_flagged_expressions(short node_flags)
{
  SdsReuseEntry *result;
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inveflag_eflag_0x, (unsigned short)node_flags);
  result = reuse_entries;
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_flagged_nodes(entry->expression, node_flags) )
    {
      if ( compiler_options.trace_instruction_selection )
        lib_printf(str_inveflag, (&register_names)[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
