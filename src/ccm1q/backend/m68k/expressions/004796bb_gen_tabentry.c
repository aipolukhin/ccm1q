/* 004796bb gen_tabentry (BINARY_TAG: string gen_tabentry (its own message for an index past the case chunks): the case's offset entry '<directive> <label>-<table>' and its '; case %lu(0x%lX)' comment. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_gen_tabentry[] __asm__("s_gen_tabentry_004ae430");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_empty_004ae440[] __asm__("s_%s__%s-_%s_004ae440");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern char tabentry_line_end[] __asm__("DAT_004ae44c");
int __cdecl gen_tabentry(int case_table, unsigned int entry_index, const char *directive, const char *table_name) __asm__("FUN_004796bb");

int __cdecl gen_tabentry(int case_table, unsigned int entry_index, const char *directive, const char *table_name)
{
  _DWORD *case_pair; // eax
  const char *label_text; // eax
  int case_value; // [esp+14h] [ebp-Ch]
  _DWORD *last_chunk; // [esp+18h] [ebp-8h]
  _DWORD *case_chunk; // [esp+1Ch] [ebp-4h]

  for ( case_chunk = *(_DWORD **)(case_table + 44); case_chunk; case_chunk = (_DWORD *)*case_chunk )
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
  label_text = gensym(*(_DWORD *)(case_pair[3] + 12));
  lib_fprintf(asm_output, str_empty_004ae440, directive, label_text, table_name);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, tabentry_line_end);
}
