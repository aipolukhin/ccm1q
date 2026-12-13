#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_invmem_tc[];
extern SdsReuseEntry *reuse_entries;
extern int __cdecl dump_expression_node(int);
extern char str_tcode_track_en_type_trktc[];
extern int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
extern int __cdecl chkalias(int, int);
int __cdecl invalidate_memory_class(int write_type_class);

int __cdecl invalidate_memory_class(int write_type_class)
{
  int result;
  int next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_invmem_tc, write_type_class);
  result = (int)reuse_entries;
  for ( entry = reuse_entries; entry; entry = (SdsReuseEntry *)next )
  {
    next = (int)entry->next;
    if ( entry->memory_class && (!compiler_options.restrict_invalidation_to_aliasing_types || chkalias(write_type_class, entry->memory_class)) )
    {
      if ( compiler_options.trace_instruction_selection )
      {
        dump_expression_node((int)entry->expression);
        lib_printf(str_tcode_track_en_type_trktc, entry->memory_class);
      }
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
