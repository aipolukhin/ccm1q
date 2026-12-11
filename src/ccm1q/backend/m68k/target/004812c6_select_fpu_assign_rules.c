/* 004812c6 select_fpu_assign_rules (READ: assign_rules (opcode 51) slots 46-55: FMOVECR.X #0x0f / #0x32 (0.0 / 1.0 from the FPU constant ROM) when target_option_word & 0x20 (68882), else FMOVE.S; then FMOVE.S/D/X loads, stores and immediates, and the through-D0 forms; the value the target option word. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 target_option_word __asm__("DAT_004bd3f4");
extern int assign_rules_46 __asm__("DAT_004b39a0");
extern _UNKNOWN fmovecr_x_0f_assign_rule __asm__("DAT_004b3a00");
extern int assign_rules_47 __asm__("DAT_004b39a4");
extern _UNKNOWN fmovecr_x_32_assign_rule __asm__("DAT_004b3a18");
extern _UNKNOWN fmove_s_load_assign_rule __asm__("DAT_004b3a30");
extern int assign_rules_48 __asm__("DAT_004b39a8");
extern int assign_rules_49 __asm__("DAT_004b39ac");
extern _UNKNOWN fmove_s_store_assign_rule __asm__("DAT_004b3a48");
extern int assign_rules_50 __asm__("DAT_004b39b0");
extern _UNKNOWN fmove_s_immediate_assign_rule __asm__("DAT_004b3a60");
extern int assign_rules_51 __asm__("DAT_004b39b4");
extern _UNKNOWN fmove_d_load_assign_rule __asm__("DAT_004b3a78");
extern int assign_rules_52 __asm__("DAT_004b39b8");
extern _UNKNOWN fmove_d_store_assign_rule __asm__("DAT_004b3a90");
extern int assign_rules_53 __asm__("DAT_004b39bc");
extern _UNKNOWN fmove_x_assign_rule __asm__("DAT_004b3aa8");
extern int assign_rules_54 __asm__("DAT_004b39c0");
extern _UNKNOWN fmove_s_through_d0_assign_rule __asm__("DAT_004b3ac0");
extern int assign_rules_55 __asm__("DAT_004b39c4");
extern _UNKNOWN fmove_d_through_d0_assign_rule __asm__("DAT_004b3ad8");
__int16 select_fpu_assign_rules() __asm__("FUN_004812c6");

__int16 select_fpu_assign_rules()
{
  __int16 target_word; // ax

  target_word = target_option_word;
  if ( (target_option_word & 0x20) != 0 )
  {
    assign_rules_46 = (int)&fmovecr_x_0f_assign_rule;
    assign_rules_47 = (int)&fmovecr_x_32_assign_rule;
  }
  else
  {
    assign_rules_46 = (int)&fmove_s_load_assign_rule;
    assign_rules_47 = (int)&fmove_s_load_assign_rule;
  }
  assign_rules_48 = (int)&fmove_s_load_assign_rule;
  assign_rules_49 = (int)&fmove_s_store_assign_rule;
  assign_rules_50 = (int)&fmove_s_immediate_assign_rule;
  assign_rules_51 = (int)&fmove_d_load_assign_rule;
  assign_rules_52 = (int)&fmove_d_store_assign_rule;
  assign_rules_53 = (int)&fmove_x_assign_rule;
  assign_rules_54 = (int)&fmove_s_through_d0_assign_rule;
  assign_rules_55 = (int)&fmove_d_through_d0_assign_rule;
  return target_word;
}
