#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_evaluation.h"
#include "fold_analysis.h"
#include "liveness_actions.h"
#include "options_file.h"

SdsSourceRewriteUse *find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
int item_tree(int);
extern char backend_normalized_opcodes[];
int ccm_template_error(char *message);
extern char str_fold_constants_bad_aop[];
SdsExpression *copy_expression_tree(SdsExpression *tree);
int make_node(char opcode, int left, int right, int result_type);
void copy_words48(unsigned int *destination, const unsigned int *source);
int lib_printf(const char *format, ...);
extern char str_folding_constant_0[];
int print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char str_into[];
extern char fold_constant_operand_trace_end[];
int push_diagnostic_position(int position);
int pop_diagnostic_position(void);
int refind_item_objects(void *, SdsExpression *);
int header_is_pointer(SdsTypeHeader *type_header);
int is_foldable_leaf(int);
int find_first_same_expression(SdsExpression *node, int);
SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern char str_folding_constant[];
extern char str_into_3[];
extern char fold_constant_result_trace_end[];

int fold_constants(SdsSourceStatement *definition, const SdsSourceUseRecord *definition_use,
                   const SdsExpression *assignment, unsigned int *changed)
{
  void *owner_identity = definition_use->owner_identity;
  unsigned int assigned_variable = assignment->value_or_left;
  SdsExpression *assigned_constant = (SdsExpression *)assignment->high_word_or_right;
  int folded = 0;

  for (SdsSourceStatement *statement = definition->next; statement; statement = statement->next) {
    SdsSourceRewriteUse *use = find_rewrite_use(statement, owner_identity, 0);
    if (!use || !use->use_count) {
      if (use && use->definition_count)
        break;
      continue;
    }

    SdsExpression *tree = (SdsExpression *)item_tree((int)statement);
    if (use->definition_count) {
      int opcode = (signed char)tree->opcode;
      if (!(backend_opcode_class_flags[opcode] & EXPR_CLASS_ASSIGNMENT) || opcode == EXPR_ASSIGN ||
          !is_foldable_leaf((int)tree->high_word_or_right))
        break;

      SdsExpression *read = (SdsExpression *)tree->value_or_left;
      if (header_is_pointer(&read->type_header) || read->opcode != EXPR_INDIRECTION)
        break;
      const SdsExpression *address = (const SdsExpression *)read->value_or_left;
      void *read_identity = (void *)address->rewrite_owner;
      if (!read_identity || owner_identity != read_identity)
        break;

      SdsTypeHeader assignment_type = tree->type_header;
      int normalized_opcode;
      for (normalized_opcode = 0; normalized_opcode < EXPRESSION_OPCODE_COUNT; ++normalized_opcode) {
        if (normalized_opcode != EXPR_MULTIPLY_BYTES && normalized_opcode != EXPR_MULTIPLY_WORDS &&
            backend_normalized_opcodes[normalized_opcode] == opcode)
          break;
      }
      if (normalized_opcode >= EXPRESSION_OPCODE_COUNT)
        ccm_template_error(str_fold_constants_bad_aop);

      SdsTypeHeader constant_type = assigned_constant->type_header;
      SdsExpression *right_copy = copy_expression_tree((SdsExpression *)tree->high_word_or_right);
      SdsExpression *constant_copy = copy_expression_tree(assigned_constant);
      int operation = make_node(normalized_opcode, (int)constant_copy, (int)right_copy, (int)&constant_type);
      SdsExpression *replacement = (SdsExpression *)make_node(EXPR_ASSIGN, (int)read, operation, (int)&assignment_type);
      ccm_copy_bytes_forward(tree, replacement, sizeof(*tree));
      if (compiler_options.dump_function_passes) {
        lib_printf(str_folding_constant_0);
        print_hex_word(&debug_output_file, (int)assigned_constant);
        lib_printf(str_into);
        print_hex_word(&debug_output_file, (int)tree);
        lib_printf(fold_constant_operand_trace_end);
      }
      push_diagnostic_position(statement->diagnostic_position);
      if (eval_en(tree) && !statement->next)
        *changed = 1;
      pop_diagnostic_position();
      refind_item_objects(statement, tree);
      lv_repair_action(statement);
      folded = 1;
      break;
    }

    if (!tree)
      continue;

    int replaced = 0;
    for (;;) {
      SdsExpression *occurrence = (SdsExpression *)find_first_same_expression(tree, assigned_variable);
      if (!occurrence)
        break;
      SdsTypeHeader target_type = occurrence->type_header;
      SdsExpression *copy = backend_copy_expression_node(assigned_constant);
      SdsExpression *converted = backend_convert_expression_type(copy, &target_type);
      copy_words48((unsigned int *)occurrence, (const unsigned int *)converted);
      if (compiler_options.dump_function_passes) {
        lib_printf(str_folding_constant);
        print_hex_word(&debug_output_file, (int)assigned_constant);
        lib_printf(str_into_3);
        print_hex_word(&debug_output_file, (int)occurrence);
        lib_printf(fold_constant_result_trace_end);
      }
      replaced = 1;
    }
    if (replaced) {
      push_diagnostic_position(statement->diagnostic_position);
      if (eval_en(tree) && !statement->next)
        *changed = 1;
      pop_diagnostic_position();
      refind_item_objects(statement, tree);
      lv_repair_action(statement);
      folded = 1;
    }
  }
  return folded;
}
