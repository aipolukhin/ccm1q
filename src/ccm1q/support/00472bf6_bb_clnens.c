/* 00472bf6 BINARY: clear expression flags in this action list. */
#include "ccm1q_raw.h"

extern void __cdecl clear_tree_flag_80(int expression) __asm__("FUN_00472b4a");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char unknown_action[] __asm__("s_bb_clnens_-_unknown_action_1_004ad548");
void __cdecl bb_clnens(SdsCompilerActionCandidate *first_action) __asm__("FUN_00472bf6");

void __cdecl bb_clnens(SdsCompilerActionCandidate *first_action)
{
  for (SdsCompilerActionCandidate *action = first_action; action; action = action->next)
  {
    unsigned int kind = action->kind_15;
    if (kind >= 1 && kind <= 3)
      clear_tree_flag_80(action->polymorphic_payload_18);
    else if (kind < 4 || kind == 22 || kind > 30)
      ccm_template_error(unknown_action);
  }
}
