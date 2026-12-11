/* 0047ee0e cxx_emit_pending_static_objects (READ: IDA. Emit queued static data, replay deferred definitions, and compile referenced adjustment thunks in the original order.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups __asm__("DAT_004b9d10");
extern int cxx_virtual_cast_group_count __asm__("DAT_004b9cec");
extern int cxx_active_thunk_kind __asm__("DAT_004b9d1c");
extern SdsNominalRecordCandidate *cxx_active_thunk_original_method __asm__("DAT_004b9d14");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern _BYTE *__cdecl ccm_symbol_text(int symbol) __asm__("FUN_00454d09");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern SdsCompilerActionCandidate *__cdecl add_data_int(unsigned int space, unsigned int value, unsigned int width) __asm__("FUN_00409f57");
extern char __cdecl cxx_emit_deferred_definition(SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fbe3");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeaderCandidate *type_header, int thunk_kind, short derivation_size) __asm__("FUN_0047fa02");
extern char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsNominalRecordCandidate *function_record, SdsDerivationEntryCandidate *formal_derivation, int (__cdecl *emit_body)(int)) __asm__("FUN_00480aa5");
extern int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags) __asm__("FUN_00480203");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head) __asm__("FUN_0047ee0e");

static SdsVirtualCastThunkGroup *queued_thunk_group(SdsNominalRecordCandidate *record);
static int emit_referenced_thunks(SdsNominalRecordCandidate *record);

SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head)
{
    SdsNameListBlock *block = *head;
    do {
        for (int i = 0; i < block->count; ++i) {
            SdsNominalRecordCandidate *record = block->records[i];
            lib_strcpy(identifier_text, record->name_prefix_30);
            switch (record->record_class_14) {
            case 'g': {
                const char *symbol_text = (const char *)ccm_symbol_text((int)record);
                lib_strcpy(identifier_text, symbol_text);
                int width = backend_type_size_bytes(&record->type_header_18);
                int alignment = type_alignment(&record->type_header_18);
                add_data_space(4, 0, alignment, 0, identifier_text);
                add_data_int(4, *(_DWORD *)&record->flags_04, width);
                break;
            }
            case 8:
                if ((record->flags_08 & 0x402) == 0x402)
                    cxx_emit_deferred_definition(record);
                break;
            case 't':
            case 'v':
                emit_referenced_thunks(record);
                break;
            }
        }
        block = block->next;
    } while (block);

    /* A generated definition can reference another pending definition. */
    int emitted;
    do {
        emitted = 0;
        block = *head;
        do {
            for (int i = 0; i < block->count; ++i) {
                SdsNominalRecordCandidate *record = block->records[i];
                if (record->record_class_14 == 8 && header_is_function(&record->type_header_18) &&
                    (record->flags_08 & 0x402) == 0x402) {
                    lib_strcpy(identifier_text, record->name_prefix_30);
                    cxx_emit_deferred_definition(record);
                    ++emitted;
                } else if (record->record_class_14 == 't' || record->record_class_14 == 'v') {
                    emitted += emit_referenced_thunks(record);
                }
            }
            block = block->next;
        } while (block);
    } while (emitted);

    block = *head;
    do {
        for (int i = 0; i < block->count; ++i) {
            SdsNominalRecordCandidate *record = block->records[i];
            if (record->record_class_14 != 't' && record->record_class_14 != 'v')
                continue;
            SdsVirtualCastThunkGroup *group = queued_thunk_group(record);
            for (int j = 0; j < 4; ++j) {
                SdsVirtualCastThunk *thunk = &group->entries[j];
                cxx_active_thunk_kind = thunk->kind;
                if (cxx_active_thunk_kind) {
                    SdsNominalRecordCandidate *definition = thunk->definition;
                    cxx_active_thunk_original_method = thunk->original_method;
                    if (!(definition->flags_08 & 0x20000))
                        definition->flags_08 |= 8;
                }
            }
        }
        block = block->next;
    } while (block);
    return block;
}

static SdsVirtualCastThunkGroup *queued_thunk_group(SdsNominalRecordCandidate *record)
{
    unsigned short index = record->virtual_cast_group_12;
    return (SdsVirtualCastThunkGroup *)get_compiler_list_entry(
        cxx_virtual_cast_thunk_groups, index - 1, cxx_virtual_cast_group_count, 0);
}

static int emit_referenced_thunks(SdsNominalRecordCandidate *record)
{
    SdsVirtualCastThunkGroup *group = queued_thunk_group(record);
    int emitted = 0;
    for (int j = 0; j < 4; ++j) {
        SdsVirtualCastThunk *thunk = &group->entries[j];
        cxx_active_thunk_kind = thunk->kind;
        if (!cxx_active_thunk_kind)
            continue;
        SdsNominalRecordCandidate *definition = thunk->definition;
        cxx_active_thunk_original_method = thunk->original_method;
        if ((definition->flags_08 & 0x20002) == 2) {
            SdsDerivationEntryCandidate *formals = cxx_make_thunk_parameter_table(&definition->type_header_18, cxx_active_thunk_kind, 1);
            cxx_compile_synthesized_function(1, 0, definition, formals, cxx_emit_virtual_cast_thunk);
            definition->flags_08 |= 0x20000;
            ++emitted;
        }
    }
    return emitted;
}
