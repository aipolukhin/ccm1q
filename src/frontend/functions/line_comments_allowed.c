#include "compiler_abi.h"
#include "options_file.h"

int line_comments_allowed(void)
{
  return !compiler_options.strict_c_syntax || compiler_options.dialect;
}
