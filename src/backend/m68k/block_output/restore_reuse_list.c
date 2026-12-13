#include "compiler_abi.h"
#include "options_file.h"
extern SdsReuseEntry *reuse_entries;
extern SdsReuseEntry *__cdecl reuse_entry_free(SdsReuseEntry *entry);
extern SdsReuseEntry *__cdecl copy_reuse_list(SdsReuseEntry **head, const SdsReuseEntry *source_list);
extern int __cdecl ccm_template_error(char *Source);
extern char str_settrklist[];
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_settrklist_theass_regs_0x[];
extern int registers_taken;
extern char str_settrklist_r_rdmem_use[];
extern char *register_names;
extern void __cdecl dump_assembly_expression(const SdsExpression *);
extern int __cdecl flush_stream(FILE *Stream);
int __cdecl restore_reuse_list(SdsReuseSnapshot *snapshot);

int __cdecl restore_reuse_list(SdsReuseSnapshot *snapshot)
{
  int result;
  SdsReuseEntry *next;
  SdsReuseEntry *printed_next;
  SdsReuseEntry *entry;
  SdsReuseEntry *printed;

  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    reuse_entry_free(entry);
  }
  reuse_entries = 0;
  if ( snapshot->references > 0 )
  {
    if ( snapshot->references == 1 )
    {
      reuse_entries = snapshot->head;
      snapshot->references = 0;
    }
    else
    {
      copy_reuse_list(&reuse_entries, snapshot->head);
      --snapshot->references;
    }
  }
  else
  {
    ccm_template_error(str_settrklist);
  }
  result = compiler_options.trace_register_value_reuse;
  if ( compiler_options.trace_register_value_reuse )
  {
    lib_fprintf(asm_output, str_settrklist_theass_regs_0x, registers_taken);
    for ( printed = reuse_entries; printed; printed = printed_next )
    {
      printed_next = printed->next;
      lib_fprintf(asm_output, str_settrklist_r_rdmem_use, (&register_names)[printed->register_id], printed->memory_class, printed->dependency_mask);
      dump_assembly_expression(printed->expression);
    }
    return flush_stream(asm_output);
  }
  return result;
}
