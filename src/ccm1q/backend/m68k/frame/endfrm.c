#include "compiler_abi.h"
#include "target_profile.h"
#include "options_file.h"
extern int __cdecl fits_signed(int, int);
extern int __cdecl restore_registers(int);
extern int registers_taken;
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern FILE *asm_output;
extern int allocation_size;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char str_unlk_a6[];
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_lea_a7_a7_3[];
extern char str_addq_l_a7[];
extern char str_add_l_a7[];
extern int current_function_symbol;
extern char str_rte[];
extern char str_rtd[];
extern int __cdecl ccm_template_error(char *Source);
extern char str_endfrm[];
extern char str_endfrm_bad_ret[];
extern char str_move_l_a7_a0[];
extern char str_move_l_a7_a0_3[];
extern char str_lea_a7_a7_5[];
extern char str_addq_l_a7_3[];
extern char str_add_l_a7_3[];
extern char str_stk_0[];
extern char str_jmp_a0[];
extern char str_rts[];
int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind);

int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind)
{
  int result;
  bool use_rtd;
  char number_text[20];
  int frame_release;

  use_rtd = !is_interrupt && callee_pop_bytes && (target_profile.cpu_flags & M68K_CPU_RETURN_AND_DEALLOCATE) != 0 && fits_signed(callee_pop_bytes, 15);
  if ( needs_frame_link || compiler_options.use_fixed_frame_layout )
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
  else if ( frame_release && (is_interrupt || !callee_pop_bytes || use_rtd || !compiler_options.use_fixed_frame_layout) )
  {
    format_number(number_text, frame_release, 1);
    if ( fits_signed(frame_release, 16) )
    {
      if ( frame_release > 8 )
        lib_fprintf(asm_output, str_lea_a7_a7_3, number_text);
      else
        lib_fprintf(asm_output, str_addq_l_a7, number_text);
    }
    else
    {
      lib_fprintf(asm_output, str_add_l_a7, number_text);
    }
    frame_release = 0;
  }
  if ( !needs_frame_link && !compiler_options.use_fixed_frame_layout )
  {
    restore_registers(registers_taken);
    lib_fputc(10, asm_output);
  }
  if ( compiler_options.emit_return_and_end_labels )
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
        lib_fputs(str_move_l_a7_a0, asm_output);
        callee_pop_bytes += frame_release + 4;
      }
      else
      {
        lib_fputs(str_move_l_a7_a0_3, asm_output);
      }
      format_number(number_text, callee_pop_bytes, 1);
      if ( fits_signed(callee_pop_bytes, 16) )
      {
        if ( callee_pop_bytes > 8 )
          lib_fprintf(asm_output, str_lea_a7_a7_5, number_text);
        else
          lib_fprintf(asm_output, str_addq_l_a7_3, number_text);
      }
      else
      {
        lib_fprintf(asm_output, str_add_l_a7_3, number_text);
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
  result = compiler_options.emit_return_and_end_labels;
  if ( compiler_options.emit_return_and_end_labels )
  {
    lib_fputc(69, asm_output);
    lib_fputs((const char *)(current_function_symbol + 48), asm_output);
    return lib_fputc(10, asm_output);
  }
  return result;
}
