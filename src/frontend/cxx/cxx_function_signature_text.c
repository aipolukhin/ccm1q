/* Returns the operator spelling or the signature suffix following the saved member marker. */
#include "compiler_abi.h"

extern char ccm_link_str_operator_5[];
char *cxx_function_signature_text(SdsSymbol *function_record)
{
  if ( (function_record->member_function_flags & 0x10) != 0 )
    return ccm_link_str_operator_5;
  if ( (function_record->member_function_flags & 4) != 0 )
    return (char *)function_record + 0x31;
  return (char *)function_record + 0x32;
}
