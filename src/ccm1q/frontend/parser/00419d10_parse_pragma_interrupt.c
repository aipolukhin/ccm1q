/* 00419d10 parse_pragma_interrupt (READ: #pragma interrupt (the pragma table 004a3a60 pairs "interrupt" with 00419d10): "(" (expect_pragma_open), then the next function is an interrupt handler (exchange_unit_flag 1); C++ inside a class definition: '"pragma interrupt" not allowed inside' a class; ")" and the line end (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_pragma_interrupt_not_allowed_i[] __asm__("s_\"pragma_interrupt\"_not_allowed_i_004a2a8c");
extern int __cdecl exchange_unit_flag(char) __asm__("FUN_00454799");
extern char opt_50_dialect __asm__("DAT_004be690");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_interrupt() __asm__("FUN_00419d10");

__int16 parse_pragma_interrupt()
{
  __int16 open_code; // [esp+Ch] [ebp-4h]

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  if ( opt_50_dialect && nominal_record_unflagged() )
    ccm_raw_template_message(str_pragma_interrupt_not_allowed_i);
  else
    exchange_unit_flag(1);
  return expect_pragma_close();
}
