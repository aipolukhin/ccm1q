#include "ccm1q_storage.h"

extern ccm1q_u8 alternate_rule_table;
extern ccm1q_u8 *active_rule_table;

void __stdcall select_remainder_assign_alternative(void);

void __stdcall select_remainder_assign_alternative(void)
{
    active_rule_table = &alternate_rule_table;
}
