#include "compiler_abi.h"
#include "assembly_output.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "switch_strategy.h"
#include "compiler_operators.h"

extern char str_default[];
extern char str_case_0x[];
extern char str_0x_0x[];
extern char str_cases_0x_to_0x[];
extern int branch_always_code;
extern unsigned int int_type_header[2];

int lib_sprintf(char *buffer, const char *format, ...);
char *lib_strcpy(char *destination, const char *source);
SdsExpression *backend_copy_expression_node(const void *source);
int backend_lower_condition_selector(int condition, signed char type_class, int *auxiliary);
int ccm_new_internal_name_id(void);

typedef struct SwitchTreeSlice {
  SdsSwitchCaseIterator first;
  SdsSwitchCaseIterator last;
  unsigned int low_bound;
  unsigned int high_bound;
} SwitchTreeSlice;

typedef struct SwitchTreePartition {
  SwitchTreeSlice below;
  SdsSwitchCaseIterator run_first;
  SdsSwitchCaseIterator run_last;
  SwitchTreeSlice above;
  int has_below;
  int has_above;
} SwitchTreePartition;

static int consecutive_cases(const SdsSwitchCaseIterator *first,
                             const SdsSwitchCaseIterator *last, int shift)
{
  return switch_case_value(last) - switch_case_value(first) == 1 << shift &&
         switch_case_target(first) == switch_case_target(last);
}

/* Partition about the middle run of adjacent values with one destination. */
static void partition_cases(SwitchTreePartition *part, const SdsSourceBranchTable *table,
                            const SwitchTreeSlice *slice, int shift)
{
  SdsSwitchCaseIterator neighbor;
  unsigned int first_value;
  unsigned int last_value;

  make_chunk_iterator(&part->run_last, table,
                      (slice->first.case_index + slice->last.case_index) >> 1);
  part->run_first = part->run_last;
  while (part->run_first.case_index > slice->first.case_index) {
    previous_chunk_iterator(&neighbor, &part->run_first);
    if (!consecutive_cases(&neighbor, &part->run_first, shift))
      break;
    part->run_first = neighbor;
  }
  while (part->run_last.case_index < slice->last.case_index) {
    next_chunk_iterator(&neighbor, &part->run_last);
    if (!consecutive_cases(&part->run_last, &neighbor, shift))
      break;
    part->run_last = neighbor;
  }

  part->has_below = part->run_first.case_index != slice->first.case_index;
  part->has_above = part->run_last.case_index != slice->last.case_index;
  if (part->has_below)
    previous_chunk_iterator(&part->below.last, &part->run_first);
  if (part->has_above)
    next_chunk_iterator(&part->above.first, &part->run_last);
  part->below.first = slice->first;
  part->above.last = slice->last;

  first_value = (unsigned int)switch_case_value(&part->run_first) >> shift;
  last_value = (unsigned int)switch_case_value(&part->run_last) >> shift;
  part->below.low_bound = slice->low_bound;
  part->below.high_bound = first_value ? first_value - 1 : 0;
  if (part->below.high_bound < slice->low_bound)
    part->below.high_bound = slice->low_bound;
  part->above.low_bound = last_value == (unsigned int)-1 ? last_value : last_value + 1;
  if (part->above.low_bound > slice->high_bound)
    part->above.low_bound = slice->high_bound;
  part->above.high_bound = slice->high_bound;
}

static unsigned int original_bound(unsigned int bound, int shift)
{
  return bound == (unsigned int)-1 ? bound : bound << shift;
}

static void format_bounds(char *text, const char *format,
                          const SwitchTreeSlice *slice, int shift)
{
  lib_sprintf(text, format, original_bound(slice->low_bound, shift),
              original_bound(slice->high_bound, shift));
}

static int format_case(char *text, const SdsSwitchCaseIterator *case_entry)
{
  int value = switch_case_value(case_entry);
  lib_sprintf(text, str_case_0x, value, value);
  return switch_case_target(case_entry)->emission_label;
}

static int format_case_run(char *text, const SwitchTreePartition *part)
{
  int first = switch_case_value(&part->run_first);
  int last = switch_case_value(&part->run_last);
  lib_sprintf(text, str_cases_0x_to_0x, first, first, last, last);
  return switch_case_target(&part->run_first)->emission_label;
}

static void emit_equal_jump(SdsTypeHeader *type, int label, const char *comment)
{
  int auxiliary;
  int type_class = backend_type_class(type);
  int branch_code = backend_lower_condition_selector(EXPR_EQUAL, type_class, &auxiliary);
  emit_jump_to_label(branch_code, label, comment);
}

static SdsExpression *range_test(SdsExpression *operand, int opcode,
                                 unsigned int bound, SdsTypeHeader *type)
{
  SdsExpression *constant = make_typed_constant(bound, type);
  return make_binary_node(opcode, operand, constant, int_type_header);
}

static void emit_tree_slice(const SdsSourceBranchTable *table, const SdsExpression *selector,
                            const SwitchTreeSlice *slice, int default_label, int shift);

