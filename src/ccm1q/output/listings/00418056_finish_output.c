/* 00418056 finish_output (READ: run_code_peepholer, the final output closed (not the debug stream), and after errors the output file removed unless keep_output_flag (its name from output_file_name or the source name with .s)) */
#include "ccm1q_raw.h"
extern int run_code_peepholer() __asm__("FUN_004181d6");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int final_output __asm__("DAT_004a26bc");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern int __cdecl stream_close_checked(FILE *Stream) __asm__("FUN_004913d0");
extern char keep_output_flag __asm__("DAT_004a26ac");
extern int output_file_name __asm__("DAT_004a26c8");
extern char output_base_name __asm__("DAT_004bd700");
extern int __cdecl derive_output_name(char *Str, char *Source) __asm__("FUN_00490e00");
extern char ccm1q_ref_004a27e8[] __asm__("DAT_004a27e8");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl path_basename(char *Str) __asm__("FUN_004906eb");
extern int __cdecl report_fatal_with_text(char *Format, int) __asm__("FUN_00490630");
extern char str_file_name_conflict[] __asm__("s_file_name_conflict_'%s'_004a2668");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a27ec[] __asm__("DAT_004a27ec");
extern int __cdecl ccm1q_ref_0049ec70(const char *FileName, int AccessMode) __asm__("FUN_0049ec70");
extern int __cdecl ccm1q_ref_0049ec60(const char *FileName) __asm__("FUN_0049ec60");
extern int error_count __asm__("DAT_004b58c4");
int finish_output() __asm__("FUN_00418056");

int finish_output()
{
  int result; // eax
  int base_name; // eax
  char name_copy[1028]; // [esp+Ch] [ebp-40Ch] BYREF
  FILE *final_stream; // [esp+410h] [ebp-8h]
  char *output_name; // [esp+414h] [ebp-4h]

  run_code_peepholer();
  asm_output = nullptr;
  result = final_output;
  final_stream = (FILE *)final_output;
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
      output_name = (char *)output_file_name;
      if ( !output_file_name || !*output_name )
      {
        result = output_base_name;
        if ( !output_base_name )
          return result;
        output_name = (char *)derive_output_name(&output_base_name, ccm1q_ref_004a27e8);
        if ( !output_name )
        {
          lib_strcpy(name_copy, &output_base_name);
          output_base_name = 0;
          base_name = path_basename(name_copy);
          report_fatal_with_text(str_file_name_conflict, base_name);
        }
      }
      result = lib_strcmp(output_name, ccm1q_ref_004a27ec);
      if ( result )
      {
        result = ccm1q_ref_0049ec70(output_name, 2);
        if ( !result )
          return ccm1q_ref_0049ec60(output_name);
      }
    }
  }
  return result;
}
