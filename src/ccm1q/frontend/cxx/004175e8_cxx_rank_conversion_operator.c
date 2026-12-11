/* 004175e8 cxx_rank_conversion_operator (READ: IDA. Rank the conversion operator result against the target. For a tied class conversion, compare base conversion types before updating the selected rank.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate conversion_target_type __asm__("DAT_004b7180");
extern SdsTypeHeaderCandidate conversion_best_result_type __asm__("DAT_004b7170");
extern int conversion_kind __asm__("DAT_004b717c");
extern int conversion_class_test __asm__("DAT_004b7168");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *argument_type, SdsTypeHeaderCandidate *parameter_type, SdsNodeCandidate *argument) __asm__("FUN_00414f4b");
extern int __cdecl cxx_compare_base_conversion_types(SdsTypeHeaderCandidate *candidate, SdsTypeHeaderCandidate *target, SdsTypeHeaderCandidate *previous, BOOL rank_from_source) __asm__("FUN_004178c4");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
int __cdecl cxx_rank_conversion_operator(SdsNominalRecordCandidate *conversion_operator) __asm__("FUN_004175e8");

int __cdecl cxx_rank_conversion_operator(SdsNominalRecordCandidate *conversion_operator)
{
    SdsTypeHeaderCandidate result_type;
    ccm_header_base_step(&conversion_operator->type_header_18, &result_type);
    const int rank = cxx_standard_conversion_rank(&result_type, &conversion_target_type, nullptr);
    if (!rank || rank > conversion_kind)
        return -1;

    int base_rank = 0;
    if (rank == conversion_kind && rank == 4 && conversion_class_test)
        base_rank = cxx_compare_base_conversion_types(&result_type, &conversion_target_type, &conversion_best_result_type, 0);
    if (rank >= conversion_kind && (rank != conversion_kind || base_rank <= 0))
        return rank == conversion_kind && !base_rank ? 0 : -1;

    conversion_kind = rank;
    if (!base_rank && rank == 4 && conversion_class_test)
        copy_words8((unsigned int *)&conversion_best_result_type, (const unsigned int *)&result_type);
    return 1;
}
