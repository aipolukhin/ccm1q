#include "compiler_abi.h"
#include "options_file.h"
extern short expect_pragma_open();
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_pragma_interrupt_not_allowed_i[];
extern int __cdecl exchange_unit_flag(char);
extern int nominal_record_unflagged();
extern short expect_pragma_close();
short parse_pragma_interrupt();

short parse_pragma_interrupt()
{
  short open_code;

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  if ( compiler_options.dialect && nominal_record_unflagged() )
    ccm_raw_template_message(str_pragma_interrupt_not_allowed_i);
  else
    exchange_unit_flag(1);
  return expect_pragma_close();
}
