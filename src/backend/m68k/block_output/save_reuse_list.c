#include "compiler_abi.h"
#include "register_reuse.h"
#include "driver_streams.h"
#include "options_file.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_cpytrklist[];
SdsReuseEntry *copy_reuse_list(SdsReuseEntry **head, const SdsReuseEntry *source_list);
extern SdsReuseEntry *reuse_entries;
SdsReuseSnapshot *save_reuse_list(void)
{
  SdsReuseSnapshot *snapshot;
  SdsReuseEntry *copy_head;

  if ( compiler_options.trace_register_value_reuse )
    lib_fprintf(asm_output, str_cpytrklist);
  copy_head = 0;
  copy_reuse_list(&copy_head, reuse_entries);
  snapshot = allocate_reuse_snapshot();
  snapshot->head = copy_head;
  snapshot->references = 1;
  return snapshot;
}
