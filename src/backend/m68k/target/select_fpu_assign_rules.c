#include "compiler_abi.h"
#include "target_profile.h"

extern SdsInstructionRule *fpu_assign_zero_rule_slot;
extern SdsInstructionRule fmovecr_x_0f_assign_rule;
extern SdsInstructionRule *fpu_assign_one_rule_slot;
extern SdsInstructionRule fmovecr_x_32_assign_rule;
extern SdsInstructionRule fmove_s_load_assign_rule;
extern SdsInstructionRule *fmove_s_load_assign_rule_slot;
extern SdsInstructionRule *fmove_s_store_assign_rule_slot;
extern SdsInstructionRule fmove_s_store_assign_rule;
extern SdsInstructionRule *fmove_s_immediate_assign_rule_slot;
extern SdsInstructionRule fmove_s_immediate_assign_rule;
extern SdsInstructionRule *fmove_d_load_assign_rule_slot;
extern SdsInstructionRule fmove_d_load_assign_rule;
extern SdsInstructionRule *fmove_d_store_assign_rule_slot;
extern SdsInstructionRule fmove_d_store_assign_rule;
extern SdsInstructionRule *fmove_x_assign_rule_slot;
extern SdsInstructionRule fmove_x_assign_rule;
extern SdsInstructionRule *fmove_s_through_d0_assign_rule_slot;
extern SdsInstructionRule fmove_s_through_d0_assign_rule;
extern SdsInstructionRule *fmove_d_through_d0_assign_rule_slot;
extern SdsInstructionRule fmove_d_through_d0_assign_rule;
short select_fpu_assign_rules(void)
{
  unsigned short features = target_profile.instruction_features;
  if ( features & M68K_FPU_MOVE_CONSTANT )
  {
    fpu_assign_zero_rule_slot = &fmovecr_x_0f_assign_rule;
    fpu_assign_one_rule_slot = &fmovecr_x_32_assign_rule;
  }
  else
  {
    fpu_assign_zero_rule_slot = &fmove_s_load_assign_rule;
    fpu_assign_one_rule_slot = &fmove_s_load_assign_rule;
  }
  fmove_s_load_assign_rule_slot = &fmove_s_load_assign_rule;
  fmove_s_store_assign_rule_slot = &fmove_s_store_assign_rule;
  fmove_s_immediate_assign_rule_slot = &fmove_s_immediate_assign_rule;
  fmove_d_load_assign_rule_slot = &fmove_d_load_assign_rule;
  fmove_d_store_assign_rule_slot = &fmove_d_store_assign_rule;
  fmove_x_assign_rule_slot = &fmove_x_assign_rule;
  fmove_s_through_d0_assign_rule_slot = &fmove_s_through_d0_assign_rule;
  fmove_d_through_d0_assign_rule_slot = &fmove_d_through_d0_assign_rule;
  return (short)features;
}
