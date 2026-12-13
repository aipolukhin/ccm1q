#include "compiler_abi.h"
#include "options_file.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_adding_r_rdmem_used[];
extern char *register_names;
extern void __cdecl dump_assembly_expression(const SdsExpression *);
extern int __cdecl flush_stream(FILE *Stream);
SdsReuseEntry *__cdecl reuse_list_push(SdsReuseEntry **head, SdsReuseEntry *entry);

SdsReuseEntry *__cdecl reuse_list_push(SdsReuseEntry **head, SdsReuseEntry *entry)
{
  if ( compiler_options.trace_register_value_reuse )
  {
    lib_fprintf(
      asm_output,
      str_adding_r_rdmem_used,
      (&register_names)[entry->register_id],
      entry->memory_class,
      entry->dependency_mask);
    dump_assembly_expression(entry->expression);
    flush_stream(asm_output);
  }
  entry->previous = 0;
  entry->next = *head;
  if ( *head )
    (*head)->previous = entry;
  *head = entry;
  return entry;
}
