/* 00496ad0. The console uses 64 ticks per second and rounds the
 * within-second value down by shifting the millisecond count by four. */
#include "ccm1q_raw.h"

extern SdsCrtTimeb32 console_time_sample __asm__("DAT_004bc208");
extern int __cdecl crt_ftime(SdsCrtTimeb32 *sample) __asm__("FUN_0049b650");
int sample_console_ticks(void) __asm__("FUN_00496ad0");

int sample_console_ticks(void)
{
    crt_ftime(&console_time_sample);
    return (int)(((unsigned int)console_time_sample.seconds << 6) +
                 (console_time_sample.milliseconds >> 4));
}
