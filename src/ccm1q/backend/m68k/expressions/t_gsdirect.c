#include "compiler_abi.h"
extern char *register_names;
extern char index_scratch_register;
extern char count_scratch_register;
extern char dc_byte_text[];
extern char dc_word_text[];
extern char dc_long_text[];
extern int __cdecl ccm_template_error(char *Source);
extern char str_t_gsdirect[];
extern int __cdecl spill_temporary_register(int);
extern char count_scratch_rule;
extern char index_scratch_rule;
extern int ccm_new_internal_name_id();
extern unsigned char *__cdecl gensym(unsigned int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_move_l[];
extern char str_empty_6[];
extern char str_move_l_0x[];
extern char str_addq_l[];
extern char str_cmp_pc_l[];
extern char str_dbls[];
extern char str_bne[];
extern char *__cdecl emit_switch_jump(unsigned int, int, int, char);
char *__cdecl t_gsdirect(int selector, unsigned int offsets_label, unsigned int values_label, int case_count, int entry_width, unsigned int *value_directive_out, unsigned int default_label);

char *__cdecl t_gsdirect(int selector, unsigned int offsets_label, unsigned int values_label, int case_count, int entry_width, unsigned int *value_directive_out, unsigned int default_label)
{
  const char *values_text;
  const char *search_text;
  const char *step_text;
  const char *compare_text;
  const char *loop_text;
  const char *default_text;
  const char *base_text;
  const char *count_register_name;
  const char *index_register_name;
  const char *selector_register_name;
  char size_letter;
  unsigned int loop_label;
  unsigned int search_label;
  int last_index;

  selector_register_name = (&register_names)[*(unsigned int *)(selector + 28)];
  index_register_name = (&register_names)[(unsigned char)index_scratch_register];
  count_register_name = (&register_names)[(unsigned char)count_scratch_register];
  last_index = case_count - 1;
  switch ( entry_width )
  {
    case 1:
      size_letter = 66;
      *value_directive_out = dc_byte_text;
      break;
    case 2:
      size_letter = 87;
      *value_directive_out = dc_word_text;
      break;
    case 4:
      size_letter = 76;
      *value_directive_out = dc_long_text;
      break;
    default:
      ccm_template_error(str_t_gsdirect);
      break;
  }
  spill_temporary_register((int)&count_scratch_rule);
  spill_temporary_register((int)&index_scratch_rule);
  loop_label = ccm_new_internal_name_id();
  search_label = ccm_new_internal_name_id();
  values_text = gensym(values_label);
  lib_fprintf(asm_output, str_move_l, values_text);
  search_text = gensym(search_label);
  lib_fprintf(asm_output, str_empty_6, search_text, entry_width, index_register_name);
  lib_fprintf(asm_output, str_move_l_0x, last_index, count_register_name);
  step_text = gensym(loop_label);
  lib_fprintf(asm_output, str_addq_l, step_text, entry_width, index_register_name);
  base_text = gensym(search_label);
  compare_text = gensym(search_label);
  lib_fprintf(asm_output, str_cmp_pc_l, compare_text, size_letter, base_text, index_register_name, selector_register_name);
  loop_text = gensym(loop_label);
  lib_fprintf(asm_output, str_dbls, count_register_name, loop_text);
  default_text = gensym(default_label);
  lib_fprintf(asm_output, str_bne, default_text);
  return emit_switch_jump(offsets_label, last_index, (unsigned char)count_scratch_register, 76);
}
