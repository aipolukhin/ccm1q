/* Returns the operator spelling or the signature suffix following the saved member marker. */
#include "compiler_abi.h"
extern char str_operator[];
char *__cdecl cxx_function_signature_text(SdsSymbol *function_record);

char *__cdecl cxx_function_signature_text(SdsSymbol *function_record)
{
  if ( (function_record->member_function_flags & 0x10) != 0 )
    return str_operator;
  if ( (function_record->member_function_flags & 4) != 0 )
    return (char *)function_record + 0x31;
  return (char *)function_record + 0x32;
}
