#include "compiler_abi.h"
extern void (__cdecl *poll_hook)(int);
extern void __cdecl record_break_signal(int);
extern _crt_signal_t __cdecl lib_signal(int Signal, _crt_signal_t Function);
extern int signal_list;
extern char signal_restore;
extern int poll_hook_pending;
void (__cdecl *__cdecl install_poll_hook(void (__cdecl *hook)(int)))(int);

void (__cdecl *__cdecl install_poll_hook(void (__cdecl *hook)(int)))(int)
{
  int i;
  void (__cdecl *previous_handler)(int);
  void (__cdecl *handler)(int);

  previous_handler = (void (__cdecl *)(int))poll_hook;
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
        if ( previous_handler == (void (__cdecl *)(int))1 )
        {
          previous_handler = 0;
        }
        else if ( previous_handler == record_break_signal )
        {
          previous_handler = (void (__cdecl *)(int))poll_hook;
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
