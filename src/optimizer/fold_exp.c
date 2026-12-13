#include "compiler_abi.h"
#include "expression_evaluation.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"
#include "options_file.h"

int item_tree(int);
int ccm_template_error(char *message);
extern char str_fold_exp[];
int find_single_occurrence(SdsExpression *node, int);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
int lib_printf(const char *format, ...);
extern char str_fold_exp_action[];
int print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char fold_exp_trace_separator[];
extern char str_into_5[];
extern char fold_exp_trace_end[];

int fold_exp(SdsSourceStatement *definition, const SdsSourceUseRecord *use)
{
  SdsExpression *assignment = (SdsExpression *)item_tree((int)definition);
  SdsSourceStatement *use_item = use->context_handle;
  SdsExpression *use_tree = (SdsExpression *)item_tree((int)use_item);
  if (!assignment || !use_tree)
    ccm_template_error(str_fold_exp);
  SdsExpression *occurrence = (SdsExpression *)find_single_occurrence(use_tree, assignment->value_or_left);
  if (!occurrence || !same_type_class(&occurrence->type_header, &assignment->type_header))
    return 0;

  SdsExpression *value = (SdsExpression *)assignment->high_word_or_right;
  SdsTypeHeader target_type = occurrence->type_header;
  if (!same_type_class(&target_type, &value->type_header))
    value = convert_for_address(value, &target_type);
  ccm_copy_bytes_forward(occurrence, value, sizeof(*occurrence));
  eval_en((SdsExpression *)item_tree((int)use_item));
  SdsAction *action = definition->action_or_context;
  action->kind = SDS_ACTION_ELIDED_EXPRESSION;
  if (compiler_options.dump_function_passes) {
    lib_printf(str_fold_exp_action);
    print_hex_word(&debug_output_file, (int)action);
    lib_printf(fold_exp_trace_separator);
    print_hex_word(&debug_output_file, assignment->high_word_or_right);
    lib_printf(str_into_5);
    print_hex_word(&debug_output_file, (int)occurrence);
    lib_printf(fold_exp_trace_end);
  }
  return 1;
}
