/* Rank the conversion operator result against the target. For a tied class conversion, compare base conversion types before updating the selected rank. */
#include "compiler_abi.h"
extern SdsTypeHeader conversion_target_type;
extern SdsTypeHeader conversion_best_result_type;
extern int conversion_kind;
extern int conversion_class_test;
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeader *argument_type, SdsTypeHeader *parameter_type, SdsExpression *argument);
extern int __cdecl cxx_compare_base_conversion_types(SdsTypeHeader *candidate, SdsTypeHeader *target, SdsTypeHeader *previous, int rank_from_source);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
int __cdecl cxx_rank_conversion_operator(SdsSymbol *conversion_operator);

int __cdecl cxx_rank_conversion_operator(SdsSymbol *conversion_operator)
{
    SdsTypeHeader result_type;
    ccm_header_base_step(&conversion_operator->type_header, &result_type);
    const int rank = cxx_standard_conversion_rank(&result_type, &conversion_target_type, 0);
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
