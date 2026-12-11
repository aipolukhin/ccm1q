/* 0042bdc3 cxx_skip_unsupported_template (READ: IDA. Diagnose the template declaration and consume tokens until the original recovery terminator.) */
#include "ccm1q_raw.h"
extern int next_token(void) __asm__("FUN_0041a750");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern char str_missing_004a5684[] __asm__("s_missing_'<'_004a5684");
extern char str_template_declarations_not_proces[] __asm__("s_template_declarations_not_proces_004a5690");
int cxx_skip_unsupported_template(void) __asm__("FUN_0042bdc3");

/* O(number of skipped tokens) time and O(1) space. */
int cxx_skip_unsupported_template(void)
{
    if (next_token() != 1)
        ccm_raw_template_message(str_missing_004a5684);
    ccm_raw_template_message(str_template_declarations_not_proces);

    int token;
    do {
        token = next_token();
    } while (token != 2 && token != 32 && token != 63);
    return token;
}
