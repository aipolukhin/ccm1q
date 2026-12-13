#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_alloc_locvar[];
extern int __cdecl record_allocation(int, char, int);
extern int __cdecl test_and_mark_binding(int);
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern int __cdecl cost_threshold(int signed_kind, int signed_marker);
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding);
int __cdecl alloc_locvar(SdsSourceBinding *binding, SdsSourceVariableAnalysis *source_variable, signed char *already_placed);

int __cdecl alloc_locvar(
        SdsSourceBinding *binding,
        SdsSourceVariableAnalysis *source_variable,
        signed char *already_placed)
{
  if ( source_variable->storage_class == 97 )
  {
    if ( compiler_options.allocate_registers_by_frequency )
      ccm_template_error(str_alloc_locvar);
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
  else if ( ccm_source_lookup(source_variable, 0, 1)
         && ((source_variable->flags & 0x400800) != 0
          || compiler_options.allocate_registers_by_cost && cost_threshold(binding->cost_kind, *already_placed) < binding->weighted_score)
         && alloc_register_binding(source_variable, binding) )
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
    if ( *already_placed )
      binding->binding_flags |= 0x80u;
    return test_and_mark_binding((int)binding);
  }
}
