#include "compiler_abi.h"
#include "options_file.h"
extern int invariant_analysis_first_block;
extern char has_inline_asm;
extern void __cdecl invariants_over_loops(int);
extern int ccm1q_ref_loop_roots;
extern int lib_printf(const char *const Format, ...);
extern char str_loop_invariants[];
extern unsigned int __cdecl dump_block_predecessors(int);
extern void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlock *);
extern unsigned int __cdecl dump_blocks(int);
int __cdecl find_loop_invariants(int first_block);

int __cdecl find_loop_invariants(int first_block)
{
  int result;

  invariant_analysis_first_block = first_block;
  result = has_inline_asm;
  if ( !has_inline_asm )
  {
    result = compiler_options.analyze_loop_invariants;
    if ( compiler_options.analyze_loop_invariants )
    {
      invariants_over_loops(ccm1q_ref_loop_roots);
      result = compiler_options.dump_function_passes;
      if ( compiler_options.dump_function_passes )
      {
        lib_printf(str_loop_invariants);
        dump_block_predecessors(invariant_analysis_first_block);
        dump_dominators_and_loops((const SdsSourceFlowBlock *)invariant_analysis_first_block);
        return dump_blocks(invariant_analysis_first_block);
      }
    }
  }
  return result;
}
