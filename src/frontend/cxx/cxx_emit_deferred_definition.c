/* Restore the saved parser stream and member scope, then compile a deferred definition or synthesize the thunk fallback. */
#include "compiler_abi.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char suppress_info;
extern char saved_info_suppression;
extern int cxx_active_thunk_kind;
extern SdsSymbol *cxx_active_thunk_original_method;
extern SdsNameListBlock *cxx_inline_owner_records;
extern int cxx_saved_inline_count;
extern SdsTokenReplay cxx_deferred_token_replay;
extern SdsTokenReplay *token_replay_list;
extern char position_saved;
extern char identifier_text[256];
extern char cxx_deferred_definition_message[];
extern SdsClassLookupState cxx_class_depth;
extern short *scope_stack_top;
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *cxx_function_record;
extern char __cdecl report_warning_with_text(char *format, int argument);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern int __cdecl compound_statement(int parse_flags);
extern int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags);
extern char *__cdecl lib_strchr(const char *text, int character);
extern int __cdecl cxx_reinsert_deferred_parameters(SdsSymbol *function_record);
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope);
extern SdsSymbol *__cdecl cxx_find_deferred_member_definition(SdsSymbol *owner, SdsSymbol *function_record);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern char __cdecl dofunc(SdsTypeHeader *declarator_type, int storage_class, int (__cdecl *parse_body)(int));
char __cdecl cxx_emit_deferred_definition(SdsSymbol *function_record);

char __cdecl cxx_emit_deferred_definition(SdsSymbol *function_record)
{
    if (compiler_options.warn_on_deferred_inline) {
        suppress_info = saved_info_suppression;
        report_warning_with_text(cxx_deferred_definition_message, (int)function_record->name);
        suppress_info = 1;
    }

    function_record->flags &= ~0x400u;
    int replay_index = function_record->payload;
    SdsSavedToken *first_token = (SdsSavedToken *)get_compiler_list_entry(
        cxx_inline_owner_records, replay_index, cxx_saved_inline_count, 0);
    int (__cdecl *emit_body)(int) = compound_statement;
    if (!first_token) {
        cxx_active_thunk_kind = 4;
        cxx_active_thunk_original_method = 0;
        emit_body = cxx_emit_virtual_cast_thunk;
    }

    cxx_deferred_token_replay.first = first_token;
    cxx_deferred_token_replay.current = first_token;
    cxx_deferred_token_replay.previous = first_token;
    cxx_deferred_token_replay.last = 0;
    cxx_deferred_token_replay.text = 0;
    token_replay_list = &cxx_deferred_token_replay;
    char saved_position_flag = position_saved;
    position_saved = 0;

    const char *first_colon = lib_strchr(identifier_text, ':');
    int qualified = first_colon && first_colon[1] == ':';
    if (!qualified) {
        cxx_class_depth.depth = 0;
        cxx_current_class = 0;
        cxx_function_record = 0;
    } else {
        scope_stack_top -= 2;
        scope_stack_top[0] = (short)cxx_symbol_scope_id(function_record);
        scope_stack_top[1] = 0;
        cxx_reinsert_deferred_parameters(function_record);
        cxx_rebuild_qualified_scope(&cxx_class_depth);
        cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
        cxx_function_record = cxx_find_deferred_member_definition(cxx_current_class, function_record);
    }

    SdsTypeHeader function_type;
    copy_words8((unsigned int *)&function_type, (const unsigned int *)&function_record->type_header);
    dofunc(&function_type, 89, emit_body);
    if (qualified)
        scope_stack_top += 2;
    token_replay_list = 0;
    position_saved = saved_position_flag;
    return saved_position_flag;
}
