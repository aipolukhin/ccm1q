#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
int __cdecl record_switch_case_value(int symbol_word);

int __cdecl record_switch_case_value(int symbol_word)
{
  unsigned int *slot;
  int symbol_slot;

  slot = ccm_create_internal_symbol(&symbol_slot, 0, SDS_SYMBOL_SWITCH_CASE, 0);
  *(unsigned int *)(*slot + 4) = symbol_word;
  return symbol_word;
}
