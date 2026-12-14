/* Select the assembly data directive for the requested width. */
#include "compiler_abi.h"
#include "assembly_output.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char *dc_b_directive;
extern char *dc_w_directive;
extern char *dc_l_directive;
void put_data_directive(int size_bytes)
{
  switch ( size_bytes )
  {
    case 1:
      lib_fputs(dc_b_directive, asm_output);
      break;
    case 2:
      lib_fputs(dc_w_directive, asm_output);
      break;
    case 4:
      lib_fputs(dc_l_directive, asm_output);
      break;
  }
  check_stream_error(asm_output);
}
