/* 00496a34. An interrupt can change the console state before a retry.
 * Each interrupt restarts the temporary mode, while the deadline stays fixed. */
#include "ccm1q_raw.h"

extern char console_read_can_fail __asm__("DAT_004bc1e4");
extern char console_interrupted __asm__("DAT_004bc1e0");
extern int console_retry_ticks __asm__("DAT_004b6074");
extern int crt_errno __asm__("DAT_004b6530");
extern int read_console_command_key(void) __asm__("FUN_00496925");
extern int sample_console_ticks(void) __asm__("FUN_00496ad0");
int read_console_key_with_retry_deadline(void) __asm__("FUN_00496a34");

int read_console_key_with_retry_deadline(void)
{
    enum { CRT_EINTR = 4 };
    unsigned int start = sample_console_ticks();
    char saved_mode;
restart_mode:
    saved_mode = console_read_can_fail;
    console_read_can_fail = 1;

    int key;
    do {
        crt_errno = 0;
        key = read_console_command_key();
        if (key != -1)
            break;
        if (console_interrupted)
            goto restart_mode;
    } while (crt_errno == CRT_EINTR ||
             (int)((unsigned int)sample_console_ticks() - start) <= console_retry_ticks);

    console_read_can_fail = saved_mode;
    return key;
}
