/* 0041f7ad restore_registers (READ: epilogue: FMOVEM.X (A7)+ for FP registers, MOVEM.L (A7)+,list (.L / single register)) */
#include "ccm1q_raw.h"
extern char opt_6d __asm__("DAT_004be6ad");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_move_w_d0_2[] __asm__("s_MOVE.W_D0,%s%s+2_004a458c");
extern char ccm1q_ref_004a4488[] __asm__("DAT_004a4488");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_fmovem_x_a7_004a45a0[] __asm__("s_FMOVEM.X_(A7)+,_004a45a0");
extern char *__cdecl lib_strrchr(const char *Str, int Ch) __asm__("_strrchr");
extern int registers_taken __asm__("DAT_004bdc24");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern BOOL __cdecl format_register_list(char *Destination, int a2, int a3, int a4) __asm__("FUN_0041f4a9");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern char opt_6f __asm__("DAT_004be6af");
extern char str_movem_l_a7[] __asm__("s_MOVEM.L_(A7)+,_004a45b4");
extern char str_fmovem_x_a7_004a45c4[] __asm__("s_FMOVEM.X_(A7)+,_004a45c4");
int __cdecl restore_registers(int mask) __asm__("FUN_0041f7ad");

int __cdecl restore_registers(int mask)
{
  int result; // eax
  char *list_end; // eax
  char *list_end_2; // eax
  char *list_end_3; // eax
  int fp_mask; // [esp-Ch] [ebp-5Ch]
  int fp_mask_2; // [esp-Ch] [ebp-5Ch]
  char line[64]; // [esp+Ch] [ebp-44h] BYREF
  char *mnemonic_end; // [esp+4Ch] [ebp-4h]

  result = opt_6d;
  if ( opt_6d )
    result = lib_fprintf(asm_output, str_move_w_d0_2, ccm1q_ref_004a4488, (const char *)(current_function_symbol + 48));
  if ( mask )
  {
    if ( !opt_6f && BYTE2(registers_taken) )
    {
      lib_strcpy(line, str_fmovem_x_a7_004a45a0);
      mnemonic_end = lib_strrchr(line, 77);
      fp_mask = registers_taken;
      list_end = lib_strchr(line, 0);
      if ( !format_register_list(list_end, fp_mask, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_fputs(line, asm_output);
      lib_fputc(10, asm_output);
    }
    if ( (_WORD)mask )
    {
      lib_strcpy(line, str_movem_l_a7);
      mnemonic_end = lib_strrchr(line, 77);
      list_end_2 = lib_strchr(line, 0);
      if ( !format_register_list(list_end_2, mask, 0, 14) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 76;
        *mnemonic_end++ = 32;
      }
      lib_fputs(line, asm_output);
      lib_fputc(10, asm_output);
    }
    result = opt_6f;
    if ( opt_6f && BYTE2(registers_taken) )
    {
      lib_strcpy(line, str_fmovem_x_a7_004a45c4);
      mnemonic_end = lib_strrchr(line, 77);
      fp_mask_2 = registers_taken;
      list_end_3 = lib_strchr(line, 0);
      if ( !format_register_list(list_end_3, fp_mask_2, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_fputs(line, asm_output);
      return lib_fputc(10, asm_output);
    }
  }
  return result;
}
