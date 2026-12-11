/* 00417bc0 open_assembly_output (READ: the output file (output_file_name, else the base name with .s; '-' the standard stream) opened 'w' as asm_output, then emit_target_options, emit_source_records, the include lines and the assembler options text) */
#include "ccm1q_raw.h"
extern int output_file_name __asm__("DAT_004a26c8");
extern int __cdecl derive_output_name(char *Str, char *Source) __asm__("FUN_00490e00");
extern char output_base_name __asm__("DAT_004bd700");
extern char assembly_suffix_text[] __asm__("DAT_004a27e0");
extern int __cdecl path_basename(char *Str) __asm__("FUN_004906eb");
extern int __cdecl report_fatal_with_text(char *Format, int) __asm__("FUN_00490630");
extern char str_file_name_conflict[] __asm__("s_file_name_conflict_'%s'_004a2668");
extern int final_output __asm__("DAT_004a26bc");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern FILE *__cdecl ccm1q_ref_00497720(const char *FileName, const char *Mode) __asm__("FUN_00497720");
extern char write_mode_text[] __asm__("DAT_004b562c");
extern _DWORD __cdecl report_output_open_failure(char *Source) __asm__("FUN_00418e21");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char standard_stream_name[] __asm__("DAT_004a27e4");
extern FILE *asm_output __asm__("DAT_004a26c0");
#ifdef CCM1Q_TRACE
extern void ccm_trace_register_assembly(const void *stream);
#endif
extern int emit_target_options(void) __asm__("FUN_00439e7a");
extern int emit_source_records(void) __asm__("FUN_00439e03");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *header_lines __asm__("DAT_004b7190");
extern int header_line_count __asm__("DAT_004a2760");
extern char *assembler_options_text __asm__("PTR_DAT_004ae7a8");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int open_assembly_output() __asm__("FUN_00417bc0");

int open_assembly_output()
{
  int base_name; // eax
  int line_index; // [esp+Ch] [ebp-8h]
  char *output_name; // [esp+10h] [ebp-4h]

  output_name = (char *)output_file_name;
  if ( !output_file_name || !*(_BYTE *)output_file_name )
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
    final_output = (int)&debug_output_file;
  }
  else
  {
    final_output = (int)ccm1q_ref_00497720(output_name, write_mode_text);
    if ( !final_output )
      report_output_open_failure(output_name);
  }
  asm_output = (FILE *)final_output;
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
    lib_fputs((&header_lines)[line_index], asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  if ( assembler_options_text && *assembler_options_text )
    lib_fputs(assembler_options_text, asm_output);
  return check_output_stream((int)asm_output);
}
