/* 00472ca8 BINARY: clear expression flags, then visit trees under their source positions. */
#include "ccm1q_raw.h"

typedef struct {
  SdsCompilerBlockCandidate header;
  unsigned int unknown_2c;
  SdsNodeCandidate *exit_expression;
} BlockExitView;

typedef struct {
  unsigned char prefix[18];
  unsigned short diagnostic_position;
  signed char record_class;
} LabelPositionView;

_Static_assert(__builtin_offsetof(BlockExitView, exit_expression) == 48, "compiler block exit offset");

extern void __cdecl bb_clnens(SdsCompilerActionCandidate *actions) __asm__("FUN_00472bf6");
extern void __cdecl clear_tree_flag_80(int expression) __asm__("FUN_00472b4a");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern int __cdecl push_diagnostic_position(int position) __asm__("FUN_0041ba4c");
extern int __cdecl set_diagnostic_position(int position) __asm__("FUN_0041baa3");
extern int __cdecl pop_diagnostic_position(void) __asm__("FUN_0041baf2");
extern unsigned int __cdecl return_third(unsigned int block, unsigned int action, unsigned int expression) __asm__("FUN_00472b37");
extern char unknown_exit_before[] __asm__("s_bb_chkens_-_unknown_block_exit_1_004ad568");
extern char unknown_action[] __asm__("s_bb_chkens_-_unknown_action_004ad58c");
extern char unknown_exit_after[] __asm__("s_bb_chkens_-_unknown_block_exit_004ad5a8");
int __cdecl bb_chkens(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00472ca8");

int __cdecl bb_chkens(SdsCompilerBlockCandidate *first_block)
{
  for (SdsCompilerBlockCandidate *block = first_block; block; block = block->next)
  {
    bb_clnens(block->action_list_10);
    switch (block->branch_kind_24)
    {
      case 0:
      case 1:
      case 2:
      case 6:
        break;
      case 3:
      case 4:
      case 5:
      case 7:
        clear_tree_flag_80((int)((BlockExitView *)block)->exit_expression);
        break;
      default:
        ccm_template_error(unknown_exit_before);
        break;
    }
  }

  push_diagnostic_position(0);
  for (SdsCompilerBlockCandidate *block = first_block; block; block = block->next)
  {
    for (SdsCompilerActionCandidate *action = block->action_list_10; action; action = action->next)
    {
      unsigned int kind = action->kind_15;
      if (kind >= 1 && kind <= 3)
        action->polymorphic_payload_18 = return_third((unsigned int)block, (unsigned int)action, action->polymorphic_payload_18);
      else if (kind == 5)
      {
        const LabelPositionView *label = (const LabelPositionView *)action->polymorphic_payload_18;
        if (label->record_class >= 32 && label->record_class <= 79)
          set_diagnostic_position(label->diagnostic_position);
      }
      else if (kind < 4 || kind == 22 || kind > 30)
        ccm_template_error(unknown_action);
    }
    switch (block->branch_kind_24)
    {
      case 0:
      case 1:
      case 2:
      case 6:
        break;
      case 3:
      case 4:
      case 5:
      case 7:
      {
        BlockExitView *view = (BlockExitView *)block;
        view->exit_expression = (SdsNodeCandidate *)return_third((unsigned int)block, 0, (unsigned int)view->exit_expression);
        break;
      }
      default:
        ccm_template_error(unknown_exit_after);
        break;
    }
  }
  return pop_diagnostic_position();
}
