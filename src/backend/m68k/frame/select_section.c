#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_diagnostics.h"
#include "driver_streams.h"
#include "driver_regions.h"

extern int current_section;
extern char str_doreg[];
extern char drop_region_open;
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *region_directive;
void select_section(int section)
{
  if ( section != current_section )
  {
    if ( drop_region_open )
      report_internal_error(str_doreg);
    lib_fputs(region_directive, asm_output);
    current_section = section;
    lib_fputs(section_names[section], asm_output);
    stream_write_byte(asm_output, '\n');
    check_stream_error(asm_output);
  }
}
