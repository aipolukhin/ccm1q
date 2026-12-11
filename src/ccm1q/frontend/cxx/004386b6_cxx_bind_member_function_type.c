/* 004386b6. Turn a function typedef declared in class scope into a member
 * function type with a new parameter scope and an implicit this argument. */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern int push_numbered_scope(void) __asm__("FUN_0047b2a5");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_004870a2");
extern void __stdcall advance_counter(void) __asm__("FUN_0047b2c6");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *, int, int) __asm__("FUN_00487b7f");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern char implicit_this_name[] __asm__("DAT_004a6140");
extern char copied_parameter_name[] __asm__("DAT_004a6148");
void __cdecl cxx_bind_member_function_type(SdsTypeHeaderCandidate *type, SdsNominalRecordCandidate *owner) __asm__("FUN_004386b6");

void __cdecl cxx_bind_member_function_type(SdsTypeHeaderCandidate *type, SdsNominalRecordCandidate *owner)
{
    SdsNominalRecordCandidate *parameter = (SdsNominalRecordCandidate *)ccm_function_descriptor(type);
    SdsNominalRecordCandidate *scope_start;
    SdsNominalRecordCandidate *new_parameter;
    push_numbered_scope();
    ccm_create_internal_symbol((_DWORD *)&scope_start, 0, 'r', 0);
    __builtin_memcpy(&scope_start->flags_04, &parameter->flags_04, sizeof(unsigned int));

    ccm_create_internal_symbol((_DWORD *)&new_parameter, implicit_this_name, '`', 0);
    new_parameter->flags_08 |= 0x200u;
    SdsTypeHeaderCandidate member_type;
    make_tagged_type((int)&member_type, (int)owner);
    member_type.derivation_count = 1;
    member_type.derivation_index = -5;
    copy_words8((_DWORD *)&new_parameter->type_header_18, (_DWORD *)&member_type);

    while ((*next_parameter_record(&parameter, &parameter))->record_class_14 != 's') {
        ccm_create_internal_symbol((_DWORD *)&new_parameter, copied_parameter_name, '`', 0);
        new_parameter->flags_08 = parameter->flags_08;
        copy_words8((_DWORD *)&new_parameter->type_header_18, (_DWORD *)&parameter->type_header_18);
    }
    ccm_create_internal_symbol((_DWORD *)&new_parameter, 0, 's', 0);
    advance_counter();
    copy_type_derivations(type, (int)&member_type, 0);
    set_derivation_at((int)&member_type, 0, 2, (int)scope_start);
    copy_words8((_DWORD *)type, (_DWORD *)&member_type);
}
