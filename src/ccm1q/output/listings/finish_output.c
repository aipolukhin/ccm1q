#include "compiler_abi.h"
#include "driver_diagnostics.h"
extern int run_code_peepholer();
extern FILE *asm_output;
extern FILE *final_output;
extern FILE debug_output_file;
extern int __cdecl stream_close_checked(FILE *Stream);
extern char keep_output_flag;
extern char *output_file_name;
extern char output_base_name;
extern int __cdecl derive_output_name(char *Str, char *Source);
extern char ccm1q_ref_text_s_16[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl path_basename(char *Str);
extern char str_file_name_conflict[];
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char standard_output_filename[];
extern int __cdecl lib_access(const char *FileName, int AccessMode);
extern int __cdecl lib_remove(const char *FileName);
extern int error_count;
int finish_output();

int finish_output()
{
  int result;
  char *base_name;
  char name_copy[1028];
  FILE *final_stream;
  char *output_name;

  run_code_peepholer();
  asm_output = 0;
  result = (int)final_output;
  final_stream = final_output;
  if ( final_output )
  {
    final_output = 0;
    result = (int)&debug_output_file;
    if ( &debug_output_file != final_stream )
      result = stream_close_checked(final_stream);
  }
  if ( error_count )
  {
    result = keep_output_flag;
    if ( !keep_output_flag )
    {
      output_name = output_file_name;
      if ( !output_name || !*output_name )
      {
        result = output_base_name;
        if ( !output_base_name )
          return result;
        output_name = (char *)derive_output_name(&output_base_name, ccm1q_ref_text_s_16);
        if ( !output_name )
        {
          lib_strcpy(name_copy, &output_base_name);
          output_base_name = 0;
          base_name = path_basename(name_copy);
          report_fatal_with_text(str_file_name_conflict, base_name);
        }
      }
      result = lib_strcmp(output_name, standard_output_filename);
      if ( result )
      {
        result = lib_access(output_name, 2);
        if ( !result )
          return lib_remove(output_name);
      }
    }
  }
  return result;
}
