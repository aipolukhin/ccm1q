/* Ranks an operator argument using standard conversion, a class conversion function or a converting constructor. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeader *argument_type, SdsTypeHeader *parameter_type, SdsExpression *argument);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *parameter_type, SdsTypeHeader *destination);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **, int, unsigned int *);
int __cdecl cxx_rank_operator_argument(const SdsSymbol *overload, SdsTypeHeader *argument_type, SdsExpression *argument, int formal_index);

int __cdecl cxx_rank_operator_argument(
                const SdsSymbol *overload,
                SdsTypeHeader *argument_type,
                SdsExpression *argument,
                int formal_index)
{
    int conversion_rank;
    SdsSymbol *formal_parameter;
    SdsTypeHeader parameter_type;

    formal_parameter = cxx_find_formal_parameter(formal_index, &overload->type_header, 8u);
    if ( !formal_parameter || cxx_standard_conversion_rank(argument_type, &formal_parameter->type_header, argument) )
        return 4;
    /* Try a conversion member of the argument class before a converting
          constructor of the formal parameter class. */
    conversion_rank = 0;
    copy_words8(&parameter_type, &formal_parameter->type_header.kind_qualifiers);
    if ( type_base_code(argument_type) == 10 )
        conversion_rank = cxx_convert_class_value(argument_type, &parameter_type, 0);
    if ( !conversion_rank )
    {
        if ( derivation_has_kind8(&parameter_type) )
            ccm_header_base_step(&parameter_type, &parameter_type);
        if ( type_base_code(&parameter_type) == 10 )
            return convert_by_constructor(&parameter_type, (unsigned int **)&argument, 0, 0);
    }
    return conversion_rank;
}
