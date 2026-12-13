#include "compiler_abi.h"
#include "options_file.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_removing_r_rdmem_used[];
extern char *register_names;
extern void __cdecl dump_assembly_expression(const SdsExpression *);
extern int __cdecl flush_stream(FILE *Stream);
extern SdsReuseEntry *__cdecl reuse_entry_free(SdsReuseEntry *entry);
int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);

int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry)
{
  struct SdsReuseEntry *next;
  struct SdsReuseEntry *previous;

  if ( compiler_options.trace_register_value_reuse )
  {
    lib_fprintf(asm_output, str_removing_r_rdmem_used, (&register_names)[entry->register_id], entry->memory_class, entry->dependency_mask);
    dump_assembly_expression(entry->expression);
    flush_stream(asm_output);
  }
  next = entry->next;
  previous = entry->previous;
  if ( entry->next )
    next->previous = previous;
  if ( previous )
    previous->next = next;
  else
    *head = next;
  return (int)reuse_entry_free(entry);
}
