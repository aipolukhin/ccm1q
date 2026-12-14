#include "compiler_abi.h"
#include "type_queries.h"
#include "options_file.h"
#include "register_reuse.h"

int lib_printf(const char *const Format, ...);
extern char str_trkadd[];
void trkadd(int tracked_register, SdsExpression *tracked_expression)
{
  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_trkadd);
  if ( !ccm_header_is_floating((unsigned char *)&tracked_expression->type_header) )
    track_register_expression(tracked_register, tracked_expression);
}
