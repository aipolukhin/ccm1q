/* 0042b2f0. Publish the initializer as an integral constant symbol.
 * The four bytes at +4 hold the constant instead of ordinary symbol flags. */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern int initializer_offset __asm__("DAT_004bd62c");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *) __asm__("FUN_00485a6d");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsCompilerActionCandidate *__cdecl find_last_block_action_of_kind(int) __asm__("FUN_0040aa91");

int __cdecl cxx_record_const_value(SdsTypeHeaderCandidate *type, unsigned int value) __asm__("FUN_0042b2f0");

int __cdecl cxx_record_const_value(SdsTypeHeaderCandidate *type, unsigned int value)
{
    SdsNominalRecordCandidate *symbol = initializer_symbol;
    if (!ccm_header_is_integer(&symbol->type_header_18))
        return 0;
    if (symbol->record_class_14 == '`' || (!(symbol->flags_08 & 1u) && cxx_explicit_scope)) {
        SdsNominalRecordCandidate *constant;
        ccm_create_internal_symbol((_DWORD *)&constant, symbol->name_prefix_30, 'g', 1);
        copy_words8((_DWORD *)&constant->type_header_18, (_DWORD *)type);
        __builtin_memcpy(&constant->flags_04, &value, sizeof(value));
        if (constant->record_class_14 != '`')
            return 0;
        initializer_symbol->flags_08 |= 8u;
        return 1;
    }
    if ((symbol->flags_08 & 1u) && !initializer_offset &&
        types_assignable((_DWORD *)type, (_DWORD *)&symbol->type_header_18, 1)) {
        symbol = initializer_symbol;
        symbol->record_class_14 = 'g';
        __builtin_memcpy(&symbol->flags_04, &value, sizeof(value));
        SdsCompilerActionCandidate *action = find_last_block_action_of_kind(17);
        if (action)
            action->kind_15 = 20;
        return 1;
    }
    return 0;
}
