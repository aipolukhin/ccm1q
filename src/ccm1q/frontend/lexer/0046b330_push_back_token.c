/* 0046b330 push_back_token (READ: a token given back to the scanner (ptokpush): a second one before a scan is the template error "ptokpush"; the 56-byte token copied into pushed_back_token, token_pushed_back set, diagnostic_position the previous token's line; ccm_scan_token returns it next. Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_ptokpush[] __asm__("s_ptokpush_004acaf0");
extern int token_pushed_back __asm__("DAT_004acae4");
extern _UNKNOWN pushed_back_token __asm__("DAT_004b8be8");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern int previous_token_line __asm__("DAT_004acae8");
int __cdecl push_back_token(const void *token) __asm__("FUN_0046b330");

int __cdecl push_back_token(const void *token)
{
  if ( token_pushed_back )
    ccm_template_error(str_ptokpush);
  qmemcpy(&pushed_back_token, token, 0x38u);
  token_pushed_back = 1;
  diagnostic_position = previous_token_line;
  return previous_token_line;
}
