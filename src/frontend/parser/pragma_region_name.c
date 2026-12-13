#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "driver_regions.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern unsigned int __cdecl ccm_scan_token(char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern int set_mode(void);
extern short expect_pragma_close();
extern char str_invalid_pragma_argument[];
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern char str_pragma_region_not_allowed_insi[];
extern int flush_unit_block(void);
short pragma_region_name();

short pragma_region_name()
{
  short open_code;
  short argument_code;
  char argument[56];
  char region_name[256];
  char *complaint;

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(argument, SCANNER_DIRECTIVE);
  if ( flush_unit_block() )
  {
    if ( argument_code == TOKEN_STRING_LITERAL && argument[16] != 76 && copy_string_token((SdsScannedTokenText *)argument, region_name, 256) )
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
