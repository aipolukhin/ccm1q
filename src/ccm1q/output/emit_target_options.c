#include "compiler_abi.h"
#include "options_file.h"
extern char keep_output_flag;
extern char suppress_warnings;
extern char suppress_info;
extern char *__cdecl target_name_text(unsigned short);
extern short target_magic;
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_target_flags[];
extern char *option_directive;
extern char str_symlength[];
extern unsigned short symbol_length_limit;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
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
extern int __cdecl check_output_stream(int);
int emit_target_options();

int emit_target_options()
{
  char *target_name;
  char flag_letters[20];
  char *flag_end;

  ccm_copy_bytes_forward(flag_letters, "gG", 2);
  flag_end = &flag_letters[2];
  if ( compiler_options.emit_underscore_option )
    *flag_end++ = 95;
  if ( keep_output_flag )
    *flag_end++ = 107;
  if ( suppress_warnings )
    *flag_end++ = 119;
  if ( suppress_info )
    *flag_end++ = 105;
  *flag_end++ = 0;
  target_name = target_name_text(target_magic);
  lib_fprintf(asm_output, str_target_flags, option_directive, target_name, flag_letters);
  if ( symbol_length_set )
  {
    lib_fprintf(asm_output, str_symlength, symbol_length_limit + 1);
  }
  else if ( --asm_output->_cnt < 0 )
  {
    lib_flsbuf(10, asm_output);
  }
  else
  {
    *asm_output->_ptr++ = 10;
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
  return check_output_stream((int)asm_output);
}
