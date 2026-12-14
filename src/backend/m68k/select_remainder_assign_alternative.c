#include "compiler_records.h"

extern SdsInstructionRule alternate_signed_remainder_assignment_rule;
extern SdsInstructionRule *signed_remainder_assignment_rule_slot;

void __stdcall select_remainder_assign_alternative(void)
{
    signed_remainder_assignment_rule_slot = &alternate_signed_remainder_assignment_rule;
}
