/* 004502b0 analyze_flow (READ: the driver of the phases Finding Block Predecessors, Depth-first Ordering, Live Variable Analysis and Dead Code, Reaching Definitions, Dominators, Loops, Loop Invariants, indexed action indexes, Variant and Invariant Lifetimes (its phase_begin strings)) */
#include "ccm1q_raw.h"
extern long __cdecl phase_begin(const char *format, const char *name) __asm__("FUN_0041bb78");
extern char str_finding_block_predecessors[] __asm__("s_Finding_Block_Predecessors_004a7750");
extern _UNKNOWN str_empty_predecessors __asm__("DAT_004a774c");
extern char opt_65_phase_timing __asm__("DAT_004be6a5");
extern _DWORD *__cdecl find_block_predecessors(_DWORD *) __asm__("FUN_0046a215");
extern int phase_end(void) __asm__("FUN_0041bbae");
extern char str_finding_depth_first_ordering[] __asm__("s_Finding_Depth-first_Ordering_004a7774");
extern _UNKNOWN str_empty_depth_first __asm__("DAT_004a7770");
extern _DWORD *__cdecl find_dfst(_DWORD *a1) __asm__("FUN_00439650");
extern char str_live_variable_analysis_and_dead_c[] __asm__("s_Live_Variable_Analysis_and_Dead_C_004a7798");
extern _UNKNOWN str_empty_live_variables __asm__("DAT_004a7794");
extern unsigned int __cdecl lv_local_sets(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00456c20");
extern int __cdecl lv_propagate(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0045750a");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char lv_iteration_mark[] __asm__("DAT_004a77c8");
extern int __cdecl deadcode_removal(_DWORD *a1, _DWORD *a2) __asm__("FUN_00433cb0");
extern int __cdecl fold_expressions_all(int *a1, int a2, _DWORD *a3) __asm__("FUN_004431d0");
extern int __cdecl scrub_expressions(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00468dff");
extern char percent_s_format[] __asm__("DAT_004a77d4");
extern char no_deadcode_mark[] __asm__("DAT_004a77cc");
extern char deadcode_mark[] __asm__("DAT_004a77d0");
extern int __cdecl fold_expressions(int *a1, int a2, _DWORD *a3, int a4) __asm__("FUN_004431f6");
extern int __cdecl fold_branches(_DWORD *a1, int a2, int a3) __asm__("FUN_00441788");
extern char opt_59 __asm__("DAT_004be699");
extern _DWORD __cdecl dump_blocks(void *) __asm__("FUN_004720d0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern char str_reaching_definitions_analysis[] __asm__("s_Reaching_Definitions_Analysis_004a77dc");
extern _UNKNOWN str_empty_reaching_definitions __asm__("DAT_004a77d8");
extern unsigned int __cdecl rd_local_sets(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0046cfa0");
extern unsigned int __cdecl rd_propagate(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0046d641");
extern char str_finding_dominators[] __asm__("s_Finding_Dominators_004a7800");
extern _UNKNOWN str_empty_dominators __asm__("DAT_004a77fc");
extern int __cdecl find_dominators(_DWORD *a1) __asm__("FUN_0043a1c0");
extern SdsSourceFlowBlockCandidate *__cdecl order_dominator_tree(int a1) __asm__("FUN_0043a43f");
extern char str_finding_loops[] __asm__("s_Finding_Loops_004a781c");
extern _UNKNOWN str_empty_loops __asm__("DAT_004a7818");
extern _DWORD *__cdecl find_loops(_DWORD *) __asm__("FUN_00453610");
extern _DWORD __cdecl dump_block_predecessors(void *) __asm__("FUN_00474749");
extern void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlockCandidate *) __asm__("FUN_004743c6");
extern char str_finding_loop_invariants[] __asm__("s_Finding_Loop_Invariants_004a7830");
extern _UNKNOWN str_empty_loop_invariants __asm__("DAT_004a782c");
extern int __cdecl find_loop_invariants(int) __asm__("FUN_00455890");
extern char str_assigning_indexed_action_indexes[] __asm__("s_Assigning_indexed_action_indexes_004a7850");
extern _UNKNOWN str_empty_indexed_actions __asm__("DAT_004a784c");
extern int __cdecl assign_indexed_action_indexes(void *first_block) __asm__("FUN_00449a51");
extern int dump_definition_records(void) __asm__("FUN_00473476");
extern int __cdecl dump_variant_frequencies(const SdsSourceFlowBlockCandidate *) __asm__("FUN_0047357d");
extern char str_finding_variant_lifetimes[] __asm__("s_Finding_Variant_Lifetimes_004a7878");
extern _UNKNOWN str_empty_variant_lifetimes __asm__("DAT_004a7874");
extern void __cdecl find_vars(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00450f00");
extern int __cdecl dump_variant_lifetimes(const SdsSourceFlowBlockCandidate *) __asm__("FUN_00473da9");
extern char str_finding_invariant_lifetimes[] __asm__("s_Finding_Invariant_Lifetimes_004a7898");
extern _UNKNOWN str_empty_invariant_lifetimes __asm__("DAT_004a7894");
extern void __cdecl find_inv_lives(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_004508b0");
extern int __cdecl dump_invariant_frequencies(const SdsSourceFlowBlockCandidate *) __asm__("FUN_00473ada");
extern int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlockCandidate *) __asm__("FUN_0047405b");
extern int dump_invariant_load_points() __asm__("FUN_004742cc");
int __cdecl analyze_flow(void *first_block) __asm__("FUN_004502b0");

int __cdecl analyze_flow(void *first_block)
{
  int late_branches_folded; // eax
  int return_value; // eax
  int expressions_changed; // [esp+Ch] [ebp-24h]
  int nothing_changed; // [esp+10h] [ebp-20h]
  int liveness_valid; // [esp+14h] [ebp-1Ch]
  int branch_fold_needed; // [esp+18h] [ebp-18h] BYREF
  int lv_iterations; // [esp+1Ch] [ebp-14h]
  int any_branch_fold_needed; // [esp+20h] [ebp-10h]
  int code_changed; // [esp+24h] [ebp-Ch]
  int flow_touched; // [esp+28h] [ebp-8h]
  int flow_changed; // [esp+2Ch] [ebp-4h]

  do
  {
    flow_touched = 0;
    do
    {
      flow_changed = 0;
      if ( opt_65_phase_timing )
        phase_begin(str_finding_block_predecessors, (const char *)&str_empty_predecessors);
      find_block_predecessors(first_block);
      if ( opt_65_phase_timing )
        phase_end();
      if ( opt_65_phase_timing )
        phase_begin(str_finding_depth_first_ordering, (const char *)&str_empty_depth_first);
      find_dfst(first_block);
      if ( opt_65_phase_timing )
        phase_end();
      if ( opt_65_phase_timing )
        phase_begin(str_live_variable_analysis_and_dead_c, (const char *)&str_empty_live_variables);
      lv_local_sets((SdsSourceFlowBlockCandidate *)first_block);
      liveness_valid = 1;
      lv_iterations = 0;
      branch_fold_needed = 0;
      any_branch_fold_needed = 0;
      do
      {
        lv_propagate((SdsSourceFlowBlockCandidate *)first_block);
        nothing_changed = 1;
        if ( opt_65_phase_timing )
          lib_printf(lv_iteration_mark);
        ++lv_iterations;
        if ( opt_59 )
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
          if ( opt_65_phase_timing )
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
      if ( opt_65_phase_timing )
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
  if ( opt_5b_function_dump )
    dump_blocks(first_block);
  if ( opt_65_phase_timing )
    phase_begin(str_reaching_definitions_analysis, (const char *)&str_empty_reaching_definitions);
  rd_local_sets((SdsSourceFlowBlockCandidate *)first_block);
  rd_propagate((SdsSourceFlowBlockCandidate *)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_65_phase_timing )
    phase_begin(str_finding_dominators, (const char *)&str_empty_dominators);
  find_dominators(first_block);
  order_dominator_tree((int)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_65_phase_timing )
    phase_begin(str_finding_loops, (const char *)&str_empty_loops);
  find_loops(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
  {
    dump_block_predecessors(first_block);
    dump_dominators_and_loops((const SdsSourceFlowBlockCandidate *)first_block);
  }
  if ( opt_65_phase_timing )
    phase_begin(str_finding_loop_invariants, (const char *)&str_empty_loop_invariants);
  find_loop_invariants((int)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_65_phase_timing )
    phase_begin(str_assigning_indexed_action_indexes, (const char *)&str_empty_indexed_actions);
  assign_indexed_action_indexes(first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
  {
    dump_definition_records();
    dump_variant_frequencies((const SdsSourceFlowBlockCandidate *)first_block);
  }
  if ( opt_65_phase_timing )
    phase_begin(str_finding_variant_lifetimes, (const char *)&str_empty_variant_lifetimes);
  find_vars((SdsSourceFlowBlockCandidate *)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  if ( opt_5b_function_dump )
    dump_variant_lifetimes((const SdsSourceFlowBlockCandidate *)first_block);
  if ( opt_65_phase_timing )
    phase_begin(str_finding_invariant_lifetimes, (const char *)&str_empty_invariant_lifetimes);
  find_inv_lives((SdsSourceFlowBlockCandidate *)first_block);
  if ( opt_65_phase_timing )
    phase_end();
  return_value = opt_5b_function_dump;
  if ( opt_5b_function_dump )
  {
    dump_invariant_frequencies((const SdsSourceFlowBlockCandidate *)first_block);
    dump_invariant_lifetimes((const SdsSourceFlowBlockCandidate *)first_block);
    return dump_invariant_load_points();
  }
  return return_value;
}
