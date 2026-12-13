/* Look up the indexed thunk or allocate a named thunk and record its owner, preserving the current identifier text. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_virtual_call_symbols;
extern SdsNameListBlock *cxx_virtual_call_classes;
extern int cxx_virtual_call_thunk_count;
extern char identifier_text;
extern char str_vfcall[];
extern char virtual_call_class_separator[];
extern char virtual_call_method_separator[];
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *head, int index, int count, int forward);
extern char *__cdecl backend_save_operand_text(char *text);
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern char *__cdecl lib_strcat(char *destination, const char *source);
extern size_t __cdecl lib_strlen(const char *text);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *identifier, char symbol_class, int hash_it);
extern int ccm_new_internal_name_id(void);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern int __cdecl symbol_list_contains(const SdsSymbol *record, SdsNameListBlock *const *head);
extern void __cdecl ccm_restore_diagnostic_text(char *destination, char *source);
SdsSymbol *__cdecl cxx_get_virtual_call_thunk(SdsSymbol *owner, SdsSymbol *method);

SdsSymbol *__cdecl cxx_get_virtual_call_thunk(SdsSymbol *owner, SdsSymbol *method)
{
    /* Byte 0x12 of a virtual method stores a one-based thunk index. */
    unsigned short *index = &method->virtual_method_index;
    if (*index)
        return (SdsSymbol *)get_compiler_list_entry(
            cxx_virtual_call_symbols, *index - 1, cxx_virtual_call_thunk_count, 0);

    *index = ++cxx_virtual_call_thunk_count;
    char *saved_identifier = backend_save_operand_text(&identifier_text);
    lib_strcpy(&identifier_text, str_vfcall);
    size_t name_length = lib_strlen(&identifier_text);
    const char *method_name = 0;
    const char *class_name = 0;
    if (method->flags & 0x40) {
        method_name = method->name;
        name_length += lib_strlen(method_name) + 1;
    }
    if (owner->flags & 0x40) {
        class_name = owner->name;
        name_length += lib_strlen(class_name) + 2;
    }
    if (class_name && method_name && name_length + 1 < 256) {
        lib_strcat(&identifier_text, virtual_call_class_separator);
        lib_strcat(&identifier_text, class_name);
        lib_strcat(&identifier_text, virtual_call_method_separator);
        lib_strcat(&identifier_text, method_name);
    }

    unsigned int slot;
    ccm_create_internal_symbol(&slot, &identifier_text, 'R', 0);
    SdsSymbol *symbol = (SdsSymbol *)slot;
    *nominal_record_label_slot(symbol) = ccm_new_internal_name_id();
    symbol->flags |= 1;
    append_symbol_to_block_list(symbol, &cxx_virtual_call_symbols);
    if (!symbol_list_contains(owner, &cxx_virtual_call_classes))
        append_symbol_to_block_list(owner, &cxx_virtual_call_classes);
    ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
    return symbol;
}
