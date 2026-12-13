#include "compiler_abi.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_invexp1_en[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char invalidated_register_trace_end[];
int dump_expression_node(int);
extern SdsReuseEntry *reuse_entries;
extern char str_invexp1[];
extern char *register_names;
int reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
int count_expression_occurrences(SdsExpression *node, int);
SdsReuseEntry *invalidate_reuse_of(int invalid_expression)
{
  SdsReuseEntry *result;
  SdsReuseEntry *next;
  SdsReuseEntry *entry;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_invexp1_en);
    print_hex_word(&debug_output_file, invalid_expression);
    lib_printf(invalidated_register_trace_end);
    dump_expression_node(invalid_expression);
  }
  result = reuse_entries;
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_expression_occurrences(entry->expression, invalid_expression) )
    {
      if ( compiler_options.trace_instruction_selection )
        lib_printf(str_invexp1, (&register_names)[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
