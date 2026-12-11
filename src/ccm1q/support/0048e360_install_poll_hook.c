/* 0048e360 install_poll_hook (READ: the signals of signal_list given the hook's handler (the C library's signal); poll_hook the hook, its pending flag and the restore flag cleared; the previous handler of signal 2) */
#include "ccm1q_raw.h"
extern void (__cdecl *poll_hook)(int) __asm__("DAT_004bb90c");
extern void __cdecl record_break_signal(int) __asm__("FUN_0048e4a5");
extern _crt_signal_t __cdecl lib_signal(int Signal, _crt_signal_t Function) __asm__("_signal");
extern int signal_list __asm__("DAT_004b52b8");
extern char signal_restore __asm__("DAT_004b52b0");
extern int poll_hook_pending __asm__("DAT_004bb904");
void (__cdecl *__cdecl install_poll_hook(void (__cdecl *hook)(int)))(int) __asm__("FUN_0048e360");

void (__cdecl *__cdecl install_poll_hook(void (__cdecl *hook)(int)))(int)
{
  int i; // [esp+Ch] [ebp-Ch]
  void (__cdecl *previous_handler)(int); // [esp+10h] [ebp-8h]
  void (__cdecl *handler)(int); // [esp+14h] [ebp-4h]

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
          previous_handler = nullptr;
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
