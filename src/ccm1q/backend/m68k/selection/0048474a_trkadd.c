/* 0048474a trkadd (BINARY_TAG: prints "trkadd: " under opt_37; a non-floating tracked expression goes to 00484304) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_trkadd[] __asm__("s_trkadd:_004b4a8c");
extern char opt_37 __asm__("DAT_004be677");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
extern unsigned int __cdecl track_register_expression(int a1, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00484304");
unsigned int __cdecl trkadd(int tracked_register, SdsTypeHeaderCandidate *tracked_expression) __asm__("FUN_0048474a");

unsigned int __cdecl trkadd(int tracked_register, SdsTypeHeaderCandidate *tracked_expression)
{
  unsigned int floating; // eax

  if ( opt_37 )
    lib_printf(str_trkadd);
  floating = ccm_header_is_floating(tracked_expression);
  if ( !floating )
    return track_register_expression(tracked_register, tracked_expression);
  return floating;
}
