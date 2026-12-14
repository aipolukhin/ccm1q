#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"
#include "options_file.h"

extern char keep_output_flag;
extern char suppress_warnings;
extern char suppress_info;
char *target_name_text(unsigned short);
extern short target_magic;
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_target_flags[];
extern char *option_directive;
extern char str_symlength[];
extern unsigned short symbol_length_limit;
extern char symbol_length_set;
extern char str_char_short_int_long[];
extern short char_type_width;
extern short short_type_width;
extern short int_type_width;
extern short long_type_width;
extern short float_type_width;
extern short double_type_width;
extern char str_ldouble_ptrd_ptrf_siz[];
extern short long_double_type_width;
extern short data_pointer_width;
extern short function_pointer_width;
extern short ccm_type_widths[];
extern SdsTypeHeader *sizeof_result_type;
void emit_target_options(void)
{
  char *target_name;
  char flag_letters[20];
  char *flag_end;

  ccm_copy_bytes_forward(flag_letters, "gG", 2);
  flag_end = &flag_letters[2];
  if ( compiler_options.emit_underscore_option )
    *flag_end++ = '_';
  if ( keep_output_flag )
    *flag_end++ = 'k';
  if ( suppress_warnings )
    *flag_end++ = 'w';
  if ( suppress_info )
    *flag_end++ = 'i';
  *flag_end++ = 0;
  target_name = target_name_text(target_magic);
  lib_fprintf(asm_output, str_target_flags, option_directive, target_name, flag_letters);
  if ( symbol_length_set )
  {
    lib_fprintf(asm_output, str_symlength, symbol_length_limit + 1);
  }
  else
  {
    stream_write_byte(asm_output, '\n');
  }
  lib_fprintf(
    asm_output,
    str_char_short_int_long,
    option_directive,
    char_type_width,
    short_type_width,
    int_type_width,
    long_type_width,
    float_type_width,
    double_type_width);
  lib_fprintf(
    asm_output,
    str_ldouble_ptrd_ptrf_siz,
    option_directive,
    long_double_type_width,
    data_pointer_width,
    function_pointer_width,
    ccm_type_widths[sizeof_result_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK],
    1856);
  check_stream_error(asm_output);
}
