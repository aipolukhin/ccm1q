/* 004307e1 find_symbol_of_type (READ: the internal symbol by the flags (ccm_find_internal_symbol); C++ (opt_50) overloads of function types matched by 004304c4 and 004305d4) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int, int) __asm__("FUN_004304c4");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *record, unsigned int flags) __asm__("FUN_004305d4");
SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *requested_type) __asm__("FUN_004307e1");

SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *requested_type)
{
  SdsTypeHeaderCandidate type_header; // [esp+10h] [ebp-Ch] BYREF
  SdsNominalRecordCandidate *record; // [esp+18h] [ebp-4h]

  copy_words8(&type_header, requested_type);
  record = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(flags);
  if ( !opt_50_dialect || (flags & 1) != 0 || !header_is_function(&type_header) || !record || !header_is_function(&record->type_header_18) )
    return record;
  do
  {
    if ( !cxx_compare_function_types(&record->type_header_18, &type_header, 2, 0) )
      return record;
    record = cxx_next_same_name_in_scope(record, flags);
  }
  while ( record );
  return nullptr;
}
