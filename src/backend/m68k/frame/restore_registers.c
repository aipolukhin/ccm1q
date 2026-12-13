#include "compiler_abi.h"
#include "options_file.h"
#include "m68k_register_mask.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_move_w_d0_2[];
extern char saved_register_label_prefix[];
extern int current_function_symbol;
char *lib_strcpy(char *Destination, const char *Source);
extern char str_fmovem_x_a7[];
char *lib_strrchr(const char *Str, int Ch);
extern int registers_taken;
char *lib_strchr(const char *Str, int Val);
int format_register_list(char *Destination, int, int, int);
int lib_fputs(const char *Buffer, FILE *Stream);
int lib_fputc(int Character, FILE *Stream);
extern char str_movem_l_a7[];
extern char str_fmovem_x_a7_3[];
int restore_registers(int mask)
{
  int result;
  char *list_end;
  char *list_end_2;
  char *list_end_3;
  int fp_mask;
  int fp_mask_2;
  char line[64];
  char *mnemonic_end;

  result = compiler_options.record_d0_at_entry_and_exit;
  if ( compiler_options.record_d0_at_entry_and_exit )
    result = lib_fprintf(asm_output, str_move_w_d0_2, saved_register_label_prefix, (const char *)(current_function_symbol + 48));
  if ( mask )
  {
    if ( !compiler_options.use_fixed_frame_layout && (registers_taken & M68K_FLOAT_REGISTER_MASK) )
    {
      lib_strcpy(line, str_fmovem_x_a7);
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
    if ( (unsigned short)mask )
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
    result = compiler_options.use_fixed_frame_layout;
    if ( compiler_options.use_fixed_frame_layout && (registers_taken & M68K_FLOAT_REGISTER_MASK) )
    {
      lib_strcpy(line, str_fmovem_x_a7_3);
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
