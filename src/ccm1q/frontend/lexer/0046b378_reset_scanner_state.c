/* 0046b378 reset_scanner_state (READ: IDA. Initializes the pushed-back-token flag, line boundary and both saved token positions at 0046b37e–0046b39c.) */
#include "ccm1q_raw.h"

extern int token_pushed_back __asm__("DAT_004acae4");
extern int newline_seen __asm__("DAT_004acae0");
extern int previous_token_line __asm__("DAT_004acae8");
extern int current_token_line __asm__("DAT_004acaec");
void __cdecl reset_scanner_state(void) __asm__("FUN_0046b378");

void __cdecl reset_scanner_state(void)
{
    /* An empty scanner starts at a line boundary. */
    token_pushed_back = 0;
    newline_seen = 1;
    previous_token_line = 0;
    current_token_line = 0;
}
