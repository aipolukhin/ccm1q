/* 004897c9 find_typedef_symbol (READ: the internal symbol of identifier_text (ccm_find_internal_symbol 0) when it is a typedef (class 99), else 0; C++ (opt_50) 0042af0c) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_type_name(SdsClassLookupState *, int, int *) __asm__("FUN_0042af0c");
extern SdsClassLookupState cxx_access_scope_names __asm__("DAT_004bc400");
extern int cxx_access_scope_kind __asm__("DAT_004bc448");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl ccm_find_internal_symbol(char a1) __asm__("FUN_0047b644");
int __cdecl find_typedef_symbol(int scope_prefixed) __asm__("FUN_004897c9");

int __cdecl find_typedef_symbol(int scope_prefixed)
{
  int typedef_address; // [esp+10h] [ebp-4h]

  if ( opt_50_dialect )
    return (int)cxx_find_type_name(&cxx_access_scope_names, scope_prefixed, &cxx_access_scope_kind);
  typedef_address = ccm_find_internal_symbol(0);
  if ( typedef_address )
  {
    if ( *(_BYTE *)(typedef_address + 20) != 99 )
      return 0;
  }
  return typedef_address;
}
