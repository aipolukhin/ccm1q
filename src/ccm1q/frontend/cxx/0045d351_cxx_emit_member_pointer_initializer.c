/* 0045d351 cxx_emit_member_pointer_initializer (READ: IDA. Decode a constant member pointer and emit its data for the current initializer space.) */
#include "ccm1q_raw.h"
extern int initializer_space_kind __asm__("DAT_004bd638");
extern char str_mptrinit[] __asm__("s_mptrinit_004a83f4");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeaderCandidate *pointer_type, SdsNominalRecordCandidate *member, int member_offset, int virtual_offset) __asm__("FUN_0045e512");
void *__cdecl cxx_emit_member_pointer_initializer(SdsNodeCandidate *value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0045d351");

void *__cdecl cxx_emit_member_pointer_initializer(SdsNodeCandidate *value, SdsTypeHeaderCandidate *type_header)
{
    SdsTypeHeaderCandidate saved_type;
    copy_words8((unsigned int *)&saved_type, (const unsigned int *)&value->type_header);
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(type_header);
    SdsNominalRecordCandidate *member;
    int member_offset, virtual_offset;
    if (!cxx_decode_constant_member_pointer(&value, owner, &member, &member_offset, &virtual_offset))
        ccm_template_error(str_mptrinit);
    return cxx_emit_member_pointer_constant(initializer_space_kind, type_header, member, member_offset, virtual_offset);
}
