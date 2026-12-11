/* 004204c3 emit_switch_jump (READ: the jump of a switch table: MOVE.size _label(PC,reg.index*scale),reg (or ADD.index reg,reg twice for L and the unscaled MOVE), then JMP _label(PC,reg.size); the value DC.L or DC.W) */
#include "ccm1q_raw.h"
extern char *register_names __asm__("PTR_DAT_004abf78");
extern char opt_16 __asm__("DAT_004be656");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_switch_range_too_large_for_force[] __asm__("s_Switch_range_too_large_for_force_004a4770");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern _BYTE *__cdecl gensym(unsigned int a1) __asm__("FUN_004057f5");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_move_pc_004a47d4[] __asm__("s_MOVE.%c__%s(PC,%s.%c*%d),%s_004a47d4");
extern char str_add_004a4798[] __asm__("s_ADD.%c_%s,%s_004a4798");
extern char str_add_004a47a8[] __asm__("s_ADD.%c_%s,%s_004a47a8");
extern char str_move_pc_004a47b8[] __asm__("s_MOVE.%c__%s(PC,%s.%c),%s_004a47b8");
extern __int16 target_option_word_2 __asm__("DAT_004bd3f6");
extern char str_jmp_pc[] __asm__("s_JMP__%s(PC,%s.%c)_004a47f4");
extern char ccm1q_ref_004a4808[] __asm__("DAT_004a4808");
extern char ccm1q_ref_004a4810[] __asm__("DAT_004a4810");
char *__cdecl emit_switch_jump(unsigned int label, int range, int register_index, char index_size) __asm__("FUN_004204c3");

char *__cdecl emit_switch_jump(unsigned int label, int range, int register_index, char index_size)
{
  const char *move_label; // eax
  const char *scaled_label; // eax
  const char *jump_label; // eax
  const char *register_name; // [esp+Ch] [ebp-Ch]
  char operation_size; // [esp+10h] [ebp-8h]

  register_name = (&register_names)[register_index];
  if ( opt_16 && ptrf_option != 2 && (target_cpu_flags_3 & 0x10) != 0 )
    operation_size = 76;
  else
    operation_size = 87;
  if ( operation_size == 87 && (!fits_signed(range, 16) || !fits_signed(2 * range, 16)) )
    ccm_raw_template_message(str_switch_range_too_large_for_force);
  if ( (target_option_word_2 & 2) != 0 )
  {
    scaled_label = gensym(label);
    lib_fprintf(asm_output, str_move_pc_004a47d4, operation_size, scaled_label, register_name, index_size, operation_size == 76 ? 4 : 2, register_name);
  }
  else
  {
    lib_fprintf(asm_output, str_add_004a4798, index_size, register_name, register_name);
    if ( operation_size == 76 )
      lib_fprintf(asm_output, str_add_004a47a8, index_size, register_name, register_name);
    move_label = gensym(label);
    lib_fprintf(asm_output, str_move_pc_004a47b8, operation_size, move_label, register_name, index_size, register_name);
  }
  jump_label = gensym(label);
  lib_fprintf(asm_output, str_jmp_pc, jump_label, register_name, operation_size);
  if ( operation_size == 76 )
    return ccm1q_ref_004a4808;
  else
    return ccm1q_ref_004a4810;
}
