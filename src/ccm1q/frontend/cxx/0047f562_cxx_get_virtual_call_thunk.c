/* 0047f562 cxx_get_virtual_call_thunk (READ: IDA. Look up the indexed thunk or allocate a named thunk and record its owner, preserving the current identifier text.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_virtual_call_symbols __asm__("DAT_004b9d18");
extern SdsNameListBlock *cxx_virtual_call_classes __asm__("DAT_004b9d04");
extern int cxx_virtual_call_thunk_count __asm__("DAT_004b9d08");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_vfcall[] __asm__("s_:vfcall_004ae930");
extern char virtual_call_class_separator[] __asm__("DAT_004ae938");
extern char virtual_call_method_separator[] __asm__("DAT_004ae93c");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *head, int index, int count, int forward) __asm__("FUN_004320d0");
extern char *__cdecl backend_save_operand_text(char *text) __asm__("FUN_0041a62d");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strcat(char *destination, const char *source) __asm__("FUN_00496ef0");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *identifier, char symbol_class, int hash_it) __asm__("FUN_004291f5");
extern int ccm_new_internal_name_id(void) __asm__("FUN_004058a7");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern int __cdecl symbol_list_contains(const SdsNominalRecordCandidate *record, SdsNameListBlock *const *head) __asm__("FUN_00432207");
extern void __cdecl ccm_restore_diagnostic_text(char *destination, char *source) __asm__("FUN_0041a722");
SdsNominalRecordCandidate *__cdecl cxx_get_virtual_call_thunk(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *method) __asm__("FUN_0047f562");

SdsNominalRecordCandidate *__cdecl cxx_get_virtual_call_thunk(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *method)
{
    /* Byte 0x12 of a virtual method stores a one-based thunk index. */
    unsigned short *index = &method->virtual_method_index_12;
    if (*index)
        return (SdsNominalRecordCandidate *)get_compiler_list_entry(
            cxx_virtual_call_symbols, *index - 1, cxx_virtual_call_thunk_count, 0);

    *index = ++cxx_virtual_call_thunk_count;
    char *saved_identifier = backend_save_operand_text(&identifier_text);
    lib_strcpy(&identifier_text, str_vfcall);
    size_t name_length = lib_strlen(&identifier_text);
    const char *method_name = nullptr;
    const char *class_name = nullptr;
    if (method->flags_08 & 0x40) {
        method_name = method->name_prefix_30;
        name_length += lib_strlen(method_name) + 1;
    }
    if (owner->flags_08 & 0x40) {
        class_name = owner->name_prefix_30;
        name_length += lib_strlen(class_name) + 2;
    }
    if (class_name && method_name && name_length + 1 < 256) {
        lib_strcat(&identifier_text, virtual_call_class_separator);
        lib_strcat(&identifier_text, class_name);
        lib_strcat(&identifier_text, virtual_call_method_separator);
        lib_strcat(&identifier_text, method_name);
    }

    _DWORD slot;
    ccm_create_internal_symbol(&slot, &identifier_text, 'R', 0);
    SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)slot;
    *nominal_record_label_slot(symbol) = ccm_new_internal_name_id();
    symbol->flags_08 |= 1;
    append_symbol_to_block_list(symbol, &cxx_virtual_call_symbols);
    if (!symbol_list_contains(owner, &cxx_virtual_call_classes))
        append_symbol_to_block_list(owner, &cxx_virtual_call_classes);
    ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
    return symbol;
}
