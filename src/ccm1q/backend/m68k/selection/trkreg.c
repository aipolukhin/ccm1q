#include "compiler_abi.h"
#include "options_file.h"
extern char clone_memory_class;
extern int clone_dependency_mask;
extern SdsExpression *__cdecl backend_clone_expression_form(unsigned int *, int);
extern int lib_printf(const char *const Format, ...);
extern char str_trkreg_r_en[];
extern char *register_names;
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_dupflg_eind_regs[];
extern int __cdecl dump_expression_node(int);
extern SdsReuseEntry *__cdecl reuse_entry_allocate(void);
extern SdsReuseEntry *__cdecl reuse_list_push(SdsReuseEntry **head, SdsReuseEntry *entry);
extern SdsReuseEntry *reuse_entries;
extern int __cdecl find_register_node(SdsExpression *node, int);
SdsExpression *__cdecl trkreg(int tracked_register, SdsExpression *tracked_expression, int duplicate, char entry_memory_class, SdsExpression *entry_dependency_mask);

SdsExpression *__cdecl trkreg(int tracked_register, SdsExpression *tracked_expression, int duplicate, char entry_memory_class, SdsExpression *entry_dependency_mask)
{
  SdsExpression *result;
  SdsReuseEntry *new_entry;

  if ( duplicate )
  {
    clone_memory_class = 0;
    clone_dependency_mask = 0;
    result = backend_clone_expression_form(tracked_expression, 1);
    tracked_expression = result;
  }
  else
  {
    clone_memory_class = entry_memory_class;
    result = entry_dependency_mask;
    clone_dependency_mask = (int)entry_dependency_mask;
  }
  if ( !duplicate
    || tracked_expression
    && (compiler_options.honor_volatile_qualifiers || (result = (SdsExpression *)clone_memory_class) == 0)
    && (result = (SdsExpression *)find_register_node(tracked_expression, tracked_register)) == 0 )
  {
    if ( compiler_options.trace_instruction_selection )
    {
      lib_printf(str_trkreg_r_en, (&register_names)[tracked_register]);
      print_hex_word(&debug_output_file, (int)tracked_expression);
      lib_printf(str_dupflg_eind_regs, duplicate, clone_memory_class, clone_dependency_mask);
      dump_expression_node((int)tracked_expression);
    }
    new_entry = reuse_entry_allocate();
    new_entry->register_id = tracked_register;
    new_entry->memory_class = clone_memory_class;
    new_entry->expression = tracked_expression;
    new_entry->dependency_mask = clone_dependency_mask;
    return (SdsExpression *)reuse_list_push(&reuse_entries, new_entry);
  }
  return result;
}
