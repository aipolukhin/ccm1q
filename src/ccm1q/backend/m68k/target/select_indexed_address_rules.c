#include "compiler_abi.h"
#include "target_profile.h"
extern int select_scaled_index_forms(void);
extern int select_displacement_address_form(void);
short select_indexed_address_rules();

short select_indexed_address_rules()
{
  short result;

  result = (short)target_profile.addressing_features;
  if ( (target_profile.addressing_features & M68K_ADDRESS_SCALED_INDEX) != 0 )
  {
    select_scaled_index_forms();
    return select_displacement_address_form();
  }
  return result;
}
