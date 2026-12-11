/* 00430aa8 cxx_find_matching_member_function (READ: IDA. Looks up a name in a class and selects the overload that matches the input function parameter types.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *a1, SdsTypeHeaderCandidate *type_header, int a3, int) __asm__("FUN_004304c4");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *lookup_class, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_00430aa8");

SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *lookup_class, SdsTypeHeaderCandidate *requested_type)
{
  SdsTypeHeaderCandidate requested_copy;
  SdsNominalRecordCandidate *overload;

  overload = cxx_find_nested_tag(lookup_class, 0);
  if ( !header_is_function(requested_type) || !overload || !header_is_function(&overload->type_header_18) )
    return overload;
  copy_words8((_DWORD *)&requested_copy, (const _DWORD *)requested_type);
  do
  {
    if ( !cxx_compare_function_types(&overload->type_header_18, &requested_copy, 10, 0) )
      return overload;
    overload = cxx_next_same_name_in_scope(overload, 0);
  }
  while ( overload );
  return nullptr;
}
