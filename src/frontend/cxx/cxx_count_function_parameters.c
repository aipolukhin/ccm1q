/* Counts real and marked formal parameters, optionally skips the hidden this parameter and encodes variadic lists as -(count + 1). */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_hidden_this_parameter[];
int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);

int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags)
{
  int count = 0;
  int skip_this = (flags & 8) != 0;
  *marked_count = 0;
  SdsSymbol *parameter =
    (SdsSymbol *)ccm_function_descriptor((SdsTypeHeader *)function_type);
  if ( !parameter )
    return 0;

  while ( 1 )
  {
    next_parameter_record(&parameter, &parameter);
    if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    if ( skip_this && !lib_strcmp(parameter->name, str_hidden_this_parameter) )
      skip_this = 0;
    else
    {
      ++count;
      if ( parameter->flags & 0x4000 )
        ++*marked_count;
    }
  }
  /* The terminator encodes a variadic parameter list in bit 0. */
  return (parameter->formal_parameter_flags & 1) ? -(count + 1) : count;
}
