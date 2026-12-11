/* 0042122f. Select legal temporary registers for the requested rules, including eligible busy
 * registers. Return -1 on failure. */
#include "ccm1q_raw.h"
extern int __cdecl ccm_missing_template_diagnostic(char *Format, int) __asm__("FUN_00492f70");
extern char str_tmpselect_0x[] __asm__("s_tmpselect_0x%lX_004a48b8");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int registers_taken __asm__("DAT_004bdc24");
int __cdecl ccm_choose_temporaries(SdsRuleCandidate ***slots, unsigned int excluded_mask, SdsRuleCandidate **output, int capacity) __asm__("FUN_0042122f");

int __cdecl ccm_choose_temporaries(
        SdsRuleCandidate ***slots,
        unsigned int excluded_mask,
        SdsRuleCandidate **output,
        int capacity)
{
  int remaining_busy_count; // [esp+Ch] [ebp-10h]
  SdsRuleCandidate **choice; // [esp+10h] [ebp-Ch]
  int busy_pass; // [esp+14h] [ebp-8h]
  unsigned int register_mask; // [esp+18h] [ebp-4h]

  if ( !*slots )
    return 0;
  if ( !capacity )
    ccm_missing_template_diagnostic(str_tmpselect_0x, (int)slots);
  busy_pass = 0;
LABEL_6:
  if ( busy_pass < 2 )
  {
    for ( choice = *slots; ; ++choice )
    {
      if ( !*choice )
      {
        ++busy_pass;
        goto LABEL_6;
      }
      register_mask = register_masks[(*choice)->opcode_dependent_aux];
      if ( ((excluded_mask | registers_taken) & register_mask) == 0 )
      {
        if ( (ccm_busy_register_mask & register_mask) != 0 )
        {
          if ( !busy_pass )
            continue;
        }
        else if ( busy_pass )
        {
          continue;
        }
        remaining_busy_count = ccm_choose_temporaries(slots + 1, register_mask | excluded_mask, output + 1, capacity - 1);
        if ( remaining_busy_count != -1 )
        {
          *output = *choice;
          return busy_pass + remaining_busy_count;
        }
      }
    }
  }
  return -1;
}
