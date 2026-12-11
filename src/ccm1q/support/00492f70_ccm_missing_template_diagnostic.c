/* 00492f70. Format one 32-bit argument into the internal diagnostic buffer
 * and dispatch it with the original internal, fatal flags. */
#include "ccm1q_raw.h"
extern char diagnostic_message[512] __asm__("DAT_004beaa0");
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
extern char report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
int ccm_missing_template_diagnostic(char *format, int argument) __asm__("FUN_00492f70");

int ccm_missing_template_diagnostic(char *format, int argument)
{
    lib_sprintf(diagnostic_message, format, argument);
    return report_diagnostic(0x229u);
}
