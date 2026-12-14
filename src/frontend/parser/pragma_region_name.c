#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "cxx_parse_state.h"
#include "driver_regions.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
void __stdcall set_mode(void);
short expect_pragma_close(void);
extern char str_invalid_pragma_argument[];
int copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern char str_pragma_region_not_allowed_insi[];
int flush_unit_block(void);
short pragma_region_name(void)
{
  short open_code;
  short argument_code;
  SdsTokenBuffer argument;
  char region_name[256];
  char *complaint;

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(&argument.token, SCANNER_DIRECTIVE);
  if ( flush_unit_block() )
  {
    if ( argument_code == TOKEN_STRING_LITERAL && argument.token.text[0] != 'L' && copy_string_token(&argument.token, region_name, 256) )
    {
      complaint = set_region_name(0, region_name);
      if ( complaint )
        ccm_raw_template_message(complaint);
      set_mode();
      return expect_pragma_close();
    }
    else
    {
      ccm_raw_template_message(str_invalid_pragma_argument);
      return argument_code;
    }
  }
  else
  {
    ccm_raw_template_message(str_pragma_region_not_allowed_insi);
    return argument_code;
  }
}
