/* 004340d0 allocate_rule_register (READ: the first register rule (register_rules) of the type class and wanted register whose register is free; taken into registers_taken) */
#include "ccm1q_raw.h"
extern int register_rules[68] __asm__("DAT_004bc610");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl add_home_reg(int, char *Source) __asm__("FUN_00409798");
extern char home_frames_wanted __asm__("DAT_004be700");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int home_frames_off __asm__("DAT_004be754");
int __cdecl allocate_rule_register(char type_class, int wanted_register, char *home_name) __asm__("FUN_004340d0");

int __cdecl allocate_rule_register(char type_class, int wanted_register, char *home_name)
{
  int *rule; // [esp+Ch] [ebp-Ch]
  unsigned int rule_mask; // [esp+14h] [ebp-4h]
  int chosen_register; // [esp+24h] [ebp+Ch]

  for ( rule = register_rules; ; ++rule )
  {
    if ( !*rule )
      return -1;
    if ( (wanted_register < 0 || *(unsigned __int8 *)(*rule + 6) == wanted_register) && (*(_DWORD *)*rule & (1 << type_class)) != 0 )
    {
      rule_mask = register_masks[*(unsigned __int8 *)(*rule + 6)];
      if ( ((ccm_busy_register_mask | registers_taken) & rule_mask) == 0 )
        break;
    }
  }
  chosen_register = *(unsigned __int8 *)(*rule + 6);
  if ( home_frames_wanted && asm_output && home_name && !home_frames_off )
    add_home_reg(chosen_register, home_name);
  registers_taken |= rule_mask;
  return chosen_register;
}
