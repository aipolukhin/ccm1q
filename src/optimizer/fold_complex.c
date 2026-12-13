#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_evaluation.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"
#include "options_file.h"

SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int ccm_same_expression(int, int);
int push_diagnostic_position(int);
int item_tree(int);
int pop_diagnostic_position(void);
void copy_words48(unsigned int *destination, const unsigned int *source);
int lib_printf(const char *format, ...);
extern char str_fold_complex_constant_en[];
int print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char fold_complex_input_trace_end[];
extern char str_fold_complex_en[];
extern char str_into_folden[];
extern char fold_complex_result_trace_end[];

int fold_complex(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                 SdsExpression *assignment, SdsExpression *destination,
                 unsigned int *changed)
{
  SdsSourceStatement *source = block->last_action->source_statement;
  const SdsExpression *value = assignment->opcode == EXPR_ASSIGN
      ? (const SdsExpression *)assignment->high_word_or_right : 0;
  if (value && value->opcode == EXPR_CONSTANT && !(value->flags & 8u)) {
    SdsExpression *node = backend_copy_expression_node(value);
    SdsTypeHeader target_type = destination->type_header;
    node = backend_convert_expression_type(node, &target_type);
    if (ccm_same_expression((int)destination, (int)node))
      return 0;
    copy_words48((unsigned int *)destination, (const unsigned int *)node);
    push_diagnostic_position(source->diagnostic_position);
    node = (SdsExpression *)item_tree((int)source);
    *changed |= eval_en(node);
    pop_diagnostic_position();
    if (compiler_options.dump_function_passes) {
      lib_printf(str_fold_complex_constant_en);
      print_hex_word(&debug_output_file, (int)destination);
      lib_printf(fold_complex_input_trace_end);
    }
  } else {
    copy_words48((unsigned int *)destination, (const unsigned int *)assignment);
    SdsAction *action = definition->action_or_context;
    action->kind = SDS_ACTION_ELIDED_EXPRESSION;
    mark_label_flag2(block, definition);
    if (compiler_options.dump_function_passes) {
      lib_printf(str_fold_complex_en);
      print_hex_word(&debug_output_file, (int)assignment);
      lib_printf(str_into_folden);
      print_hex_word(&debug_output_file, (int)destination);
      lib_printf(fold_complex_result_trace_end);
    }
  }
  return 1;
}
