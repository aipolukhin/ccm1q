/* 0047fbe3 cxx_emit_deferred_definition (READ: IDA. Restore the saved parser stream and member scope, then compile a deferred definition or synthesize the thunk fallback.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char opt_75 __asm__("DAT_004be6b5");
extern char opt_15_copy __asm__("DAT_004b58b8");
extern char cxx_finalizer_saved_flag_58b8 __asm__("DAT_004b9ce8");
extern int cxx_active_thunk_kind __asm__("DAT_004b9d1c");
extern SdsNominalRecordCandidate *cxx_active_thunk_original_method __asm__("DAT_004b9d14");
extern SdsNameListBlock *cxx_inline_owner_records __asm__("DAT_004bd620");
extern int cxx_saved_inline_count __asm__("DAT_004bd61c");
extern SdsTokenReplay cxx_deferred_token_replay __asm__("DAT_004b9cf0");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern char position_saved __asm__("DAT_004be4d2");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char cxx_deferred_definition_message[] __asm__("DAT_004ae958");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern short *scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern char __cdecl report_warning_with_text(char *format, int argument) __asm__("FUN_0048f820");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern int __cdecl compound_statement(int parse_flags) __asm__("FUN_00411770");
extern int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags) __asm__("FUN_00480203");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern int __cdecl cxx_reinsert_deferred_parameters(SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fe10");
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope) __asm__("FUN_0042f2ab");
extern SdsNominalRecordCandidate *__cdecl cxx_find_deferred_member_definition(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fe97");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern char __cdecl dofunc(SdsTypeHeaderCandidate *declarator_type, int storage_class, int (__cdecl *parse_body)(int)) __asm__("FUN_00445424");
char __cdecl cxx_emit_deferred_definition(SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fbe3");

char __cdecl cxx_emit_deferred_definition(SdsNominalRecordCandidate *function_record)
{
    if (opt_75) {
        opt_15_copy = cxx_finalizer_saved_flag_58b8;
        report_warning_with_text(cxx_deferred_definition_message, (int)function_record->name_prefix_30);
        opt_15_copy = 1;
    }

    function_record->flags_08 &= ~0x400u;
    int replay_index = *(_DWORD *)&function_record->flags_04;
    SdsSavedToken *first_token = (SdsSavedToken *)get_compiler_list_entry(
        cxx_inline_owner_records, replay_index, cxx_saved_inline_count, 0);
    int (__cdecl *emit_body)(int) = compound_statement;
    if (!first_token) {
        cxx_active_thunk_kind = 4;
        cxx_active_thunk_original_method = nullptr;
        emit_body = cxx_emit_virtual_cast_thunk;
    }

    cxx_deferred_token_replay.first = first_token;
    cxx_deferred_token_replay.current = first_token;
    cxx_deferred_token_replay.previous = first_token;
    cxx_deferred_token_replay.last = nullptr;
    cxx_deferred_token_replay.text = nullptr;
    token_replay_list = &cxx_deferred_token_replay;
    char saved_position_flag = position_saved;
    position_saved = 0;

    const char *first_colon = lib_strchr(identifier_text, ':');
    int qualified = first_colon && first_colon[1] == ':';
    if (!qualified) {
        cxx_class_depth.depth = 0;
        cxx_current_class = nullptr;
        cxx_function_record = nullptr;
    } else {
        scope_stack_top -= 2;
        scope_stack_top[0] = (short)cxx_symbol_scope_id(function_record);
        scope_stack_top[1] = 0;
        cxx_reinsert_deferred_parameters(function_record);
        cxx_rebuild_qualified_scope(&cxx_class_depth);
        cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
        cxx_function_record = cxx_find_deferred_member_definition(cxx_current_class, function_record);
    }

    SdsTypeHeaderCandidate function_type;
    copy_words8((unsigned int *)&function_type, (const unsigned int *)&function_record->type_header_18);
    dofunc(&function_type, 89, emit_body);
    if (qualified)
        scope_stack_top += 2;
    token_replay_list = nullptr;
    position_saved = saved_position_flag;
    return saved_position_flag;
}
