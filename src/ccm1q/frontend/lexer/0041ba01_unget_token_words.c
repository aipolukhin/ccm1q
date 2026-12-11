/* 0041ba01 unget_token_words (READ: the token words DAT_004a2e1c and DAT_004b7428 exchanged, the flag DAT_004be4d2 set (set already: the template error ungettok), the value the first's old word) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_ungettok[] __asm__("s_ungettok_004a3f60");
extern char position_saved __asm__("DAT_004be4d2");
extern int scanned_token __asm__("DAT_004a2e1c");
extern int spare_token __asm__("DAT_004b7428");
int unget_token_words() __asm__("FUN_0041ba01");

int unget_token_words()
{
  int last_scanned_token; // [esp+Ch] [ebp-4h]

  if ( position_saved )
    ccm_template_error(str_ungettok);
  last_scanned_token = scanned_token;
  scanned_token = spare_token;
  spare_token = last_scanned_token;
  position_saved = 1;
  return last_scanned_token;
}
