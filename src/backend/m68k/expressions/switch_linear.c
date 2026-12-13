#include "compiler_abi.h"
#include "compiler_operators.h"
#include "options_file.h"
#include "switch_strategy.h"

SdsExpression *backend_copy_expression_node(const void *);
int make_typed_constant(int value, const SdsTypeHeader *type);
int make_node(char opcode, int left, int right, int result_type);
extern SdsTypeHeader int_type_header;
int lib_sprintf(char *buffer, const char *format, ...);
extern char str_case_0x[];
void emit_conditional_branch(SdsTypeHeader *condition, unsigned int label, char *comment);
int emit_jump_to_label(int opcode, unsigned int label, char *comment);
extern int branch_always_code;
extern char str_default[];
int falls_into(unsigned int *block, int next_block);

void switch_linear(SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                   const SdsSwitchNarrowing *range)
{
  int shift = switch_range(block, range);
  SdsExpression *selector = block->branch_expression;
  SdsTypeHeader selector_type = selector->type_header;
  const SdsSourceFlowBlock *default_target = block->branch_target;
  unsigned int default_label = default_target->emission_label;

  for (const SdsSwitchCaseChunk *chunk = cases->targets; chunk; chunk = chunk->next) {
    for (unsigned int index = 0; index < chunk->count; ++index) {
      const SdsSwitchCase *entry = &chunk->entries[index];
      unsigned int label = entry->target_block->emission_label;
      unsigned int value = (unsigned int)entry->value >> shift;
      if (compiler_options.fold_branches && label == default_label) {
        unsigned int start = index + 1;
        int all_default = 1;
        for (const SdsSwitchCaseChunk *rest = chunk; all_default && rest; rest = rest->next) {
          for (unsigned int i = start; all_default && i < rest->count; ++i) {
            if (rest->entries[i].target_block != default_target)
              all_default = 0;
          }
          start = 0;
        }
        if (all_default)
          break;
      }
      SdsExpression *copy = backend_copy_expression_node(selector);
      int constant = make_typed_constant(value, &selector_type);
      SdsExpression *condition = (SdsExpression *)make_node(EXPR_EQUAL, (int)copy, constant, (int)&int_type_header);
      char comment[68];
      lib_sprintf(comment, str_case_0x, value << shift, value << shift);
      emit_conditional_branch(&condition->type_header, label, comment);
    }
  }

  if (!compiler_options.fold_branches || !falls_into((unsigned int *)block, (int)default_target))
    emit_jump_to_label(branch_always_code, default_target->emission_label, str_default);
}
