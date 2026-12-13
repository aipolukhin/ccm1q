#include "compiler_abi.h"
#include "target_profile.h"
#include "options_file.h"
extern int __cdecl fits_signed(int, int);
extern int allocation_size;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char str_link[];
extern FILE *asm_output;
extern int __cdecl ccm_pragma_warning(char *Source);
extern char frame_size_exceeds_short_link_warning;
extern char frame_internal_label_prefix[];
extern char str_a6[];
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern char str_move_l_a6_a7_move_l_a7_a6[];
extern int __cdecl save_registers(int);
extern int registers_taken;
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_998[];
extern int ccm_adjusted_negative_constant;
extern char str_lea_a7_a7[];
extern char str_subq_l_a7[];
extern char str_sub_l_a7[];
extern char str_999[];
extern int stack_directive_emitted;
int __cdecl begin_frame(int needs_frame_link);

int __cdecl begin_frame(int needs_frame_link)
{
  int result;
  int short_link;
  char number_text[20];
  char frame_allocated;
  int frame_bytes;

  frame_allocated = 0;
  if ( needs_frame_link )
  {
    short_link = fits_signed(allocation_size, 16);
    if ( short_link || (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
    {
      lib_fputs(str_link, asm_output);
      if ( !short_link )
      {
        ccm_pragma_warning(&frame_size_exceeds_short_link_warning);
        lib_fputs(frame_internal_label_prefix, asm_output);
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
  else if ( !compiler_options.use_fixed_frame_layout )
  {
    save_registers(registers_taken);
    if ( ccm_adjusted_negative_constant )
      lib_fprintf(asm_output, str_998);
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
          lib_fprintf(asm_output, str_lea_a7_a7, number_text);
        else
          lib_fprintf(asm_output, str_subq_l_a7, number_text);
      }
      else
      {
        ccm_pragma_warning(&frame_size_exceeds_short_link_warning);
        lib_fprintf(asm_output, str_sub_l_a7, number_text);
      }
    }
  }
  if ( needs_frame_link || (result = compiler_options.use_fixed_frame_layout) != 0 )
    result = save_registers(registers_taken);
  if ( stack_directive_emitted )
    return lib_fprintf(asm_output, str_999);
  return result;
}
