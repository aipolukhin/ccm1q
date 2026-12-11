/* 0041f21d save_registers (READ: prologue counterpart of restore_registers (called by begin_frame with registers_taken)) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_fmovem_x_004a4498[] __asm__("s_FMOVEM.X_004a4498");
extern char *__cdecl lib_strrchr(const char *Str, int Ch) __asm__("_strrchr");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern BOOL __cdecl format_register_list(char *Destination, int, int, int) __asm__("FUN_0041f4a9");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char str_a7_004a44a4[] __asm__("s_,-(A7)_004a44a4");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char opt_6f __asm__("DAT_004be6af");
extern char str_movem_l[] __asm__("s_MOVEM.L_004a44ac");
extern char str_a7_004a44b8[] __asm__("s_,-(A7)_004a44b8");
extern char str_fmovem_x_004a44c0[] __asm__("s_FMOVEM.X_004a44c0");
extern char str_a7_004a44cc[] __asm__("s_,-(A7)_004a44cc");
extern char opt_6d __asm__("DAT_004be6ad");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char str_empty_004a44d4[] __asm__("s_%s%s%s_004a44d4");
extern char *export_directive __asm__("PTR_s_EXPORT_004ae7c0");
extern char ccm1q_ref_004a4488[] __asm__("DAT_004a4488");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern char str_4[] __asm__("s_%s%s%s4_004a44dc");
extern char *ds_b_directive __asm__("PTR_DAT_004ae7b0");
extern char str_move_w_d0[] __asm__("s_MOVE.W_D0,%s%s_004a44e8");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl save_registers(int mask) __asm__("FUN_0041f21d");

int __cdecl save_registers(int mask)
{
  char *list_end; // eax
  char *list_end_2; // eax
  char *list_end_3; // eax
  int result; // eax
  char line[64]; // [esp+Ch] [ebp-44h] BYREF
  char *mnemonic_end; // [esp+4Ch] [ebp-4h]

  if ( mask )
  {
    if ( opt_6f && BYTE2(mask) )
    {
      lib_strcpy(line, str_fmovem_x_004a4498);
      mnemonic_end = lib_strrchr(line, 77);
      list_end = lib_strchr(line, 0);
      if ( !format_register_list(list_end, mask, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_strcat(line, str_a7_004a44a4);
      lib_fputs(line, asm_output);
    }
    if ( (_WORD)mask )
    {
      lib_strcpy(line, str_movem_l);
      mnemonic_end = lib_strrchr(line, 77);
      list_end_2 = lib_strchr(line, 0);
      if ( !format_register_list(list_end_2, mask, 0, 14) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 76;
        *mnemonic_end++ = 32;
      }
      lib_strcat(line, str_a7_004a44b8);
      lib_fputs(line, asm_output);
    }
    if ( !opt_6f && BYTE2(mask) )
    {
      lib_strcpy(line, str_fmovem_x_004a44c0);
      mnemonic_end = lib_strrchr(line, 77);
      list_end_3 = lib_strchr(line, 0);
      if ( !format_register_list(list_end_3, mask, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_strcat(line, str_a7_004a44cc);
      lib_fputs(line, asm_output);
    }
  }
  result = opt_6d;
  if ( opt_6d )
  {
    select_section(7);
    lib_fprintf(asm_output, str_empty_004a44d4, export_directive, ccm1q_ref_004a4488, (const char *)(current_function_symbol + 48));
    lib_fprintf(asm_output, str_4, ccm1q_ref_004a4488, (const char *)(current_function_symbol + 48), ds_b_directive);
    select_section(0);
    lib_fprintf(asm_output, str_move_w_d0, ccm1q_ref_004a4488, (const char *)(current_function_symbol + 48));
    return check_output_stream((int)asm_output);
  }
  return result;
}
