#include "compiler_abi.h"
#include "options_file.h"
extern long __cdecl phase_begin(const char *format, const char *name);
extern char str_finding_block_predecessors[];
extern char str_empty_predecessors;
extern unsigned int *__cdecl find_block_predecessors(unsigned int *);
extern int phase_end(void);
extern char str_finding_depth_first_ordering[];
extern char str_empty_depth_first;
extern unsigned int *__cdecl find_dfst(unsigned int *);
extern char str_live_variable_analysis_and_dead_c[];
extern char str_empty_live_variables;
extern unsigned int __cdecl lv_local_sets(SdsSourceFlowBlock *first_block);
extern int __cdecl lv_propagate(SdsSourceFlowBlock *first_block);
extern int lib_printf(const char *const Format, ...);
extern char lv_iteration_mark[];
extern int __cdecl deadcode_removal(unsigned int *, unsigned int *);
extern int __cdecl fold_expressions_all(int *, int, unsigned int *);
extern int __cdecl scrub_expressions(SdsBasicBlock *first_block);
extern char percent_s_format[];
extern char no_deadcode_mark[];
extern char deadcode_mark[];
extern int __cdecl fold_expressions(int *, int, unsigned int *, int);
extern int __cdecl fold_branches(unsigned int *, int, int);
extern unsigned int __cdecl dump_blocks(void *);
extern char str_reaching_definitions_analysis[];
extern char str_empty_reaching_definitions;
extern unsigned int __cdecl rd_local_sets(SdsSourceFlowBlock *first_block);
extern unsigned int __cdecl rd_propagate(SdsSourceFlowBlock *first_block);
extern char str_finding_dominators[];
extern char str_empty_dominators;
extern int __cdecl find_dominators(unsigned int *);
extern SdsSourceFlowBlock *__cdecl order_dominator_tree(int);
extern char str_finding_loops[];
extern char str_empty_loops;
extern unsigned int *__cdecl find_loops(unsigned int *);
extern unsigned int __cdecl dump_block_predecessors(void *);
extern void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlock *);
extern char str_finding_loop_invariants[];
extern char str_empty_loop_invariants;
extern int __cdecl find_loop_invariants(int);
extern char str_assigning_indexed_action_indexes[];
extern char str_empty_indexed_actions;
extern int __cdecl assign_indexed_action_indexes(void *first_block);
extern int dump_definition_records(void);
extern int __cdecl dump_variant_frequencies(const SdsSourceFlowBlock *);
extern char str_finding_variant_lifetimes[];
extern char str_empty_variant_lifetimes;
extern void __cdecl find_vars(SdsSourceFlowBlock *first_block);
extern int __cdecl dump_variant_lifetimes(const SdsSourceFlowBlock *);
extern char str_finding_invariant_lifetimes[];
extern char str_empty_invariant_lifetimes;
extern void __cdecl find_inv_lives(SdsSourceFlowBlock *first_block);
extern int __cdecl dump_invariant_frequencies(const SdsSourceFlowBlock *);
extern int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlock *);
extern int dump_invariant_load_points();
int __cdecl analyze_flow(void *first_block);

