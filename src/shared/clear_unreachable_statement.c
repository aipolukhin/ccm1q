#include "compiler_abi.h"
#include "ir_action_codes.h"

unsigned int clear_unreachable_statement(int statement_flags)
{
  return statement_flags & ~SDS_STATEMENT_UNREACHABLE;
}
