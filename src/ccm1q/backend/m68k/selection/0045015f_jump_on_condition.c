/* 0045015f jump_on_condition (READ: spills all temporaries, test_condition of the node with the jump label, clear_and_jump to it, then the internal label test_condition asked for) */
#include "ccm1q_raw.h"
extern void ccm_spill_all_temporaries() __asm__("FUN_004211db");
extern SdsDerivationEntryCandidate *__cdecl test_condition(ccm1q_node_candidate *, int *) __asm__("FUN_00421e02");
extern void __cdecl clear_and_jump(int, int, char *Source) __asm__("FUN_00450063");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
void __cdecl jump_on_condition(int condition_node, int jump_label, char *annotation) __asm__("FUN_0045015f");

void __cdecl jump_on_condition(int condition_node, int jump_label, char *annotation)
{
  SdsDerivationEntryCandidate *jump_condition; // eax
  char condition_labels[8]; // [esp+Ch] [ebp-8h] BYREF

  *(_DWORD *)condition_labels = jump_label;
  *(_DWORD *)&condition_labels[4] = 0;
  ccm_spill_all_temporaries();
  jump_condition = test_condition((ccm1q_node_candidate *)condition_node, (int *)condition_labels);
  clear_and_jump((int)jump_condition, jump_label, annotation);
  if ( *(_DWORD *)&condition_labels[4] )
    put_internal_label_line(*(unsigned int *)&condition_labels[4]);
}
