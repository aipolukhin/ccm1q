#include "ccm1q_storage.h"

extern ccm1q_u8 ccm_link_alternate_rule_table_3;
extern ccm1q_u8 *ccm_link_active_rule_table_3;

void __stdcall select_remainder_assign_alternative(void)
{
    ccm_link_active_rule_table_3 = &ccm_link_alternate_rule_table_3;
}
