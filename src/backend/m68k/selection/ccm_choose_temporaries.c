/* Select legal temporary registers for the requested rules, including eligible busy
 * registers. Return -1 on failure. */
#include "compiler_abi.h"
extern int __cdecl ccm_missing_template_diagnostic(char *Format, int);
extern char str_tmpselect_0x[];
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
extern int registers_taken;
int __cdecl ccm_choose_temporaries(SdsInstructionRule ***slots, unsigned int excluded_mask, SdsInstructionRule **output, int capacity);

int __cdecl ccm_choose_temporaries(
        SdsInstructionRule ***slots,
        unsigned int excluded_mask,
        SdsInstructionRule **output,
        int capacity)
{
  int remaining_busy_count;
  SdsInstructionRule **choice;
  int busy_pass;
  unsigned int register_mask;

  if ( !*slots )
    return 0;
  if ( !capacity )
    ccm_missing_template_diagnostic(str_tmpselect_0x, (int)slots);
  busy_pass = 0;
try_next_register_pass:
  if ( busy_pass < 2 )
  {
    for ( choice = *slots; ; ++choice )
    {
      if ( !*choice )
      {
        ++busy_pass;
        goto try_next_register_pass;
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
