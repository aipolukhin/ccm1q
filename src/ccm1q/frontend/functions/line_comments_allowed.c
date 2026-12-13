#include "compiler_abi.h"
#include "options_file.h"
int line_comments_allowed();

int line_comments_allowed()
{
  return !compiler_options.strict_c_syntax || compiler_options.dialect;
}
