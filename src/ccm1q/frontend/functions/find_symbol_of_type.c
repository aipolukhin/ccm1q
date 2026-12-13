#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *, SdsTypeHeader *, int, int);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *record, unsigned int flags);
SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *requested_type);

SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *requested_type)
{
  SdsTypeHeader type_header;
  SdsSymbol *record;

  copy_words8(&type_header, requested_type);
  record = (SdsSymbol *)ccm_find_internal_symbol(flags);
  if ( !compiler_options.dialect || (flags & 1) != 0 || !header_is_function(&type_header) || !record || !header_is_function(&record->type_header) )
    return record;
  do
  {
    if ( !cxx_compare_function_types(&record->type_header, &type_header, 2, 0) )
      return record;
    record = cxx_next_same_name_in_scope(record, flags);
  }
  while ( record );
  return 0;
}
