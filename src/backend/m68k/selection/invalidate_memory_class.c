#include "compiler_abi.h"
#include "m68k_selection.h"
#include "expression_listing.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_invmem_tc[];
extern SdsReuseEntry *reuse_entries;
extern char str_tcode_track_en_type_trktc[];
int reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
int chkalias(int, int);
void invalidate_memory_class(int write_type_class)
{
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_invmem_tc, write_type_class);
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( entry->memory_class && (!compiler_options.restrict_invalidation_to_aliasing_types || chkalias(write_type_class, entry->memory_class)) )
    {
      if ( compiler_options.trace_instruction_selection )
      {
        dump_expression_node(entry->expression);
        lib_printf(str_tcode_track_en_type_trktc, entry->memory_class);
      }
      reuse_list_remove(&reuse_entries, entry);
    }
  }
}
