/* Indexes the formal parameter chain and can skip the hidden this entry, stopping at the parameter-list terminator. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_hidden_this_index[];
SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);

SdsSymbol *__cdecl cxx_find_formal_parameter(
        int formal_index,
        const SdsTypeHeader *function_type,
        unsigned int flags)
{
  int index = 0;
  int skip_this = (flags & 8) != 0;
  SdsSymbol *parameter =
    (SdsSymbol *)ccm_function_descriptor((SdsTypeHeader *)function_type);
  while ( 1 )
  {
    next_parameter_record(&parameter, &parameter);
    if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
      return 0;
    if ( skip_this && !lib_strcmp(parameter->name, str_hidden_this_index) )
      skip_this = 0;
    else if ( formal_index == index++ )
      return parameter;
  }
}
