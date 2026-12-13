/* Check whether source-variable policy allows lookup and optionally require an
 * available class register. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"

int class_register_free(unsigned char *);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern char has_inline_asm;
int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);

int ccm_source_lookup(
        SdsSourceVariableAnalysis *source_variable,
        int require_register_lookup,
        int force_policy)
{
  int result;
  int policy_blocks_lookup;

  result = false;
  if ( (source_variable->flags & SDS_SYMBOL_ADDRESS_TAKEN) == 0
    && !ccm_qualifier_test(&source_variable->type_header, 0x80u, 2u)
    && (!has_inline_asm || (source_variable->flags & SDS_SYMBOL_EXPLICIT_AUTO) == 0) )
  {
    if ( force_policy )
      policy_blocks_lookup = 0;
    else
      policy_blocks_lookup = !compiler_options.allocate_registers_by_cost && (source_variable->flags & (SDS_SYMBOL_TEMPORARY | SDS_SYMBOL_PREFER_REGISTER)) == 0;
    if ( !policy_blocks_lookup && (!require_register_lookup
      || class_register_free(&source_variable->type_header.kind_qualifiers) != -1) )
      return true;
  }
  return result;
}
