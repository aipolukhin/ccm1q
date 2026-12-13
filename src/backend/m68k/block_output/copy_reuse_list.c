#include "compiler_abi.h"
#include "options_file.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_copytlist[];
extern SdsReuseEntry *__cdecl reuse_entry_allocate(void);
extern SdsReuseEntry *__cdecl reuse_list_push(SdsReuseEntry **head, SdsReuseEntry *entry);
SdsReuseEntry *__cdecl copy_reuse_list(SdsReuseEntry **head, const SdsReuseEntry *source_list);

SdsReuseEntry *__cdecl copy_reuse_list(SdsReuseEntry **head, const SdsReuseEntry *source_list)
{
  SdsReuseEntry *copy_entry;
  const SdsReuseEntry *source_entry;

  if ( compiler_options.trace_register_value_reuse )
    lib_fprintf(asm_output, str_copytlist);
  for ( source_entry = source_list; source_entry; source_entry = source_entry->next )
  {
    copy_entry = reuse_entry_allocate();
    ccm_copy_bytes_forward(copy_entry, source_entry, sizeof(SdsReuseEntry));
    reuse_list_push(head, copy_entry);
  }
  return 0;
}
