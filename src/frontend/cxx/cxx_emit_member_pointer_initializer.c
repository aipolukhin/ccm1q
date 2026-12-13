/* Decode a constant member pointer and emit its data for the current initializer space. */
#include "compiler_abi.h"
extern int initializer_space_kind;
extern char str_mptrinit[];
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_decode_constant_member_pointer(SdsExpression **expression_slot, SdsSymbol *owner, SdsSymbol **member, int *member_offset, int *virtual_offset);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeader *pointer_type, SdsSymbol *member, int member_offset, int virtual_offset);
void *__cdecl cxx_emit_member_pointer_initializer(SdsExpression *value, SdsTypeHeader *type_header);

void *__cdecl cxx_emit_member_pointer_initializer(SdsExpression *value, SdsTypeHeader *type_header)
{
    SdsTypeHeader saved_type;
    copy_words8((unsigned int *)&saved_type, (const unsigned int *)&value->type_header);
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(type_header);
    SdsSymbol *member;
    int member_offset, virtual_offset;
    if (!cxx_decode_constant_member_pointer(&value, owner, &member, &member_offset, &virtual_offset))
        ccm_template_error(str_mptrinit);
    return cxx_emit_member_pointer_constant(initializer_space_kind, type_header, member, member_offset, virtual_offset);
}
