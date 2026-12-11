/* 0045e256 cxx_resolve_member_pointer_constant (READ: IDA. Resolve the named member and compute its fixed and virtual offsets. Choose the qualified method or virtual-call thunk for a function member.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_mptrcon_1[] __asm__("s_mptrcon_-_1_004a8448");
extern char str_mptrcon[] __asm__("s_mptrcon_004a8454");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, SdsTypeHeaderCandidate **path, int *access, char lookup_mode) __asm__("FUN_00430b7a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern void __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous, int *access) __asm__("FUN_0042f8bb");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int path, int base_class) __asm__("FUN_0042bd75");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base, int *fixed_offset, int *virtual_offset) __asm__("FUN_0041e748");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_get_virtual_call_thunk(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *method) __asm__("FUN_0047f562");
extern void *__cdecl cxx_push_class_scope(void *lookup, SdsNominalRecordCandidate *owner) __asm__("FUN_0042efbb");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member, SdsClassLookupState *scope) __asm__("FUN_00414cfe");
SdsNominalRecordCandidate *__cdecl cxx_resolve_member_pointer_constant(SdsNodeCandidate *expression, SdsNominalRecordCandidate *expected_owner, int *member_offset, int *virtual_offset) __asm__("FUN_0045e256");

SdsNominalRecordCandidate *__cdecl cxx_resolve_member_pointer_constant(SdsNodeCandidate *expression, SdsNominalRecordCandidate *expected_owner, int *member_offset, int *virtual_offset)
{
    SdsNominalRecordCandidate *member = (SdsNominalRecordCandidate *)expression->value_or_left_1c;
    lib_strcpy(&identifier_text, member->name_prefix_30);

    SdsNominalRecordCandidate *declaring_class =
        (SdsNominalRecordCandidate *)struct_descriptor(&expression->type_header);
    SdsNominalRecordCandidate *found_member;
    SdsTypeHeaderCandidate *member_path;
    int access;
    if (cxx_find_member_in_class(declaring_class, &found_member, &member_path, &access, 0) < 0
        || (!header_is_function(&member->type_header_18) && found_member != member))
        ccm_template_error(str_mptrcon_1);

    const int data_displacement = header_is_function(&member->type_header_18)
                                ? 0 : *(_DWORD *)&member->flags_04 + 1;
    *virtual_offset = 0;
    int base_displacement = 0;
    int reverse_path = 0;
    SdsNominalRecordCandidate *conversion_path = nullptr;
    if (expected_owner != declaring_class) {
        int ambiguous;
        conversion_path = cxx_resolve_accessible_base_path((int)declaring_class, expected_owner, &ambiguous, &access);
        if (!conversion_path) {
            reverse_path = 1;
            SdsNominalRecordCandidate *previous_class = declaring_class;
            declaring_class = expected_owner;
            expected_owner = previous_class;
            conversion_path = cxx_resolve_accessible_base_path((int)declaring_class, previous_class, &ambiguous, &access);
        }
        if (conversion_path && ambiguous)
            cxx_report_ambiguous_lookup((int)cxx_current_class, (int)conversion_path, (int)declaring_class);
    }
    SdsNominalRecordCandidate *base_path = member_path ? (SdsNominalRecordCandidate *)member_path : conversion_path;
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
    if (!header_is_function(&member->type_header_18))
        return member;
    if (!reverse_path && base_path)
        declaring_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_path->type_header_18);

    SdsNominalRecordCandidate *call_owner = reverse_path ? expected_owner : declaring_class;
    if (member->flags_06 & 1)
        return cxx_get_virtual_call_thunk(call_owner, member);
    SdsClassLookupState scope;
    scope.depth = 0;
    cxx_push_class_scope(&scope, call_owner);
    return cxx_find_or_declare_qualified_method(member, &scope);
}
