/* 004842ba. Invalidate the previous contents of the special register and track the new
 * expression in it. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_trkass[] __asm__("s_trkass:_004b4a48");
extern char opt_37 __asm__("DAT_004be677");
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int __cdecl track_register_expression(int, int) __asm__("FUN_00484304");
unsigned int __cdecl ccm_bind_special_temporary(int special_register, int bound_expression) __asm__("FUN_004842ba");

unsigned int __cdecl ccm_bind_special_temporary(int special_register, int bound_expression)
{
  if ( opt_37 )
    lib_printf(str_trkass);
  backend_invalidate_register_mask(register_masks[special_register]);
  return track_register_expression(special_register, bound_expression);
}
