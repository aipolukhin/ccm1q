/* 0045b736 cxx_adjust_member_object (READ: IDA. Accumulates the object offset for the selected base and inserts the virtual-base pointer load when required.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_cxxmbcl[] __asm__("s_cxxmbcl_004a8214");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");

SdsNodeCandidate *__cdecl cxx_adjust_member_object(SdsNodeCandidate *object_address, unsigned int *byte_offset, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record) __asm__("FUN_0045b736");

SdsNodeCandidate *__cdecl cxx_adjust_member_object(
    SdsNodeCandidate *object_address, unsigned int *byte_offset,
    SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record)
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
    SdsTypeHeaderCandidate base_type;
    SdsTypeHeaderCandidate base_pointer_type;
    copy_words8(&base_type.kind_qualifiers, &base_record->type_header_18.kind_qualifiers);
    make_pointer_type(&base_type, &base_pointer_type);
    *byte_offset += fixed_offset;
    SdsNodeCandidate *virtual_pointer = (SdsNodeCandidate *)
        cxx_make_offset_argument_pair(object_address, virtual_pointer_offset, &base_pointer_type);
    return make_indirection(virtual_pointer);
}
