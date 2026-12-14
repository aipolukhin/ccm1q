#include "compiler_abi.h"
#include "frontend_scope.h"

unsigned int compare_folded(char *, int);
extern char str_called[];
extern char str_calling[];
int function_mode_code(const unsigned char *name)
{
  if ( !compare_folded(str_called, (int)name) )
    return SDS_FUNCTION_MODE_ARGUMENT_BYTES;
  if ( compare_folded(str_calling, (int)name) )
    return SDS_FUNCTION_MODE_INVALID;
  return SDS_FUNCTION_MODE_DEFAULT;
}
