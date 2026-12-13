#include "compiler_abi.h"
#include "options_file.h"

short expect_pragma_open(void);
int ccm_raw_template_message(char *Source);
extern char str_pragma_interrupt_not_allowed_i[];
int exchange_unit_flag(char);
int nominal_record_unflagged(void);
short expect_pragma_close(void);
short parse_pragma_interrupt(void)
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
