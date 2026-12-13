/* Emit queued static data, replay deferred definitions, and compile referenced adjustment thunks in the original order. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups;
extern int cxx_virtual_cast_group_count;
extern int cxx_active_thunk_kind;
extern SdsSymbol *cxx_active_thunk_original_method;
extern char identifier_text[256];
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern unsigned char *__cdecl ccm_symbol_text(int symbol);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern SdsAction *__cdecl add_data_int(unsigned int space, unsigned int value, unsigned int width);
extern char __cdecl cxx_emit_deferred_definition(SdsSymbol *function_record);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern SdsDerivationEntry *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeader *type_header, int thunk_kind, short derivation_size);
extern char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsSymbol *function_record, SdsDerivationEntry *formal_derivation, int (__cdecl *emit_body)(int));
extern int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head);

static SdsVirtualCastThunkGroup *queued_thunk_group(SdsSymbol *record);
static int emit_referenced_thunks(SdsSymbol *record);

SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head)
{
    SdsNameListBlock *block = *head;
    do {
        for (int i = 0; i < block->count; ++i) {
            SdsSymbol *record = block->records[i];
            lib_strcpy(identifier_text, record->name);
            switch (record->record_class) {
            case SDS_SYMBOL_INTEGRAL_CONSTANT: {
                const char *symbol_text = (const char *)ccm_symbol_text((int)record);
                lib_strcpy(identifier_text, symbol_text);
                int width = backend_type_size_bytes(&record->type_header);
                int alignment = type_alignment(&record->type_header);
                add_data_space(4, 0, alignment, 0, identifier_text);
                add_data_int(4, record->payload, width);
                break;
            }
            case 8:
                if ((record->flags & 0x402) == 0x402)
                    cxx_emit_deferred_definition(record);
                break;
            case SDS_SYMBOL_STRUCT_TAG:
            case SDS_SYMBOL_UNION_TAG:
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
                SdsSymbol *record = block->records[i];
                if (record->record_class == 8 && header_is_function(&record->type_header) &&
                    (record->flags & 0x402) == 0x402) {
                    lib_strcpy(identifier_text, record->name);
                    cxx_emit_deferred_definition(record);
                    ++emitted;
                } else if (record->record_class == SDS_SYMBOL_STRUCT_TAG || record->record_class == SDS_SYMBOL_UNION_TAG) {
                    emitted += emit_referenced_thunks(record);
                }
            }
            block = block->next;
        } while (block);
    } while (emitted);

    block = *head;
    do {
        for (int i = 0; i < block->count; ++i) {
            SdsSymbol *record = block->records[i];
            if (record->record_class != SDS_SYMBOL_STRUCT_TAG && record->record_class != SDS_SYMBOL_UNION_TAG)
                continue;
            SdsVirtualCastThunkGroup *group = queued_thunk_group(record);
            for (int j = 0; j < 4; ++j) {
                SdsVirtualCastThunk *thunk = &group->entries[j];
                cxx_active_thunk_kind = thunk->kind;
                if (cxx_active_thunk_kind) {
                    SdsSymbol *definition = thunk->definition;
                    cxx_active_thunk_original_method = thunk->original_method;
                    if (!(definition->flags & 0x20000))
                        definition->flags |= 8;
                }
            }
        }
        block = block->next;
    } while (block);
    return block;
}

static SdsVirtualCastThunkGroup *queued_thunk_group(SdsSymbol *record)
{
    unsigned short index = record->virtual_cast_group;
    return (SdsVirtualCastThunkGroup *)get_compiler_list_entry(
        cxx_virtual_cast_thunk_groups, index - 1, cxx_virtual_cast_group_count, 0);
}

static int emit_referenced_thunks(SdsSymbol *record)
{
    SdsVirtualCastThunkGroup *group = queued_thunk_group(record);
    int emitted = 0;
    for (int j = 0; j < 4; ++j) {
        SdsVirtualCastThunk *thunk = &group->entries[j];
        cxx_active_thunk_kind = thunk->kind;
        if (!cxx_active_thunk_kind)
            continue;
        SdsSymbol *definition = thunk->definition;
        cxx_active_thunk_original_method = thunk->original_method;
        if ((definition->flags & 0x20002) == 2) {
            SdsDerivationEntry *formals = cxx_make_thunk_parameter_table(&definition->type_header, cxx_active_thunk_kind, 1);
            cxx_compile_synthesized_function(1, 0, definition, formals, cxx_emit_virtual_cast_thunk);
            definition->flags |= 0x20000;
            ++emitted;
        }
    }
    return emitted;
}
