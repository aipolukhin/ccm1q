/* Inverse of implicit_function_derivations (004395d0), from its code: with the cache
   (implicit_derivations_cache) set and stack_top_mode 0 the cached table; else a table of
   one entry (allocate_derivation_table 1) whose words are 2 (a function) and the start
   symbol begin_parameter_scope(0) makes, the cache set to it when stack_top_mode is then 0.
   So the trace (stack_top_mode's records, the allocation, begin_parameter_scope's), the
   cache before and after and the value are a member when that code gives them
   (inv_implicit_function_derivations_member: 1, or 0); the start symbol's own effects are
   begin_parameter_scope's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_implicit_function_derivations_member(unsigned int cache_before, unsigned int cache_after, const unsigned int *value, const InvDriverCall *calls, int count)
{
  int k = 0;
  if ( cache_before )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_STACK_TOP_MODE )
      return 0;
    if ( !calls[k++].value )   /* (the cached table) */
      return k == count && (unsigned int)value == cache_before && cache_after == cache_before;
  }
  if ( k + 2 >= count || calls[k].kind != INV_DRIVER_ALLOCATE_TABLE || calls[k].b != 1 || calls[k].out != (unsigned int)value
       || calls[k + 1].kind != INV_DRIVER_BEGIN_PARAMETER_SCOPE || calls[k + 1].a || calls[k + 2].kind != INV_DRIVER_STACK_TOP_MODE
       || !inv_decay_operand_readable(value, 8) || value[0] != 2 || value[1] != calls[k + 1].value )
    return 0;
  return k + 3 == count && cache_after == (calls[k + 2].value ? cache_before : (unsigned int)value);
}