int __cdecl analyze_flow(void *first_block)
{
  int late_branches_folded;
  int return_value;
  int expressions_changed;
  int nothing_changed;
  int liveness_valid;
  int branch_fold_needed;
  int lv_iterations;
  int any_branch_fold_needed;
  int code_changed;
  int flow_touched;
  int flow_changed;

  do
  {
    flow_touched = 0;
    do
    {
      flow_changed = 0;
      if ( compiler_options.report_phase_timing )
        phase_begin(str_finding_block_predecessors, (const char *)&str_empty_predecessors);
      find_block_predecessors(first_block);
      if ( compiler_options.report_phase_timing )
        phase_end();
      if ( compiler_options.report_phase_timing )
        phase_begin(str_finding_depth_first_ordering, (const char *)&str_empty_depth_first);
      find_dfst(first_block);
      if ( compiler_options.report_phase_timing )
        phase_end();
      if ( compiler_options.report_phase_timing )
        phase_begin(str_live_variable_analysis_and_dead_c, (const char *)&str_empty_live_variables);
      lv_local_sets((SdsSourceFlowBlock *)first_block);
      liveness_valid = 1;
      lv_iterations = 0;
      branch_fold_needed = 0;
      any_branch_fold_needed = 0;
      do
      {
        lv_propagate((SdsSourceFlowBlock *)first_block);
        nothing_changed = 1;
        if ( compiler_options.report_phase_timing )
          lib_printf(lv_iteration_mark);
        ++lv_iterations;
        if ( compiler_options.remove_dead_code_during_flow_analysis )
        {
          code_changed = deadcode_removal(first_block, &branch_fold_needed);
          if ( !code_changed )
          {
            code_changed = fold_expressions_all((int *)first_block, 0, &branch_fold_needed);
            if ( !code_changed )
              code_changed = scrub_expressions(first_block);
          }
          any_branch_fold_needed |= branch_fold_needed;
        }
        else
        {
          code_changed = 0;
          any_branch_fold_needed = 0;
          code_changed = deadcode_removal(first_block, &branch_fold_needed);
          if ( code_changed )
            nothing_changed = 0;
          if ( compiler_options.report_phase_timing )
            lib_printf(percent_s_format, &no_deadcode_mark[(deadcode_mark - no_deadcode_mark) & ((nothing_changed != 0) - 1)]);
          any_branch_fold_needed |= branch_fold_needed;
          do
          {
            expressions_changed = fold_expressions((int *)first_block, 0, &branch_fold_needed, nothing_changed);
            if ( expressions_changed )
              nothing_changed = 0;
            if ( nothing_changed )
            {
              expressions_changed = scrub_expressions(first_block);
              if ( expressions_changed )
                nothing_changed = 0;
            }
            any_branch_fold_needed |= branch_fold_needed;
            if ( branch_fold_needed )
            {
              flow_touched = 1;
              if ( fold_branches(first_block, 1, 0) )
              {
                flow_changed = 1;
                liveness_valid = 0;
              }
              nothing_changed = 0;
            }
            code_changed |= expressions_changed;
          }
          while ( liveness_valid && expressions_changed );
        }
        if ( any_branch_fold_needed )
        {
          if ( fold_branches(first_block, 1, 0) )
          {
            flow_changed = 1;
            liveness_valid = 0;
          }
          flow_touched = 1;
        }
      }
      while ( liveness_valid && (!nothing_changed || code_changed) );
      if ( compiler_options.report_phase_timing )
        phase_end();
      if ( any_branch_fold_needed )
      {
        late_branches_folded = fold_branches(first_block, 1, 0);
        flow_changed |= late_branches_folded;
        flow_touched = 1;
      }
    }
    while ( !liveness_valid || flow_changed );
  }
  while ( flow_touched && fold_branches(first_block, 1, 1) );
  if ( compiler_options.dump_function_passes )
    dump_blocks(first_block);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_reaching_definitions_analysis, (const char *)&str_empty_reaching_definitions);
  rd_local_sets((SdsSourceFlowBlock *)first_block);
  rd_propagate((SdsSourceFlowBlock *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_dominators, (const char *)&str_empty_dominators);
  find_dominators(first_block);
  order_dominator_tree((int)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_loops, (const char *)&str_empty_loops);
  find_loops(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
  {
    dump_block_predecessors(first_block);
    dump_dominators_and_loops((const SdsSourceFlowBlock *)first_block);
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_loop_invariants, (const char *)&str_empty_loop_invariants);
  find_loop_invariants((int)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.report_phase_timing )
    phase_begin(str_assigning_indexed_action_indexes, (const char *)&str_empty_indexed_actions);
  assign_indexed_action_indexes(first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
  {
    dump_definition_records();
    dump_variant_frequencies((const SdsSourceFlowBlock *)first_block);
  }
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_variant_lifetimes, (const char *)&str_empty_variant_lifetimes);
  find_vars((SdsSourceFlowBlock *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  if ( compiler_options.dump_function_passes )
    dump_variant_lifetimes((const SdsSourceFlowBlock *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_begin(str_finding_invariant_lifetimes, (const char *)&str_empty_invariant_lifetimes);
  find_inv_lives((SdsSourceFlowBlock *)first_block);
  if ( compiler_options.report_phase_timing )
    phase_end();
  return_value = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
  {
    dump_invariant_frequencies((const SdsSourceFlowBlock *)first_block);
    dump_invariant_lifetimes((const SdsSourceFlowBlock *)first_block);
    return dump_invariant_load_points();
  }
  return return_value;
}
