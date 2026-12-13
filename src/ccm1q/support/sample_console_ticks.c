/* The console uses 64 ticks per second and rounds the
 * within-second value down by shifting the millisecond count by four. */
#include "compiler_abi.h"

extern SdsCrtTimeb32 console_time_sample;
extern int __cdecl crt_ftime(SdsCrtTimeb32 *sample);
int sample_console_ticks(void);

int sample_console_ticks(void)
{
    crt_ftime(&console_time_sample);
    return (int)(((unsigned int)console_time_sample.seconds << 6) +
                 (console_time_sample.milliseconds >> 4));
}
