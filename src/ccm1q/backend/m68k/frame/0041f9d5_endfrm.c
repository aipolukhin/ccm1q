/* 0041f9d5 endfrm (BINARY_PREFIX: strings endfrm - ...) */
#include "ccm1q_raw.h"
extern char ccm1q_ref_004bd3fd __asm__("DAT_004bd3fc+1");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern int __cdecl restore_registers(int a1) __asm__("FUN_0041f7ad");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char opt_6f __asm__("DAT_004be6af");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_unlk_a6[] __asm__("s_UNLK_A6_004a45d8");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char str_lea_a7_a7_004a45f4[] __asm__("s_LEA_%s(A7),A7_004a45f4");
extern char str_addq_l_a7_004a45e4[] __asm__("s_ADDQ.L_#%s,A7_004a45e4");
extern char str_add_l_a7_004a4604[] __asm__("s_ADD.L_#%s,A7_004a4604");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern char opt_6e __asm__("DAT_004be6ae");
extern char str_rte[] __asm__("s_RTE_004a4614");
extern char str_rtd[] __asm__("s_RTD_#%s_004a461c");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_endfrm[] __asm__("s_endfrm_004a4628");
extern char str_endfrm_bad_ret[] __asm__("s_endfrm_-_bad_ret_004a4630");
extern char str_move_l_a7_a0_004a4644[] __asm__("s_MOVE.L_%(A7),A0_004a4644");
extern char str_move_l_a7_a0_004a4658[] __asm__("s_MOVE.L_(A7)+,A0_004a4658");
extern char str_lea_a7_a7_004a467c[] __asm__("s_LEA_%s(A7),A7_004a467c");
extern char str_addq_l_a7_004a466c[] __asm__("s_ADDQ.L_#%s,A7_004a466c");
extern char str_add_l_a7_004a468c[] __asm__("s_ADD.L_#%s,A7_004a468c");
extern char str_stk_0[] __asm__("s_.STK_0_004a469c");
extern char str_jmp_a0[] __asm__("s_JMP_(A0)_004a46a8");
extern char str_rts[] __asm__("s_RTS_004a46b4");
int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind) __asm__("FUN_0041f9d5");

int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind)
{
  int result; // eax
  bool use_rtd; // [esp+Ch] [ebp-1Ch]
  char number_text[20]; // [esp+10h] [ebp-18h] BYREF
  int frame_release; // [esp+24h] [ebp-4h]

  use_rtd = !is_interrupt && callee_pop_bytes && (ccm1q_ref_004bd3fd & 0x20) != 0 && fits_signed(callee_pop_bytes, 15);
  if ( needs_frame_link || opt_6f )
  {
    restore_registers(registers_taken);
    lib_fputc(10, asm_output);
  }
  frame_release = -allocation_size;
  if ( needs_frame_link )
  {
    lib_fputs(str_unlk_a6, asm_output);
    frame_release = 0;
  }
  else if ( frame_release && (is_interrupt || !callee_pop_bytes || use_rtd || !opt_6f) )
  {
    format_number(number_text, frame_release, 1);
    if ( fits_signed(frame_release, 16) )
    {
      if ( frame_release > 8 )
        lib_fprintf(asm_output, str_lea_a7_a7_004a45f4, number_text);
      else
        lib_fprintf(asm_output, str_addq_l_a7_004a45e4, number_text);
    }
    else
    {
      lib_fprintf(asm_output, str_add_l_a7_004a4604, number_text);
    }
    frame_release = 0;
  }
  if ( !needs_frame_link && !opt_6f )
  {
    restore_registers(registers_taken);
    lib_fputc(10, asm_output);
  }
  if ( opt_6e )
  {
    lib_fputc(82, asm_output);
    lib_fputs((const char *)(current_function_symbol + 48), asm_output);
    lib_fputc(10, asm_output);
  }
  if ( is_interrupt )
  {
    lib_fputs(str_rte, asm_output);
  }
  else if ( callee_pop_bytes )
  {
    if ( use_rtd )
    {
      format_number(number_text, callee_pop_bytes, 1);
      lib_fprintf(asm_output, str_rtd, number_text);
    }
    else
    {
      if ( !fits_signed(callee_pop_bytes, 15) )
        ccm_template_error(str_endfrm);
      if ( return_kind == 8 )
        ccm_template_error(str_endfrm_bad_ret);
      if ( frame_release )
      {
        lib_fputs(str_move_l_a7_a0_004a4644, asm_output);
        callee_pop_bytes += frame_release + 4;
      }
      else
      {
        lib_fputs(str_move_l_a7_a0_004a4658, asm_output);
      }
      format_number(number_text, callee_pop_bytes, 1);
      if ( fits_signed(callee_pop_bytes, 16) )
      {
        if ( callee_pop_bytes > 8 )
          lib_fprintf(asm_output, str_lea_a7_a7_004a467c, number_text);
        else
          lib_fprintf(asm_output, str_addq_l_a7_004a466c, number_text);
      }
      else
      {
        lib_fprintf(asm_output, str_add_l_a7_004a468c, number_text);
      }
      if ( frame_release )
        lib_fputs(str_stk_0, asm_output);
      lib_fputs(str_jmp_a0, asm_output);
    }
  }
  else
  {
    lib_fputs(str_rts, asm_output);
  }
  result = opt_6e;
  if ( opt_6e )
  {
    lib_fputc(69, asm_output);
    lib_fputs((const char *)(current_function_symbol + 48), asm_output);
    return lib_fputc(10, asm_output);
  }
  return result;
}
