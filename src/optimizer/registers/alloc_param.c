#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_alloc_param[];
extern int __cdecl record_allocation(int, char, int);
extern int __cdecl test_and_mark_binding(int);
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern int __cdecl cost_threshold(int signed_kind, int signed_marker);
extern char has_inline_asm;
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding);
int __cdecl alloc_param(SdsSourceBinding *binding, SdsSourceVariableAnalysis *source_variable, signed char *already_placed);

int __cdecl alloc_param(
        SdsSourceBinding *binding,
        SdsSourceVariableAnalysis *source_variable,
        signed char *already_placed)
{
  struct SdsSourceBinding *alias;
  bool first_bit;
  int weighted_score;
  char decided;

  if ( source_variable->storage_class == 97 )
  {
    if ( compiler_options.allocate_registers_by_frequency )
      ccm_template_error(str_alloc_param);
    record_allocation((int)binding, 97, source_variable->storage_value);
    if ( *already_placed )
    {
      return 1;
    }
    else
    {
      *already_placed = 1;
      return 0;
    }
  }
  else
  {
    if ( !ccm_source_lookup(source_variable, 0, 0) )
      return test_and_mark_binding((int)binding);
    decided = 0;
    if ( (source_variable->flags & 0x800) != 0 && (has_inline_asm || binding->occurrence_count) )
    {
      decided = 1;
    }
    else if ( compiler_options.allocate_registers_by_cost )
    {
      if ( (binding->binding_flags & 0x20) != 0 )
      {
        first_bit = 0;
        for ( alias = binding->alias_next_candidate; !first_bit && alias; alias = alias->alias_next_candidate )
        {
          if ( (alias->binding_flags & 0x81) == 0 )
            first_bit = bv_test(&alias->statement_index_bitmap->next, 0);
        }
      }
      else
      {
        first_bit = bv_test(&binding->statement_index_bitmap->next, 0);
      }
      weighted_score = binding->weighted_score;
      if ( !first_bit && cost_threshold(binding->cost_kind & 7 | 8, *already_placed) < weighted_score
        || cost_threshold(binding->cost_kind, *already_placed) < weighted_score )
      {
        decided = 1;
      }
    }
    if ( decided && alloc_register_binding(source_variable, binding) )
    {
      if ( *already_placed )
      {
        return 1;
      }
      else
      {
        *already_placed = 1;
        return 0;
      }
    }
    else
    {
      return test_and_mark_binding((int)binding);
    }
  }
}
