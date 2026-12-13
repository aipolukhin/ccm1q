#include "compiler_abi.h"
#include "options_file.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_cpytrklist[];
extern SdsReuseEntry *__cdecl copy_reuse_list(SdsReuseEntry **head, const SdsReuseEntry *source_list);
extern SdsReuseEntry *reuse_entries;
extern int *__cdecl allocate_block8(int *);
SdsReuseSnapshot *__cdecl save_reuse_list();

SdsReuseSnapshot *__cdecl save_reuse_list()
{
  int saved_reference_count;
  SdsReuseSnapshot *allocated_snapshot;
  SdsReuseSnapshot *snapshot;
  SdsReuseEntry *copy_head;
  int reference_count;

  if ( compiler_options.trace_register_value_reuse )
    lib_fprintf(asm_output, str_cpytrklist);
  reference_count = 1;
  copy_head = 0;
  copy_reuse_list(&copy_head, reuse_entries);
  allocate_block8((int *)&snapshot);
  saved_reference_count = reference_count;
  allocated_snapshot = snapshot;
  snapshot->head = copy_head;
  allocated_snapshot->references = saved_reference_count;
  return snapshot;
}
