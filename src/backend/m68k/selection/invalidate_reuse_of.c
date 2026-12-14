#include "compiler_abi.h"
#include "expression_listing.h"
#include "driver_streams.h"
#include "register_reuse.h"
#include "expression_operands.h"
#include "register_text.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_invexp1_en[];
extern FILE debug_output_file;
extern char invalidated_register_trace_end[];
extern SdsReuseEntry *reuse_entries;
extern char str_invexp1[];
int reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
void invalidate_reuse_of(const SdsExpression *invalid_expression)
{
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_invexp1_en);
    print_debug_address(&debug_output_file, invalid_expression);
    lib_printf(invalidated_register_trace_end);
    dump_expression_node(invalid_expression);
  }
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_expression_occurrences(entry->expression, invalid_expression) )
    {
      if ( compiler_options.trace_instruction_selection )
        lib_printf(str_invexp1, register_names[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
  }
}
