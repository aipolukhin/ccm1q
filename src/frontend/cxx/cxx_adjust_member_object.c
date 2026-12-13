/* Accumulates the object offset for the selected base and inserts the virtual-base pointer load when required. */
#include "compiler_abi.h"
extern int cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern int ccm_template_error(char *Source);
extern char str_cxxmbcl[];
extern int copy_words8(unsigned int *, unsigned int *);
extern void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern ccm1q_expression_view *cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *make_indirection(SdsExpression *);

SdsExpression *cxx_adjust_member_object(SdsExpression *object_address, unsigned int *byte_offset, SdsSymbol *derived_class, SdsSymbol *base_record);

SdsExpression *cxx_adjust_member_object(
    SdsExpression *object_address, unsigned int *byte_offset,
    SdsSymbol *derived_class, SdsSymbol *base_record)
{
    int virtual_pointer_offset;
    int fixed_offset;
    int nonvirtual_offset = cxx_base_offset(derived_class, base_record, &fixed_offset,
                                              &virtual_pointer_offset);
    if (nonvirtual_offset == -1)
        ccm_template_error(str_cxxmbcl);

    if (fixed_offset == -1) {
        *byte_offset += nonvirtual_offset;
        return object_address;
    }

    /* Load the virtual-base pointer and keep the remaining adjustment separate. */
    SdsTypeHeader base_type;
    SdsTypeHeader base_pointer_type;
    copy_words8(&base_type.kind_qualifiers, &base_record->type_header.kind_qualifiers);
    make_pointer_type(&base_type, &base_pointer_type);
    *byte_offset += fixed_offset;
    SdsExpression *virtual_pointer = (SdsExpression *)
        cxx_make_offset_argument_pair(object_address, virtual_pointer_offset, &base_pointer_type);
    return make_indirection(virtual_pointer);
}
