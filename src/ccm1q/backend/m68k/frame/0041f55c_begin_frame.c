/* 0041f55c begin_frame (READ: prologue: LINK A6,#allocation_size (or MOVE.L A6,-(A7)/MOVE.L A7,A6), else save_registers + LEA/ADD frame allocation) */
#include "ccm1q_raw.h"
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_link[] __asm__("s_LINK_004a44fc");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char ccm1q_ref_004a4460 __asm__("DAT_004a4460");
extern char ccm1q_ref_004a4504[] __asm__("DAT_004a4504");
extern char str_a6[] __asm__("s_A6,#_004a4508");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern char str_move_l_a6_a7_move_l_a7_a6[] __asm__("s_MOVE.L_A6,-(A7)_MOVE.L_A7,A6_004a4510");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern int __cdecl save_registers(int a1) __asm__("FUN_0041f21d");
extern int registers_taken __asm__("DAT_004bdc24");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char str_998_004a4530[] __asm__("s__998_=_%%_004a4530");
extern int ccm_adjusted_negative_constant __asm__("DAT_004bd69c");
extern char opt_6f __asm__("DAT_004be6af");
extern char str_lea_a7_a7_004a454c[] __asm__("s_LEA_-%s(A7),A7_004a454c");
extern char str_subq_l_a7[] __asm__("s_SUBQ.L_#%s,A7_004a453c");
extern char str_sub_l_a7[] __asm__("s_SUB.L_#%s,A7_004a4560");
extern char str_999[] __asm__("s__999_=_%%_004a4570");
extern int stack_directive_emitted __asm__("DAT_004bd6b8");
int __cdecl begin_frame(int needs_frame_link) __asm__("FUN_0041f55c");

int __cdecl begin_frame(int needs_frame_link)
{
  int result; // eax
  BOOL short_link; // [esp+Ch] [ebp-20h]
  char number_text[20]; // [esp+10h] [ebp-1Ch] BYREF
  char frame_allocated; // [esp+24h] [ebp-8h]
  int frame_bytes; // [esp+28h] [ebp-4h]

  frame_allocated = 0;
  if ( needs_frame_link )
  {
    short_link = fits_signed(allocation_size, 16);
    if ( short_link || (target_cpu_flags_3 & 0x10) != 0 )
    {
      lib_fputs(str_link, asm_output);
      if ( !short_link )
      {
        ccm_pragma_warning(&ccm1q_ref_004a4460);
        lib_fputs(ccm1q_ref_004a4504, asm_output);
      }
      lib_fputs(str_a6, asm_output);
      format_number(number_text, allocation_size, 1);
      lib_fputs(number_text, asm_output);
      lib_fputc(10, asm_output);
      frame_allocated = 1;
    }
    else
    {
      lib_fputs(str_move_l_a6_a7_move_l_a7_a6, asm_output);
    }
  }
  else if ( !opt_6f )
  {
    save_registers(registers_taken);
    if ( ccm_adjusted_negative_constant )
      lib_fprintf(asm_output, str_998_004a4530);
  }
  ccm_adjusted_negative_constant = 0;
  if ( !frame_allocated )
  {
    frame_bytes = -allocation_size;
    if ( allocation_size )
    {
      format_number(number_text, frame_bytes, 1);
      if ( fits_signed(frame_bytes, 16) )
      {
        if ( frame_bytes > 8 )
          lib_fprintf(asm_output, str_lea_a7_a7_004a454c, number_text);
        else
          lib_fprintf(asm_output, str_subq_l_a7, number_text);
      }
      else
      {
        ccm_pragma_warning(&ccm1q_ref_004a4460);
        lib_fprintf(asm_output, str_sub_l_a7, number_text);
      }
    }
  }
  if ( needs_frame_link || (result = opt_6f) != 0 )
    result = save_registers(registers_taken);
  if ( stack_directive_emitted )
    return lib_fprintf(asm_output, str_999);
  return result;
}
