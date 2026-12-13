#include "compiler_abi.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "switch_strategy.h"

int copy_words8(unsigned int *, unsigned int *);
int backend_type_class(SdsTypeHeader *type_header);
SdsInstructionRule *switch_rules(int selector_class);
void codexp(SdsInstructionRule *, SdsTypeHeader *);
int select_section(int);
int put_stmt_label_line(unsigned int);
extern unsigned int register_masks[24];
extern int registers_taken;
int build_case_table(int, int);
int trailing_zeros(unsigned int);
int poll_break(void);
extern int poll_break_counter;
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_score_space_time_x[];
extern char str_smallest_best[];
extern char selected_switch_strategy_format[];
extern char str_forced_to[];
int report_error_with_text(char *Format, int);
extern char str_cannot_force_switch_to[];
extern char str_forced_back_to[];
extern char emit_switch_trace_end[];
void invalidate_dependency_mask(unsigned int invalidated_mask);
extern SdsSwitchStrategy switch_strategies[SWITCH_STRATEGY_COUNT];

static void score_switch_strategy(SdsSwitchStrategy *strategy, unsigned int strategy_index,
                                  int case_set, int switch_block)
{
  switch ( strategy_index )
  {
    case SWITCH_LINEARU:
      strategy->cost.linearu(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_DIRECT:
      strategy->cost.direct((unsigned int *)case_set, switch_block, &strategy->space, &strategy->time, (int)strategy->arguments);
      break;
    case SWITCH_LINEARS:
      strategy->cost.linears(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_BINARY:
      strategy->cost.binary(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_SEARCH_DIRECT:
      strategy->cost.search_direct((unsigned int *)case_set, switch_block, &strategy->space, &strategy->time, (int)strategy->arguments);
      break;
  }
}

static void emit_switch_strategy(SdsSwitchStrategy *strategy, unsigned int strategy_index,
                                 int case_set, int switch_block)
{
  switch ( strategy_index )
  {
    case SWITCH_LINEARU:
      strategy->emit.linearu(case_set, (unsigned int *)switch_block, (unsigned int *)strategy->arguments);
      break;
    case SWITCH_DIRECT:
      strategy->emit.direct((SdsSourceBranchTable *)case_set, (SdsSourceFlowBlock *)switch_block, (unsigned int *)strategy->arguments);
      break;
    case SWITCH_LINEARS:
    case SWITCH_BINARY:
      strategy->emit.with_result((SdsSourceBranchTable *)case_set, (SdsSourceFlowBlock *)switch_block, (unsigned int *)strategy->arguments);
      break;
    case SWITCH_SEARCH_DIRECT:
      strategy->emit.search_direct((unsigned int *)case_set, (unsigned int *)switch_block, (unsigned int *)strategy->arguments);
      break;
  }
}

void emit_switch(int case_set, int switch_block)
{
  SdsTypeHeader type_header;
  SdsSourceBranchTable *cases = (SdsSourceBranchTable *)case_set;
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)switch_block;
  SdsExpression *selector = block->branch_expression;
  unsigned int invalidated_mask;
  unsigned int smallest_index = 0;
  unsigned int fastest_index = 0;
  unsigned int best_score_index = 0;
  unsigned int selected_index;

  copy_words8((unsigned int *)&type_header, (unsigned int *)&selector->type_header);
  codexp(switch_rules(backend_type_class(&type_header)), &selector->type_header);
  SdsSymbol *selector_symbol = cases->selector_symbol;
  copy_words8((unsigned int *)&selector_symbol->type_header, (unsigned int *)&type_header);
  if ( compiler_options.emit_debug_info && !compiler_options.limit_debug_info )
  {
    select_section(0);
    selector_symbol = cases->selector_symbol;
    put_stmt_label_line(*nominal_record_label_slot(selector_symbol));
  }
  if ( compiler_options.skip_expression_codegen )
    return;

  selector = block->branch_expression;
  invalidated_mask = register_masks[selector->value_or_left];
  registers_taken |= invalidated_mask;
  build_case_table(switch_block, case_set);
  cases->case_alignment = trailing_zeros(cases->combined_case_bits);
  cases->sorted_case_alignment = trailing_zeros(cases->sorted_case_bits);
  cases->sorted_delta_alignment = trailing_zeros(cases->sorted_delta_bits);
  if ( ++poll_break_counter )
    poll_break();

  for ( unsigned int i = 0; i < SWITCH_STRATEGY_COUNT; ++i )
  {
    SdsSwitchStrategy *strategy = &switch_strategies[i];
    if ( ((cases->mode & 1) && !(strategy->flags & SWITCH_SUPPORTS_FREQUENCY_ORDER))
      || (compiler_options.disable_direct_switch_tables && (strategy->flags & SWITCH_USES_DIRECT_TABLE)) )
    {
      strategy->space = (unsigned int)-1;
      strategy->time = (unsigned int)-1;
    }
    else
    {
      score_switch_strategy(strategy, i, case_set, switch_block);
    }
    if ( strategy->space == (unsigned int)-1 || strategy->time == (unsigned int)-1 )
      strategy->score = (unsigned int)-1;
    else
      strategy->score = strategy->space * (strategy->time + 1);
    if ( compiler_options.report_switch_strategy_scores )
      lib_fprintf(asm_output, str_score_space_time_x, strategy->name, strategy->score,
                  strategy->space, strategy->time, (unsigned int)strategy->arguments[0],
                  (unsigned int)strategy->arguments[1]);
  }

  for ( unsigned int i = 0; i < SWITCH_STRATEGY_COUNT; ++i )
  {
    SdsSwitchStrategy *strategy = &switch_strategies[i];
    SdsSwitchStrategy *smallest = &switch_strategies[smallest_index];
    SdsSwitchStrategy *fastest = &switch_strategies[fastest_index];
    SdsSwitchStrategy *best = &switch_strategies[best_score_index];
    strategy->arguments[4] = 0;
    if ( strategy->space < smallest->space
      || (strategy->space == smallest->space && strategy->time < smallest->time) )
      smallest_index = i;
    if ( strategy->time < fastest->time
      || (strategy->time == fastest->time && strategy->space < fastest->space) )
      fastest_index = i;
    if ( strategy->score < best->score
      || (strategy->score == best->score && strategy->space < best->space) )
      best_score_index = i;
  }

  if ( compiler_options.report_switch_strategy_scores )
    lib_fprintf(asm_output, str_smallest_best, switch_strategies[smallest_index].name,
                switch_strategies[best_score_index].name);
  selected_index = compiler_options.code_size_preference ? smallest_index : best_score_index;
  if ( compiler_options.report_switch_strategy_scores )
    lib_fprintf(asm_output, selected_switch_strategy_format, switch_strategies[selected_index].name);
  if ( cases->forced_strategy )
  {
    unsigned int automatic_index = selected_index;
    selected_index = cases->forced_strategy - 1;
    if ( compiler_options.report_switch_strategy_scores )
      lib_fprintf(asm_output, str_forced_to, switch_strategies[selected_index].name);
    if ( switch_strategies[selected_index].score == (unsigned int)-1 )
    {
      report_error_with_text(str_cannot_force_switch_to, (int)switch_strategies[selected_index].name);
      selected_index = automatic_index;
      if ( compiler_options.report_switch_strategy_scores )
        lib_fprintf(asm_output, str_forced_back_to, switch_strategies[selected_index].name);
    }
  }
  if ( compiler_options.report_switch_strategy_scores )
    lib_fprintf(asm_output, emit_switch_trace_end);
  emit_switch_strategy(&switch_strategies[selected_index], selected_index, case_set, switch_block);
  registers_taken &= ~invalidated_mask;
  invalidate_dependency_mask(invalidated_mask);
}
