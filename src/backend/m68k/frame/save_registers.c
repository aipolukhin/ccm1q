#include "compiler_abi.h"
#include "driver_streams.h"
#include "options_file.h"
#include "m68k_register_mask.h"
#include "symbol_lookup.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char str_fmovem_x[];
char *lib_strrchr(const char *Str, int Ch);
char *lib_strchr(const char *Str, int Val);
int format_register_list(char *Destination, int, int, int);
char *lib_strcat(char *Destination, const char *Source);
extern char str_a7[];
int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_movem_l[];
extern char str_a7_3[];
extern char str_fmovem_x_3[];
extern char str_a7_5[];
int select_section(int);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char saved_d0_export_format[];
extern char *export_directive;
extern char saved_register_label_prefix[];
extern char saved_d0_reservation_format[];
extern char *ds_b_directive;
extern char str_move_w_d0[];
int check_output_stream(int);
int save_registers(int mask)
{
  char *list_end;
  char *list_end_2;
  char *list_end_3;
  int result;
  char line[64];
  char *mnemonic_end;

  if ( mask )
  {
    if ( compiler_options.use_fixed_frame_layout && (mask & M68K_FLOAT_REGISTER_MASK) )
    {
      lib_strcpy(line, str_fmovem_x);
      mnemonic_end = lib_strrchr(line, 77);
      list_end = lib_strchr(line, 0);
      if ( !format_register_list(list_end, mask, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_strcat(line, str_a7);
      lib_fputs(line, asm_output);
    }
    if ( (unsigned short)mask )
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
      lib_strcat(line, str_a7_3);
      lib_fputs(line, asm_output);
    }
    if ( !compiler_options.use_fixed_frame_layout && (mask & M68K_FLOAT_REGISTER_MASK) )
    {
      lib_strcpy(line, str_fmovem_x_3);
      mnemonic_end = lib_strrchr(line, 77);
      list_end_3 = lib_strchr(line, 0);
      if ( !format_register_list(list_end_3, mask, 16, 23) )
      {
        *mnemonic_end++ = 46;
        *mnemonic_end++ = 88;
        *mnemonic_end++ = 32;
      }
      lib_strcat(line, str_a7_5);
      lib_fputs(line, asm_output);
    }
  }
  result = compiler_options.record_d0_at_entry_and_exit;
  if ( compiler_options.record_d0_at_entry_and_exit )
  {
    select_section(7);
    lib_fprintf(asm_output, saved_d0_export_format, export_directive, saved_register_label_prefix, current_function_symbol->name);
    lib_fprintf(asm_output, saved_d0_reservation_format, saved_register_label_prefix, current_function_symbol->name, ds_b_directive);
    select_section(0);
    lib_fprintf(asm_output, str_move_w_d0, saved_register_label_prefix, current_function_symbol->name);
    return check_output_stream((int)asm_output);
  }
  return result;
}
