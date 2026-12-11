/* 004784a2 emit_switch (READ: genblk branch kind 5 (switch)) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "switch_strategy.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl switch_rules(int selector_class) __asm__("FUN_00470535");
extern void __cdecl codexp(SdsRuleCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00421c63");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl put_stmt_label_line(unsigned int) __asm__("FUN_00454ce9");
extern char opt_32 __asm__("DAT_004be672");
extern char opt_34 __asm__("DAT_004be674");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl build_case_table(int, int) __asm__("FUN_004789c9");
extern int __cdecl trailing_zeros(unsigned int) __asm__("FUN_00478e1b");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern char opt_39 __asm__("DAT_004be679");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_score_space_time_x[] __asm__("s_;%s:_score_%u_space_%u_time_%u_x_004ae370");
extern char opt_3a __asm__("DAT_004be67a");
extern char str_smallest_best[] __asm__("s_;smallest:_%s_;best:_%s_004ae3a8");
extern char opt_25 __asm__("DAT_004be665");
extern char ccm1q_ref_004ae3c4[] __asm__("DAT_004ae3c4");
extern char str_forced_to[] __asm__("s_;_forced_to_%s!!_004ae3cc");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_cannot_force_switch_to[] __asm__("s_cannot_force_switch_to_'%s'_004ae3e0");
extern char str_forced_back_to[] __asm__("s_;_forced_back_to_%s!!!_004ae3fc");
extern char ccm1q_ref_004ae414[] __asm__("DAT_004ae414");
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask) __asm__("FUN_00483d69");
extern char opt_1c __asm__("DAT_004be65c");
extern SdsSwitchStrategy switch_strategies[SWITCH_STRATEGY_COUNT] __asm__("PTR_s_linearu_004ae1e8");

static void score_switch_strategy(SdsSwitchStrategy *strategy, unsigned int strategy_index,
                                  int case_set, int switch_block)
{
  switch ( strategy_index )
  {
    case SWITCH_LINEARU:
      strategy->cost.linearu(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_DIRECT:
      strategy->cost.direct((_DWORD *)case_set, switch_block, &strategy->space, &strategy->time, (int)strategy->arguments);
      break;
    case SWITCH_LINEARS:
      strategy->cost.linears(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_BINARY:
      strategy->cost.binary(case_set, switch_block, &strategy->space, &strategy->time, strategy->arguments);
      break;
    case SWITCH_SEARCH_DIRECT:
      strategy->cost.search_direct((_DWORD *)case_set, switch_block, &strategy->space, &strategy->time, (int)strategy->arguments);
      break;
  }
}

static void emit_switch_strategy(SdsSwitchStrategy *strategy, unsigned int strategy_index,
                                 int case_set, int switch_block)
{
  switch ( strategy_index )
  {
    case SWITCH_LINEARU:
      strategy->emit.linearu(case_set, (_DWORD *)switch_block, (_DWORD *)strategy->arguments);
      break;
    case SWITCH_DIRECT:
      strategy->emit.direct(case_set, switch_block, (_DWORD *)strategy->arguments);
      break;
    case SWITCH_LINEARS:
    case SWITCH_BINARY:
      strategy->emit.with_result(case_set, (_DWORD *)switch_block, (_DWORD *)strategy->arguments);
      break;
    case SWITCH_SEARCH_DIRECT:
      strategy->emit.search_direct((_DWORD *)case_set, (_DWORD *)switch_block, (_DWORD *)strategy->arguments);
      break;
  }
}

void __cdecl emit_switch(int case_set, int switch_block) __asm__("FUN_004784a2");

void __cdecl emit_switch(int case_set, int switch_block)
{
  SdsTypeHeaderCandidate type_header;
  SdsNodeCandidate *selector = *(SdsNodeCandidate **)(switch_block + 48);
  unsigned int invalidated_mask;
  unsigned int smallest_index = 0;
  unsigned int fastest_index = 0;
  unsigned int best_score_index = 0;
  unsigned int selected_index;

  copy_words8((_DWORD *)&type_header, (_DWORD *)&selector->type_header);
  codexp(switch_rules(backend_type_class(&type_header)), &selector->type_header);
  SdsNominalRecordCandidate *selector_symbol = *(SdsNominalRecordCandidate **)case_set;
  copy_words8((_DWORD *)&selector_symbol->type_header_18, (_DWORD *)&type_header);
  if ( opt_32 && !opt_34 )
  {
    select_section(0);
    selector_symbol = *(SdsNominalRecordCandidate **)case_set;
    put_stmt_label_line(*nominal_record_label_slot(selector_symbol));
  }
  if ( opt_1c )
    return;

  selector = *(SdsNodeCandidate **)(switch_block + 48);
  invalidated_mask = register_masks[selector->value_or_left_1c];
  registers_taken |= invalidated_mask;
  build_case_table(switch_block, case_set);
  *(_BYTE *)(case_set + 40) = trailing_zeros(*(_DWORD *)(case_set + 32));
  *(_BYTE *)(case_set + 80) = trailing_zeros(*(_DWORD *)(case_set + 72));
  *(_BYTE *)(case_set + 81) = trailing_zeros(*(_DWORD *)(case_set + 76));
  if ( ++poll_break_counter )
    poll_break();

  for ( unsigned int i = 0; i < SWITCH_STRATEGY_COUNT; ++i )
  {
    SdsSwitchStrategy *strategy = &switch_strategies[i];
    if ( ((*(_BYTE *)(case_set + 84) & 1) && !(strategy->flags & SWITCH_SUPPORTS_FREQUENCY_ORDER))
      || (opt_39 && (strategy->flags & SWITCH_DISABLED_BY_OPT_39)) )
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
    if ( opt_3a )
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

  if ( opt_3a )
    lib_fprintf(asm_output, str_smallest_best, switch_strategies[smallest_index].name,
                switch_strategies[best_score_index].name);
  selected_index = opt_25 ? smallest_index : best_score_index;
  if ( opt_3a )
    lib_fprintf(asm_output, ccm1q_ref_004ae3c4, switch_strategies[selected_index].name);
  if ( *(_BYTE *)(case_set + 85) )
  {
    unsigned int automatic_index = selected_index;
    selected_index = *(char *)(case_set + 85) - 1;
    if ( opt_3a )
      lib_fprintf(asm_output, str_forced_to, switch_strategies[selected_index].name);
    if ( switch_strategies[selected_index].score == (unsigned int)-1 )
    {
      report_error_with_text(str_cannot_force_switch_to, (int)switch_strategies[selected_index].name);
      selected_index = automatic_index;
      if ( opt_3a )
        lib_fprintf(asm_output, str_forced_back_to, switch_strategies[selected_index].name);
    }
  }
  if ( opt_3a )
    lib_fprintf(asm_output, ccm1q_ref_004ae414);
  emit_switch_strategy(&switch_strategies[selected_index], selected_index, case_set, switch_block);
  registers_taken &= ~invalidated_mask;
  invalidate_dependency_mask(invalidated_mask);
}
