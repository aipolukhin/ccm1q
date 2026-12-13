#include "compiler_abi.h"
#include "instruction_rules.h"
extern SdsInstructionRule *register_rules[REGISTER_RULE_LIST_CAPACITY];
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
extern int registers_taken;
extern int __cdecl add_home_reg(int, char *Source);
extern char home_frames_wanted;
extern FILE *asm_output;
extern int home_frames_off;
int __cdecl allocate_rule_register(char type_class, int wanted_register, char *home_name);

int __cdecl allocate_rule_register(char type_class, int wanted_register, char *home_name)
{
  SdsInstructionRule **rule;
  unsigned int rule_mask;
  int chosen_register;

  for ( rule = register_rules; ; ++rule )
  {
    if ( !*rule )
      return -1;
    if ( (wanted_register < 0 || (*rule)->opcode_dependent_aux == wanted_register) && ((*rule)->type_class_mask & (1 << type_class)) != 0 )
    {
      rule_mask = register_masks[(*rule)->opcode_dependent_aux];
      if ( ((ccm_busy_register_mask | registers_taken) & rule_mask) == 0 )
        break;
    }
  }
  chosen_register = (*rule)->opcode_dependent_aux;
  if ( home_frames_wanted && asm_output && home_name && !home_frames_off )
    add_home_reg(chosen_register, home_name);
  registers_taken |= rule_mask;
  return chosen_register;
}
