#include "compiler_abi.h"
#include "expression_evaluation.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"
#include "options_file.h"

void copy_words48(unsigned int *destination, const unsigned int *source);
int lib_printf(const char *format, ...);
extern char str_fold_intermediate_en[];
int print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char str_into_folden_3[];
extern char fold_intermediate_trace_end[];
int push_diagnostic_position(int);
int item_tree(int);
int has_side_effects(int);
int pop_diagnostic_position(void);

int fold_intermediate(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                      SdsExpression *assignment, SdsExpression *destination,
                      unsigned int *changed)
{
  copy_words48((unsigned int *)destination, (const unsigned int *)assignment->high_word_or_right);
  SdsAction *action = definition->action_or_context;
  action->kind = SDS_ACTION_ELIDED_EXPRESSION;
  mark_label_flag2(block, definition);
  if (compiler_options.dump_function_passes) {
    lib_printf(str_fold_intermediate_en);
    print_hex_word(&debug_output_file, (int)assignment);
    lib_printf(str_into_folden_3);
    print_hex_word(&debug_output_file, (int)destination);
    lib_printf(fold_intermediate_trace_end);
  }
  SdsSourceStatement *source = block->statement_tail;
  push_diagnostic_position(source->diagnostic_position);
  SdsExpression *tree = (SdsExpression *)item_tree((int)source);
  if (!has_side_effects((int)tree))
    *changed |= eval_en(tree);
  return pop_diagnostic_position();
}
