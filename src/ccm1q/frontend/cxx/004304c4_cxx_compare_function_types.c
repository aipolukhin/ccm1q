/* 004304c4 cxx_compare_function_types (READ: IDA. Compares formal parameter lists and optionally return types. Yields -1 for a parameter mismatch and 1 for a return-type mismatch.) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern BOOL __cdecl parameters_assignable(SdsNominalRecordCandidate *cursor, SdsNominalRecordCandidate *start, int) __asm__("FUN_00487704");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");

int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved)
{
  SdsNominalRecordCandidate *first_formals;
  SdsNominalRecordCandidate *second_formals;
  SdsTypeHeaderCandidate second_return_type;
  SdsTypeHeaderCandidate first_return_type;

  if ( !header_is_function(first_type) || !header_is_function(second_type) )
    return -1;
  copy_words8((_DWORD *)&first_return_type, (const _DWORD *)first_type);
  copy_words8((_DWORD *)&second_return_type, (const _DWORD *)second_type);
  second_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(second_type);
  first_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(first_type);
  if ( !parameters_assignable(first_formals, second_formals, comparison_flags | 1) )
    return -1;
  if ( (comparison_flags & 2) != 0 )
    return 0;
  ccm_header_base_step(&first_return_type, &first_return_type);
  ccm_header_base_step(&second_return_type, &second_return_type);
  /* 004305b1 reads the fourth slot after a return-type mismatch.
     Both successors set EAX to 1 without further effects. */
  (void)reserved;
  return !types_assignable(&first_return_type, &second_return_type, comparison_flags | 1);
}
