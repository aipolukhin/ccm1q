/* Invalidate the previous contents of the special register and track the new
 * expression in it. */
#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_trkass[];
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);
extern unsigned int register_masks[24];
extern unsigned int __cdecl track_register_expression(int, int);
unsigned int __cdecl ccm_bind_special_temporary(int special_register, int bound_expression);

unsigned int __cdecl ccm_bind_special_temporary(int special_register, int bound_expression)
{
  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_trkass);
  backend_invalidate_register_mask(register_masks[special_register]);
  return track_register_expression(special_register, bound_expression);
}
