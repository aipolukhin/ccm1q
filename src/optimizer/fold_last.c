#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"
#include "options_file.h"

int item_tree(int);
extern char str_fold_last[];
int find_single_occurrence(SdsExpression *node, int);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
int lib_printf(const char *format, ...);
extern char str_fold_last_action[];
int print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char fold_last_trace_separator[];
extern char str_into_7[];
extern char fold_last_trace_end[];

int fold_last(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
              const SdsSourceUseRecord *use)
{
  SdsExpression *assignment = (SdsExpression *)item_tree((int)definition);
  SdsExpression *use_tree = (SdsExpression *)item_tree((int)use->context_handle);
  if (!assignment || !use_tree)
    report_internal_error(str_fold_last);
  SdsExpression *occurrence = (SdsExpression *)find_single_occurrence(use_tree, (int)assignment->left_operand);
  if (!occurrence || !same_type_class(&occurrence->type_header, &assignment->type_header))
    return 0;

  ccm_copy_bytes_forward(occurrence, assignment, sizeof(*occurrence));
  mark_label_flag2(block, definition);
  SdsAction *action = definition->action_or_context;
  action->kind = SDS_ACTION_ELIDED_EXPRESSION;
  if (compiler_options.dump_function_passes) {
    lib_printf(str_fold_last_action);
    print_hex_word(&debug_output_file, (int)action);
    lib_printf(fold_last_trace_separator);
    print_hex_word(&debug_output_file, (int)assignment);
    lib_printf(str_into_7);
    print_hex_word(&debug_output_file, (int)occurrence);
    lib_printf(fold_last_trace_end);
  }
  return 1;
}
