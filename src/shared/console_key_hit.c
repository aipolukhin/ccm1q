/* CRT non-consuming keyboard test. The Linux transport exposes
 * unread terminal bytes directly, with no Windows key-up events. */
#include "compiler_abi.h"
extern int console_pending_byte;
extern int init_console_input(void);
extern HANDLE console_input;
extern int rt_console_event_available(int);
int console_key_hit(void);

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
