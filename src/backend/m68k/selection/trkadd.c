#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_trkadd[];
extern int ccm_header_is_floating(unsigned char *);
extern unsigned int track_register_expression(int, SdsTypeHeader *type_header);
unsigned int trkadd(int tracked_register, SdsTypeHeader *tracked_expression)
{
  unsigned int floating;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_trkadd);
  floating = ccm_header_is_floating(tracked_expression);
  if ( !floating )
    return track_register_expression(tracked_register, tracked_expression);
  return floating;
}
