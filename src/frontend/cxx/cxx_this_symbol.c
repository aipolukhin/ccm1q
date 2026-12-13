/* Returns the first formal parameter of the active function when it is the implicit this variable. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *current_function_symbol;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_this_6[];
SdsSymbol *__cdecl cxx_this_symbol(void);

SdsSymbol *__cdecl cxx_this_symbol(void)
{
  SdsSymbol *cursor;

  if ( !current_function_symbol )
    return 0;
  cursor = (SdsSymbol *)ccm_function_descriptor(&function_type);
  SdsSymbol *first_parameter = *next_parameter_record(&cursor, &cursor);
  if ( first_parameter->record_class == SDS_SYMBOL_FRAME_OBJECT &&
       !lib_strcmp(first_parameter->name, ccm1q_ref_text_this_6) )
    return cursor;
  return 0;
}
