/* 004659ad cxx_rank_operator_argument (READ: IDA. Ranks an operator argument using standard conversion, a class conversion function or a converting constructor.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *argument_type, SdsTypeHeaderCandidate *parameter_type, SdsNodeCandidate *argument) __asm__("FUN_00414f4b");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **) __asm__("FUN_00414e8b");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *parameter_type, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **, int, _DWORD *) __asm__("FUN_00427089");
int __cdecl cxx_rank_operator_argument(const SdsNominalRecordCandidate *overload, SdsTypeHeaderCandidate *argument_type, SdsNodeCandidate *argument, int formal_index) __asm__("FUN_004659ad");

int __cdecl cxx_rank_operator_argument(
                const SdsNominalRecordCandidate *overload,
                SdsTypeHeaderCandidate *argument_type,
                SdsNodeCandidate *argument,
                int formal_index)
{
    int conversion_rank;
    SdsNominalRecordCandidate *formal_parameter;
    SdsTypeHeaderCandidate parameter_type;

    formal_parameter = cxx_find_formal_parameter(formal_index, &overload->type_header_18, 8u);
    if ( !formal_parameter || cxx_standard_conversion_rank(argument_type, &formal_parameter->type_header_18, argument) )
        return 4;
    /* Try a conversion member of the argument class before a converting
          constructor of the formal parameter class. */
    conversion_rank = 0;
    copy_words8(&parameter_type, &formal_parameter->type_header_18.kind_qualifiers);
    if ( type_base_code(argument_type) == 10 )
        conversion_rank = cxx_convert_class_value(argument_type, &parameter_type, nullptr);
    if ( !conversion_rank )
    {
        if ( derivation_has_kind8(&parameter_type) )
            ccm_header_base_step(&parameter_type, &parameter_type);
        if ( type_base_code(&parameter_type) == 10 )
            return convert_by_constructor(&parameter_type, (_DWORD **)&argument, 0, nullptr);
    }
    return conversion_rank;
}
