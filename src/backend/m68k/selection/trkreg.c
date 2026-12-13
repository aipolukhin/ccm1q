#include "compiler_abi.h"
#include "options_file.h"
#include "register_reuse.h"

extern char clone_memory_class;
extern int clone_dependency_mask;
SdsExpression *backend_clone_expression_form(SdsExpression *source, int tracking_mode);
int lib_printf(const char *const Format, ...);
extern char str_trkreg_r_en[];
extern char *register_names;
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_dupflg_eind_regs[];
int dump_expression_node(int);
SdsReuseEntry *reuse_entry_allocate(void);
SdsReuseEntry *reuse_list_push(SdsReuseEntry **head, SdsReuseEntry *entry);
extern SdsReuseEntry *reuse_entries;
int find_register_node(SdsExpression *node, int);
void trkreg(int tracked_register, SdsExpression *tracked_expression, int duplicate, char entry_memory_class,
            unsigned int entry_dependency_mask)
{
  if ( duplicate )
  {
    clone_memory_class = 0;
    clone_dependency_mask = 0;
    tracked_expression = backend_clone_expression_form(tracked_expression, 1);
    if ( !tracked_expression || (!compiler_options.honor_volatile_qualifiers && clone_memory_class)
      || find_register_node(tracked_expression, tracked_register) )
      return;
  }
  else
  {
    clone_memory_class = entry_memory_class;
    clone_dependency_mask = entry_dependency_mask;
  }

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_trkreg_r_en, (&register_names)[tracked_register]);
    print_hex_word(&debug_output_file, (int)tracked_expression);
    lib_printf(str_dupflg_eind_regs, duplicate, clone_memory_class, clone_dependency_mask);
    dump_expression_node((int)tracked_expression);
  }
  SdsReuseEntry *new_entry = reuse_entry_allocate();
  new_entry->register_id = tracked_register;
  new_entry->memory_class = clone_memory_class;
  new_entry->expression = tracked_expression;
  new_entry->dependency_mask = clone_dependency_mask;
  reuse_list_push(&reuse_entries, new_entry);
}
