/* Resolve the named member and compute its fixed and virtual offsets. Choose the qualified method or virtual-call thunk for a function member. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char identifier_text;
extern char str_mptrcon_1[];
extern char str_mptrcon[];
extern SdsSymbol *cxx_current_class;
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *owner, SdsSymbol **member, SdsTypeHeader **path, int *access, char lookup_mode);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern void __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous, int *access);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int path, int base_class);
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base, int *fixed_offset, int *virtual_offset);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_get_virtual_call_thunk(SdsSymbol *owner, SdsSymbol *method);
extern void *__cdecl cxx_push_class_scope(void *lookup, SdsSymbol *owner);
extern SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *member, SdsClassLookupState *scope);
SdsSymbol *__cdecl cxx_resolve_member_pointer_constant(SdsExpression *expression, SdsSymbol *expected_owner, int *member_offset, int *virtual_offset);

SdsSymbol *__cdecl cxx_resolve_member_pointer_constant(SdsExpression *expression, SdsSymbol *expected_owner, int *member_offset, int *virtual_offset)
{
    SdsSymbol *member = (SdsSymbol *)expression->value_or_left;
    lib_strcpy(&identifier_text, member->name);

    SdsSymbol *declaring_class =
        (SdsSymbol *)struct_descriptor(&expression->type_header);
    SdsSymbol *found_member;
    SdsTypeHeader *member_path;
    int access;
    if (cxx_find_member_in_class(declaring_class, &found_member, &member_path, &access, 0) < 0
        || (!header_is_function(&member->type_header) && found_member != member))
        ccm_template_error(str_mptrcon_1);

    const int data_displacement = header_is_function(&member->type_header)
                                ? 0 : member->payload + 1;
    *virtual_offset = 0;
    int base_displacement = 0;
    int reverse_path = 0;
    SdsSymbol *conversion_path = 0;
    if (expected_owner != declaring_class) {
        int ambiguous;
        conversion_path = cxx_resolve_accessible_base_path((int)declaring_class, expected_owner, &ambiguous, &access);
        if (!conversion_path) {
            reverse_path = 1;
            SdsSymbol *previous_class = declaring_class;
            declaring_class = expected_owner;
            expected_owner = previous_class;
            conversion_path = cxx_resolve_accessible_base_path((int)declaring_class, previous_class, &ambiguous, &access);
        }
        if (conversion_path && ambiguous)
            cxx_report_ambiguous_lookup((int)cxx_current_class, (int)conversion_path, (int)declaring_class);
    }
    SdsSymbol *base_path = member_path ? (SdsSymbol *)member_path : conversion_path;
    if (base_path) {
        int fixed_offset;
        base_displacement = cxx_base_offset(expected_owner, base_path, &fixed_offset, virtual_offset);
        if (base_displacement == -1)
            ccm_template_error(str_mptrcon);
        if (fixed_offset == -1) {
            *virtual_offset = 0;
            if (reverse_path)
                base_displacement = -base_displacement;
        } else {
            base_displacement = fixed_offset;
            ++*virtual_offset;
        }
    }

    *member_offset = data_displacement + base_displacement;
    if (!header_is_function(&member->type_header))
        return member;
    if (!reverse_path && base_path)
        declaring_class = (SdsSymbol *)ccm_function_descriptor(&base_path->type_header);

    SdsSymbol *call_owner = reverse_path ? expected_owner : declaring_class;
    if (member->member_function_flags & 1)
        return cxx_get_virtual_call_thunk(call_owner, member);
    SdsClassLookupState scope;
    scope.depth = 0;
    cxx_push_class_scope(&scope, call_owner);
    return cxx_find_or_declare_qualified_method(member, &scope);
}
