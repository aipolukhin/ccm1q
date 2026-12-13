/* Expand a matched backend rule and reserve its temporary registers. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "template_output.h"
#include "instruction_rules.h"
#include "register_reuse.h"

extern unsigned char ccm_special_temporary_selected;
extern unsigned char ccm_special_temporary_mode;
SdsExpression *make_typed_constant(unsigned int, SdsTypeHeader *);
int ccm_slot_type_matches(int register_id, SdsExpression *slot_expression);
int tmpreg(SdsInstructionRule *, int);
int ccm_template_error(char *);
extern char ccm_temporary_error_text[];
int ccm_choose_temporaries(SdsInstructionRule ***, unsigned int, SdsInstructionRule **, int);
void backend_invalidate_register_mask(unsigned int);
extern unsigned int register_masks[24];
extern SdsInstructionRule *ccm_current_rule;
extern SdsExpression *ccm_current_node;
extern char *ccm_left_operand;
extern char *ccm_right_operand;
extern unsigned int rule_output_scratch[3];
extern int ccm_internal_name_ids[];
extern int ccm_temporary_count;
extern SdsInstructionRule **ccm_selected_temporaries;
extern unsigned int ccm_busy_register_mask;

unsigned int backend_expand_rule_template(SdsInstructionRule *record, SdsExpression *node,
                                          unsigned int excluded_mask, char *left, char *right) {
  SdsInstructionRule ***slot_lists;
  SdsInstructionRule **candidates;
  SdsInstructionRule *choices[9];
  unsigned char saved_busy[12];
  SdsTypeHeader slot_header;
  SdsExpression *slot_expression;
  SdsInstructionRule *rule;
  unsigned int selected_mask;
  int count = 0;

  ccm_special_temporary_selected = 0;
  ccm_special_temporary_mode = 0;
  if (record->temporary_selector_or_busy_preserve != TEMPORARY_NONE &&
      record->temporary_selector_or_busy_preserve != TEMPORARY_DISABLED &&
      record->node_opcode != EXPR_REGISTER) {
    slot_lists = temporary_requirements(record->temporary_selector_or_busy_preserve);
    if (ccm_special_temporary_mode) {
      slot_header = node->type_header;
      slot_expression = make_typed_constant(
          ((SdsExpression *)node->high_word_or_right)->value_or_left, &slot_header);
      for (candidates = *slot_lists;
           *candidates &&
           !ccm_slot_type_matches((*candidates)->opcode_dependent_aux, slot_expression);
           ++candidates) {
      }
      if (*candidates) {
        ccm_special_temporary_selected = 1;
        choices[count] = *candidates;
        saved_busy[count++] = (unsigned char)tmpreg(*candidates, 1);
      }
    }
    if (!count) {
      if (ccm_choose_temporaries(slot_lists, excluded_mask, choices, 9) == -1)
        ccm_template_error(ccm_temporary_error_text);
      while (*slot_lists++) {
        rule = choices[count];
        saved_busy[count] = (unsigned char)tmpreg(rule, 1);
        backend_invalidate_register_mask(register_masks[rule->opcode_dependent_aux]);
        ++count;
      }
    }
  }
  ccm_current_rule = record;
  ccm_current_node = node;
  ccm_left_operand = left;
  ccm_right_operand = right;
  asm_template_cursor = asm_template_buffer;
  __builtin_memset(rule_output_scratch, 0, sizeof(rule_output_scratch));
  ccm_internal_name_ids[0] = 0;
  ccm_temporary_count = count;
  ccm_selected_temporaries = choices;
  sds_replace((char *)record->template_pointer, 0, 0);
  if (ccm_special_temporary_mode) {
    if (!ccm_special_temporary_selected)
      ccm_bind_special_temporary(choices[0]->opcode_dependent_aux, slot_expression);
    ccm_special_temporary_mode = 0;
    count = 0;
    ccm_special_temporary_selected = 0;
    ccm_busy_register_mask &= ~register_masks[choices[0]->opcode_dependent_aux];
  }
  selected_mask = 0;
  while (count) {
    rule = choices[--count];
    if (saved_busy[count])
      selected_mask |= register_masks[rule->opcode_dependent_aux];
    else
      ccm_busy_register_mask &= ~register_masks[rule->opcode_dependent_aux];
  }
  return selected_mask;
}