static void emit_single_case(const SdsSourceBranchTable *table, const SdsExpression *selector,
                             const SwitchTreePartition *part, int default_label, int shift,
                             SdsExpression *test, SdsTypeHeader *selector_type)
{
  char comment[68];
  int label = format_case(comment, &part->run_first);
  unsigned int pivot = (unsigned int)switch_case_value(&part->run_first) >> shift;

  if (!part->has_below && !part->has_above) {
    test->opcode = EXPR_NOT_EQUAL;
    emit_conditional_branch(test, default_label, str_default);
    emit_jump_to_label(branch_always_code, label, comment);
  } else if (part->has_below && !part->has_above) {
    if (part->above.low_bound == part->above.high_bound && pivot == part->above.low_bound) {
      test->opcode = EXPR_EQUAL;
      emit_conditional_branch(test, label, comment);
    } else {
      test->opcode = EXPR_GREATER;
      emit_conditional_branch(test, default_label, str_default);
      emit_equal_jump(selector_type, label, comment);
    }
    emit_tree_slice(table, selector, &part->below, default_label, shift);
  } else if (!part->has_below) {
    if (part->below.low_bound == part->below.high_bound && pivot == part->below.low_bound) {
      test->opcode = EXPR_EQUAL;
      emit_conditional_branch(test, label, comment);
    } else {
      emit_conditional_branch(test, default_label, str_default);
      emit_equal_jump(selector_type, label, comment);
    }
    emit_tree_slice(table, selector, &part->above, default_label, shift);
  } else {
    int below_label = default_label;
    int above_done = 0;
    int branch_label;

    if (part->below.low_bound == part->below.high_bound) {
      branch_label = format_case(comment, &part->below.first);
    } else if (part->above.low_bound == part->above.high_bound) {
      test->opcode = EXPR_GREATER;
      branch_label = format_case(comment, &part->above.last);
      above_done = 1;
    } else {
      below_label = ccm_new_internal_name_id();
      branch_label = below_label;
      format_bounds(comment, str_0x_0x, &part->below, shift);
    }
    emit_conditional_branch(test, branch_label, comment);
    label = format_case(comment, &part->run_first);
    emit_equal_jump(selector_type, label, comment);
    if (!above_done)
      emit_tree_slice(table, selector, &part->above, default_label, shift);
    if (part->below.low_bound != part->below.high_bound) {
      if (!above_done)
        put_internal_label_line(below_label);
      emit_tree_slice(table, selector, &part->below, default_label, shift);
    }
  }
}

static void emit_case_range(const SdsSourceBranchTable *table, const SdsExpression *selector,
                            const SwitchTreeSlice *slice, const SwitchTreePartition *part,
                            int default_label, int shift, SdsExpression *test,
                            SdsTypeHeader *selector_type)
{
  char comment[68];
  int below_label = default_label;
  int above_label = default_label;
  int expand_below = part->has_below;
  int expand_above = part->has_above;
  int branch_directly_to_run = 0;
  int run_label;

  lib_strcpy(comment, str_default);
  if (expand_below) {
    if (part->below.low_bound == part->below.high_bound) {
      below_label = format_case(comment, &part->below.first);
      expand_below = 0;
    } else {
      below_label = ccm_new_internal_name_id();
      format_bounds(comment, str_0x_0x, &part->below, shift);
    }
  }
  /* These suppression checks use the table values against current bounds. */
  if ((unsigned int)switch_case_value(&part->run_first) != slice->low_bound)
    emit_conditional_branch(test, below_label, comment);

  test = range_test(backend_copy_expression_node(selector), EXPR_GREATER,
                    (unsigned int)switch_case_value(&part->run_last) >> shift, selector_type);
  lib_strcpy(comment, str_default);
  if (expand_above) {
    if (part->above.low_bound == part->above.high_bound) {
      above_label = format_case(comment, &part->above.last);
      expand_above = 0;
    } else if (expand_below) {
      above_label = ccm_new_internal_name_id();
      format_bounds(comment, str_0x_0x, &part->above, shift);
    } else {
      above_label = format_case_run(comment, part);
      branch_directly_to_run = 1;
      test->opcode = EXPR_LESS_EQUAL;
    }
  }
  if ((unsigned int)switch_case_value(&part->run_last) != slice->high_bound)
    emit_conditional_branch(test, above_label, comment);
  if (!branch_directly_to_run) {
    run_label = format_case_run(comment, part);
    emit_jump_to_label(branch_always_code, run_label, comment);
  }
  if (expand_below) {
    put_internal_label_line(below_label);
    emit_tree_slice(table, selector, &part->below, default_label, shift);
  }
  if (expand_above) {
    if (!branch_directly_to_run)
      put_internal_label_line(above_label);
    emit_tree_slice(table, selector, &part->above, default_label, shift);
  }
}

static void emit_tree_slice(const SdsSourceBranchTable *table, const SdsExpression *selector,
                            const SwitchTreeSlice *slice, int default_label, int shift)
{
  SwitchTreePartition part;
  SdsTypeHeader selector_type;
  SdsExpression *test;
  unsigned int first_value;
  unsigned int last_value;
  char comment[68];

  partition_cases(&part, table, slice, shift);
  first_value = (unsigned int)switch_case_value(&part.run_first) >> shift;
  last_value = (unsigned int)switch_case_value(&part.run_last) >> shift;
  if (first_value == slice->low_bound && last_value == slice->high_bound) {
    format_bounds(comment, str_case_0x, slice, shift);
    emit_jump_to_label(branch_always_code, switch_case_target(&part.run_first)->emission_label, comment);
    return;
  }
  test = backend_copy_expression_node(selector);
  selector_type = test->type_header;
  test = range_test(test, EXPR_LESS, first_value, &selector_type);
  if (part.run_first.case_index == part.run_last.case_index)
    emit_single_case(table, selector, &part, default_label, shift, test, &selector_type);
  else
    emit_case_range(table, selector, slice, &part, default_label, shift, test, &selector_type);
}

void emit_binary_tree(const SdsSourceBranchTable *table, const SdsExpression *selector,
                      SdsSwitchCaseIterator low, SdsSwitchCaseIterator high, int default_label,
                      unsigned int low_bound, unsigned int high_bound, int shift)
{
  SwitchTreeSlice slice = {low, high, low_bound, high_bound};
  emit_tree_slice(table, selector, &slice, default_label, shift);
}
