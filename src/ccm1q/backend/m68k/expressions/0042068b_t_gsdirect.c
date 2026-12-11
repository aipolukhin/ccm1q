/* 0042068b t_gsdirect (BINARY_TAG: string t_gsdirect (its own message for an entry width not 1, 2 or 4): spills the D1 and A0 scratch rules, MOVE.L #values-1,A0, MOVE.L #count-1,D1, ADDQ.L #width,A0, CMP.B/W/L values(PC,A0.L),selector, DBLS D1, BNE default, then the indexed jump (emit_switch_jump) over D1; the value directive (DC.B/W/L) out. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *register_names __asm__("PTR_DAT_004abf78");
extern char index_scratch_register __asm__("DAT_004a90a6");
extern char count_scratch_register __asm__("DAT_004a8ffe");
extern char dc_byte_text[] __asm__("DAT_004a4818");
extern char dc_word_text[] __asm__("DAT_004a4820");
extern char dc_long_text[] __asm__("DAT_004a4828");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_t_gsdirect[] __asm__("s_t_gsdirect_004a4830");
extern int __cdecl spill_temporary_register(int) __asm__("FUN_004213c7");
extern _UNKNOWN count_scratch_rule __asm__("DAT_004a8ff8");
extern _UNKNOWN index_scratch_rule __asm__("DAT_004a90a0");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_move_l_004a483c[] __asm__("s_MOVE.L_#_%s-_004a483c");
extern char str_empty_004a484c[] __asm__("s__%s-%d,%s_004a484c");
extern char str_move_l_0x[] __asm__("s_MOVE.L_#0x%lX,%s_004a4858");
extern char str_addq_l[] __asm__("s__%s_ADDQ.L_#%d,%s_004a486c");
extern char str_cmp_pc_l[] __asm__("s__%s_CMP.%c__%s(PC,%s.L),%s_004a4880");
extern char str_dbls[] __asm__("s_DBLS_%s,_%s_004a489c");
extern char str_bne_004a48ac[] __asm__("s_BNE__%s_004a48ac");
extern char *__cdecl emit_switch_jump(unsigned int, int, int, char) __asm__("FUN_004204c3");
char *__cdecl t_gsdirect(int selector, unsigned int offsets_label, unsigned int values_label, int case_count, int entry_width, _DWORD *value_directive_out, unsigned int default_label) __asm__("FUN_0042068b");

char *__cdecl t_gsdirect(int selector, unsigned int offsets_label, unsigned int values_label, int case_count, int entry_width, _DWORD *value_directive_out, unsigned int default_label)
{
  const char *values_text; // eax
  const char *search_text; // eax
  const char *step_text; // eax
  const char *compare_text; // eax
  const char *loop_text; // eax
  const char *default_text; // eax
  const char *base_text; // [esp-Ch] [ebp-34h]
  const char *count_register_name; // [esp+10h] [ebp-18h]
  const char *index_register_name; // [esp+14h] [ebp-14h]
  const char *selector_register_name; // [esp+18h] [ebp-10h]
  char size_letter; // [esp+1Ch] [ebp-Ch]
  unsigned int loop_label; // [esp+20h] [ebp-8h]
  unsigned int search_label; // [esp+24h] [ebp-4h]
  int last_index; // [esp+3Ch] [ebp+14h]

  selector_register_name = (&register_names)[*(_DWORD *)(selector + 28)];
  index_register_name = (&register_names)[(unsigned __int8)index_scratch_register];
  count_register_name = (&register_names)[(unsigned __int8)count_scratch_register];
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
  lib_fprintf(asm_output, str_move_l_004a483c, values_text);
  search_text = gensym(search_label);
  lib_fprintf(asm_output, str_empty_004a484c, search_text, entry_width, index_register_name);
  lib_fprintf(asm_output, str_move_l_0x, last_index, count_register_name);
  step_text = gensym(loop_label);
  lib_fprintf(asm_output, str_addq_l, step_text, entry_width, index_register_name);
  base_text = gensym(search_label);
  compare_text = gensym(search_label);
  lib_fprintf(asm_output, str_cmp_pc_l, compare_text, size_letter, base_text, index_register_name, selector_register_name);
  loop_text = gensym(loop_label);
  lib_fprintf(asm_output, str_dbls, count_register_name, loop_text);
  default_text = gensym(default_label);
  lib_fprintf(asm_output, str_bne_004a48ac, default_text);
  return emit_switch_jump(offsets_label, last_index, (unsigned __int8)count_scratch_register, 76);
}
