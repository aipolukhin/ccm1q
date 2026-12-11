/* 00499250. CRT non-consuming keyboard test. The Linux transport exposes
 * unread terminal bytes directly, with no Windows key-up events. */
#include "ccm1q_raw.h"
extern int console_pending_byte __asm__("DAT_004b69b0");
extern int init_console_input(void) __asm__("___initconin");
extern HANDLE console_input __asm__("DAT_004b6e98");
extern int rt_console_event_available(int);
int console_key_hit(void) __asm__("FID_conflict:__kbhit");

int console_key_hit(void)
{
    if (console_pending_byte != -1)
        return 1;
    if (console_input == (HANDLE)-2)
        init_console_input();
    if (console_input == (HANDLE)-1)
        return 0;
    return rt_console_event_available((int)console_input);
}
