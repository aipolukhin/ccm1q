#include "compiler_abi.h"
#include "driver_streams.h"
#include "switch_strategy.h"

char ccm_template_error(char *message);
extern char str_gen_tabentry[];
unsigned char *gensym(unsigned int);
int lib_fprintf(FILE *stream, const char *format, ...);
extern char str_empty_24[];
extern char str_case_0x[];
extern char tabentry_line_end[];

int gen_tabentry(const SdsSourceBranchTable *cases, unsigned int entry_index,
                 const char *directive, const char *table_name)
{
  const SdsSwitchCaseChunk *chunk = cases->sorted_targets;
  for (; chunk && entry_index >= chunk->count; chunk = chunk->next)
    entry_index -= chunk->count;
  if (!chunk)
    return ccm_template_error(str_gen_tabentry);

  const SdsSwitchCase *entry = &chunk->entries[entry_index];
  const char *label = (const char *)gensym(entry->target_block->emission_label);
  lib_fprintf(asm_output, str_empty_24, directive, label, table_name);
  lib_fprintf(asm_output, str_case_0x, entry->value, entry->value);
  return lib_fprintf(asm_output, tabentry_line_end);
}
