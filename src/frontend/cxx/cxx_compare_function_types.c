/* Compares formal parameter lists and optionally return types. Yields -1 for a parameter mismatch and 1 for a return-type mismatch. */
#include "compiler_abi.h"
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl parameters_assignable(SdsSymbol *cursor, SdsSymbol *start, int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);

int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved)
{
  SdsSymbol *first_formals;
  SdsSymbol *second_formals;
  SdsTypeHeader second_return_type;
  SdsTypeHeader first_return_type;

  if ( !header_is_function(first_type) || !header_is_function(second_type) )
    return -1;
  copy_words8((unsigned int *)&first_return_type, (const unsigned int *)first_type);
  copy_words8((unsigned int *)&second_return_type, (const unsigned int *)second_type);
  second_formals = (SdsSymbol *)ccm_function_descriptor(second_type);
  first_formals = (SdsSymbol *)ccm_function_descriptor(first_type);
  if ( !parameters_assignable(first_formals, second_formals, comparison_flags | 1) )
    return -1;
  if ( (comparison_flags & 2) != 0 )
    return 0;
  ccm_header_base_step(&first_return_type, &first_return_type);
  ccm_header_base_step(&second_return_type, &second_return_type);
   

  (void)reserved;
  return !types_assignable(&first_return_type, &second_return_type, comparison_flags | 1);
}
