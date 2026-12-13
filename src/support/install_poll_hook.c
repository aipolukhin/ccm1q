#include "compiler_abi.h"
extern void (*poll_hook)(int);
extern void record_break_signal(int);
extern _crt_signal_t lib_signal(int Signal, _crt_signal_t Function);
extern int signal_list;
extern char signal_restore;
extern int poll_hook_pending;
void (*install_poll_hook(void (*hook)(int)))(int);

void (*install_poll_hook(void (*hook)(int)))(int)
{
  int i;
  void (*previous_handler)(int);
  void (*handler)(int);

  previous_handler = (void (*)(int))poll_hook;
  if ( (unsigned int)hook > 1 )
    handler = record_break_signal;
  else
    handler = hook;
  for ( i = 0; *(&signal_list + i); ++i )
  {
    if ( *(&signal_list + i) != -1 )
    {
      if ( *(&signal_list + i) == 2 )
      {
        previous_handler = lib_signal(*(&signal_list + i), handler);
        if ( previous_handler == (void (*)(int))1 )
        {
          previous_handler = 0;
        }
        else if ( previous_handler == record_break_signal )
        {
          previous_handler = (void (*)(int))poll_hook;
        }
      }
      else if ( lib_signal(*(&signal_list + i), handler) == (_crt_signal_t)1 && signal_restore )
      {
        lib_signal(*(&signal_list + i), (_crt_signal_t)1);
        *(&signal_list + i) = -1;
      }
    }
  }
  poll_hook = hook;
  poll_hook_pending = 0;
  signal_restore = 0;
  return previous_handler;
}
