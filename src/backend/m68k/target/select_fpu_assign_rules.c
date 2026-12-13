#include "compiler_abi.h"
#include "target_profile.h"
extern int assign_rules_46;
extern char fmovecr_x_0f_assign_rule;
extern int assign_rules_47;
extern char fmovecr_x_32_assign_rule;
extern char fmove_s_load_assign_rule;
extern int assign_rules_48;
extern int assign_rules_49;
extern char fmove_s_store_assign_rule;
extern int assign_rules_50;
extern char fmove_s_immediate_assign_rule;
extern int assign_rules_51;
extern char fmove_d_load_assign_rule;
extern int assign_rules_52;
extern char fmove_d_store_assign_rule;
extern int assign_rules_53;
extern char fmove_x_assign_rule;
extern int assign_rules_54;
extern char fmove_s_through_d0_assign_rule;
extern int assign_rules_55;
extern char fmove_d_through_d0_assign_rule;
short select_fpu_assign_rules();

short select_fpu_assign_rules()
{
  short target_word;

  target_word = (short)target_profile.instruction_features;
  if ( (target_profile.instruction_features & M68K_FPU_MOVE_CONSTANT) != 0 )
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
