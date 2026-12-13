#include "compiler_abi.h"
extern int poll_break_counter;
extern int console_key_hit(void);
extern int poll_hook_pending;
extern void (__cdecl *poll_hook)(int);
extern int poll_hook_argument;
int poll_break();

int poll_break()
{
  poll_break_counter = 0;
  console_key_hit();
  if ( poll_hook_pending && poll_hook )
  {
    poll_hook_pending = 0;
    poll_hook(poll_hook_argument);
  }
  return 1;
}
