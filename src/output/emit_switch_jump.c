#include "compiler_abi.h"
#include "label_text.h"
#include "register_text.h"
#include "driver_streams.h"
#include "target_profile.h"
#include "options_file.h"

extern short function_pointer_width;
int ccm_raw_template_message(char *Source);
extern char str_switch_range_too_large_for_force[];
int fits_signed(int, int);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_move_pc_3[];
extern char str_add[];
extern char str_add_3[];
extern char str_move_pc[];
extern char str_jmp_pc[];
extern char long_data_directive_text[];
extern char word_data_directive_text[];
char *emit_switch_jump(unsigned int label, int range, int register_index, char index_size)
{
  const char *move_label;
  const char *scaled_label;
  const char *jump_label;
  const char *register_name;
  char operation_size;

  register_name = register_names[register_index];
  if ( compiler_options.use_long_branches && function_pointer_width != 2 && (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
    operation_size = 76;
  else
    operation_size = 87;
  if ( operation_size == 87 && (!fits_signed(range, 16) || !fits_signed(2 * range, 16)) )
    ccm_raw_template_message(str_switch_range_too_large_for_force);
  if ( (target_profile.addressing_features & M68K_ADDRESS_SCALED_INDEX) != 0 )
  {
    scaled_label = format_internal_label(label);
    lib_fprintf(asm_output, str_move_pc_3, operation_size, scaled_label, register_name, index_size, operation_size == 76 ? 4 : 2, register_name);
  }
  else
  {
    lib_fprintf(asm_output, str_add, index_size, register_name, register_name);
    if ( operation_size == 76 )
      lib_fprintf(asm_output, str_add_3, index_size, register_name, register_name);
    move_label = format_internal_label(label);
    lib_fprintf(asm_output, str_move_pc, operation_size, move_label, register_name, index_size, register_name);
  }
  jump_label = format_internal_label(label);
  lib_fprintf(asm_output, str_jmp_pc, jump_label, register_name, operation_size);
  if ( operation_size == 76 )
    return long_data_directive_text;
  else
    return word_data_directive_text;
}
