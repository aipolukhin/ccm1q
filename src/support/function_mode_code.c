#include "compiler_abi.h"
#include "ascii_text.h"
#include "frontend_scope.h"

extern char str_called[];
extern char str_calling[];
int function_mode_code(const unsigned char *name)
{
  if ( !compare_folded(str_called, (const char *)name) )
    return SDS_FUNCTION_MODE_ARGUMENT_BYTES;
  if ( compare_folded(str_calling, (const char *)name) )
    return SDS_FUNCTION_MODE_INVALID;
  return SDS_FUNCTION_MODE_DEFAULT;
}
