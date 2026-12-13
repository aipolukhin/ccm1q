#include "compiler_abi.h"
#include "driver_diagnostics.h"
extern void __cdecl __noreturn rt_quick_exit(int status);
extern char *output_file_name;
extern int __cdecl derive_output_name(char *Str, char *Source);
extern char output_base_name;
extern char assembly_suffix_text[];
extern char *__cdecl path_basename(char *Str);
extern char str_file_name_conflict[];
extern FILE *final_output;
extern FILE debug_output_file;
extern FILE *__cdecl lib_fopen(const char *FileName, const char *Mode);
extern char write_mode_text[];
extern unsigned int __cdecl report_output_open_failure(char *Source);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char standard_stream_name[];
extern FILE *asm_output;
#ifdef CCM1Q_TRACE
extern void ccm_trace_register_assembly(const void *stream);
#endif
extern int emit_target_options(void);
extern int emit_source_records(void);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *header_lines[];
extern int header_line_count;
extern char *assembler_options_text;
extern int __cdecl check_output_stream(int);
int open_assembly_output();

int open_assembly_output()
{
  char *base_name;
  int line_index;
  char *output_name;

  output_name = output_file_name;
  if ( !output_name || !*output_name )
  {
    output_name = (char *)derive_output_name(&output_base_name, assembly_suffix_text);
    if ( !output_name )
    {
      base_name = path_basename(&output_base_name);
      report_fatal_with_text(str_file_name_conflict, base_name);
    }
  }
  if ( !lib_strcmp(output_name, standard_stream_name) )
  {
    final_output = &debug_output_file;
  }
  else
  {
    final_output = lib_fopen(output_name, write_mode_text);
    if ( !final_output )
      report_output_open_failure(output_name);
  }
  asm_output = final_output;
#ifdef CCM1Q_TRACE
  ccm_trace_register_assembly(asm_output);
#endif
  emit_target_options();
  emit_source_records();
  for ( line_index = 0; line_index < header_line_count; ++line_index )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(9, asm_output);
    else
      *asm_output->_ptr++ = 9;
     


    if ( !header_lines[line_index] )
      rt_quick_exit(5);
    lib_fputs(header_lines[line_index], asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  if ( assembler_options_text && *assembler_options_text )
    lib_fputs(assembler_options_text, asm_output);
  return check_output_stream((int)asm_output);
}
