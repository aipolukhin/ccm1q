#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"
#include "options_file.h"

extern char unreachable_statement_warning[];
unsigned int warn_and_clear_unreachable_statement(int flags_word)
{
  if ( warning_enabled(compiler_options.additional_warning_level, unreachable_statement_warning) && (flags_word & SDS_STATEMENT_UNREACHABLE) != 0 )
    ccm_pragma_warning(unreachable_statement_warning);
  return flags_word & ~SDS_STATEMENT_UNREACHABLE;
}
