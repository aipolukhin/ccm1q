#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_gen_tabentry[];
extern unsigned char *__cdecl gensym(unsigned int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_empty_24[];
extern char str_case_0x[];
extern char tabentry_line_end[];
int __cdecl gen_tabentry(int case_table, unsigned int entry_index, const char *directive, const char *table_name);

int __cdecl gen_tabentry(int case_table, unsigned int entry_index, const char *directive, const char *table_name)
{
  unsigned int *case_pair;
  const char *label_text;
  int case_value;
  unsigned int *last_chunk;
  unsigned int *case_chunk;

  for ( case_chunk = *(unsigned int **)(case_table + 44); case_chunk; case_chunk = (unsigned int *)*case_chunk )
  {
    last_chunk = case_chunk;
    if ( case_chunk[1] > entry_index )
      break;
    entry_index -= case_chunk[1];
  }
  if ( !case_chunk )
    ccm_template_error(str_gen_tabentry);
  case_pair = &last_chunk[2 * entry_index];
  case_value = case_pair[2];
  label_text = gensym(*(unsigned int *)(case_pair[3] + 12));
  lib_fprintf(asm_output, str_empty_24, directive, label_text, table_name);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, tabentry_line_end);
}
