/* CRT non-consuming keyboard test. The Linux transport exposes
 * unread terminal bytes directly, with no Windows key-up events. */
#include "compiler_abi.h"

extern int native_console_pending;
int init_console_input(void);
extern HANDLE native_conin;
int rt_console_event_available(int);
int console_key_hit(void)
{
    if (native_console_pending != -1)
        return 1;
    if (native_conin == (HANDLE)-2)
        init_console_input();
    if (native_conin == (HANDLE)-1)
        return 0;
    return rt_console_event_available((int)native_conin);
}
