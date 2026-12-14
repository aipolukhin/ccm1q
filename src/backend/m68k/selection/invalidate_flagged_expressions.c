#include "compiler_abi.h"
#include "register_reuse.h"
#include "expression_operands.h"
#include "register_text.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_inveflag_eflag_0x[];
extern SdsReuseEntry *reuse_entries;
extern char str_inveflag[];
int reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
void invalidate_flagged_expressions(unsigned short node_flags)
{
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inveflag_eflag_0x, (unsigned short)node_flags);
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_flagged_nodes(entry->expression, (short)node_flags) )
    {
      if ( compiler_options.trace_instruction_selection )
        lib_printf(str_inveflag, register_names[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
  }
}
