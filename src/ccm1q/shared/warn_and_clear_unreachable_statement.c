#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "options_file.h"
extern int __cdecl ccm_pragma_warning(char *Source);
extern char unreachable_statement_warning[];
extern unsigned int warning_enabled(unsigned int, const char *, ...);
unsigned int __cdecl warn_and_clear_unreachable_statement(int flags_word);

unsigned int __cdecl warn_and_clear_unreachable_statement(int flags_word)
{
  if ( warning_enabled(compiler_options.additional_warning_level, unreachable_statement_warning) && (flags_word & SDS_STATEMENT_UNREACHABLE) != 0 )
    ccm_pragma_warning(unreachable_statement_warning);
  return flags_word & ~SDS_STATEMENT_UNREACHABLE;
}
