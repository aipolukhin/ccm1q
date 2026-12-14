#include "compiler_abi.h"
#include "target_profile.h"

void select_indexed_address_rules(void)
{
  if (target_profile.addressing_features & M68K_ADDRESS_SCALED_INDEX) {
    select_scaled_index_forms();
    select_displacement_address_form();
  }
}
