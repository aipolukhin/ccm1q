#include "compiler_abi.h"
#include "instruction_rules.h"

extern SdsInstructionRule **integer_temporary_slots[];
extern SdsInstructionRule **integer_pair_temporary_slots[];
extern SdsInstructionRule **three_count_and_index_temporary_slots[];
extern SdsInstructionRule **two_index_temporary_slots[];
extern SdsInstructionRule **four_preferred_register_temporary_slots[];
extern SdsInstructionRule **supplementary_register_temporary_slots[];
extern SdsInstructionRule **index_temporary_slots[];
extern SdsInstructionRule **wide_integer_temporary_slots[];
extern unsigned char use_special_temporary_mode;
extern char temporary_selector_error_text[];
extern int __cdecl ccm1q_table_failure(char *, int);

SdsInstructionRule ***__cdecl temporary_requirements(int selector)
{
    switch (selector) {
    case TEMPORARY_INTEGER: return integer_temporary_slots;
    case TEMPORARY_INTEGER_PAIR: return integer_pair_temporary_slots;
    case TEMPORARY_THREE_COUNT_AND_INDEX: return three_count_and_index_temporary_slots;
    case TEMPORARY_TWO_INDEX: return two_index_temporary_slots;
    case TEMPORARY_FOUR_PREFERRED_REGISTERS: return four_preferred_register_temporary_slots;
    case TEMPORARY_SUPPLEMENTARY_REGISTER: return supplementary_register_temporary_slots;
    case TEMPORARY_INDEX: return index_temporary_slots;
    case TEMPORARY_WIDE_INTEGER: return wide_integer_temporary_slots;
    case TEMPORARY_SPECIAL_REGISTER:
        use_special_temporary_mode = 1;
        return integer_temporary_slots;
    default:
        return (SdsInstructionRule ***)ccm1q_table_failure(temporary_selector_error_text, selector);
    }
}
