#include "compiler_abi.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "switch_strategy.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl switch_rules(int selector_class);
extern void __cdecl codexp(SdsInstructionRule *, SdsTypeHeader *);
extern int __cdecl select_section(int);
extern int __cdecl put_stmt_label_line(unsigned int);
extern unsigned int register_masks[24];
extern int registers_taken;
extern int __cdecl build_case_table(int, int);
extern int __cdecl trailing_zeros(unsigned int);
extern int poll_break();
extern int poll_break_counter;
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_score_space_time_x[];
extern char str_smallest_best[];
extern char ccm1q_ref_text_s_9[];
extern char str_forced_to[];
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_cannot_force_switch_to[];
extern char str_forced_back_to[];
extern char emit_switch_trace_end[];
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask);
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
      strategy->emit.direct(case_set, switch_block, (unsigned int *)strategy->arguments);
      break;
    case SWITCH_LINEARS:
    case SWITCH_BINARY:
      strategy->emit.with_result(case_set, (unsigned int *)switch_block, (unsigned int *)strategy->arguments);
      break;
    case SWITCH_SEARCH_DIRECT:
      strategy->emit.search_direct((unsigned int *)case_set, (unsigned int *)switch_block, (unsigned int *)strategy->arguments);
      break;
  }
}

void __cdecl emit_switch(int case_set, int switch_block);

void __cdecl emit_switch(int case_set, int switch_block)
{
  SdsTypeHeader type_header;
  SdsExpression *selector = *(SdsExpression **)(switch_block + 48);
  unsigned int invalidated_mask;
  unsigned int smallest_index = 0;
  unsigned int fastest_index = 0;
  unsigned int best_score_index = 0;
  unsigned int selected_index;

  copy_words8((unsigned int *)&type_header, (unsigned int *)&selector->type_header);
  codexp(switch_rules(backend_type_class(&type_header)), &selector->type_header);
  SdsSymbol *selector_symbol = *(SdsSymbol **)case_set;
  copy_words8((unsigned int *)&selector_symbol->type_header, (unsigned int *)&type_header);
  if ( compiler_options.emit_debug_info && !compiler_options.limit_debug_info )
  {
    select_section(0);
    selector_symbol = *(SdsSymbol **)case_set;
    put_stmt_label_line(*nominal_record_label_slot(selector_symbol));
  }
  if ( compiler_options.skip_expression_codegen )
    return;

  selector = *(SdsExpression **)(switch_block + 48);
  invalidated_mask = register_masks[selector->value_or_left];
  registers_taken |= invalidated_mask;
  build_case_table(switch_block, case_set);
  *(unsigned char *)(case_set + 40) = trailing_zeros(*(unsigned int *)(case_set + 32));
  *(unsigned char *)(case_set + 80) = trailing_zeros(*(unsigned int *)(case_set + 72));
  *(unsigned char *)(case_set + 81) = trailing_zeros(*(unsigned int *)(case_set + 76));
  if ( ++poll_break_counter )
    poll_break();

  for ( unsigned int i = 0; i < SWITCH_STRATEGY_COUNT; ++i )
  {
    SdsSwitchStrategy *strategy = &switch_strategies[i];
    if ( ((*(unsigned char *)(case_set + 84) & 1) && !(strategy->flags & SWITCH_SUPPORTS_FREQUENCY_ORDER))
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
    lib_fprintf(asm_output, ccm1q_ref_text_s_9, switch_strategies[selected_index].name);
  if ( *(unsigned char *)(case_set + 85) )
  {
    unsigned int automatic_index = selected_index;
    selected_index = *(char *)(case_set + 85) - 1;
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
