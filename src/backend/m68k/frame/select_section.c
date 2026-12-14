#include "compiler_abi.h"
#include "driver_streams.h"
#include "driver_regions.h"

extern int current_section;
int ccm_template_error(char *Source);
extern char str_doreg[];
extern char drop_region_open;
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *region_directive;
int lib_flsbuf(int Ch, FILE *File);
unsigned int check_output_stream(FILE *);
int select_section(int section)
{
  int result;

  result = current_section;
  if ( section != current_section )
  {
    if ( drop_region_open )
      ccm_template_error(str_doreg);
    lib_fputs(region_directive, asm_output);
    current_section = section;
    lib_fputs(section_names[section], asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
    return check_output_stream(asm_output);
  }
  return result;
}
