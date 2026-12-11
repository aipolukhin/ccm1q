/* 0044b3e2 cxx_emit_class_inline_bodies (READ: IDA. Walks nested classes, replays recorded inline method bodies and records synthesized definitions.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *__cdecl cxx_next_nested_class(SdsNominalRecordCandidate *parent_class, SdsNominalRecordCandidate *nested_cursor) __asm__("FUN_00430093");
extern SdsNameListBlock *cxx_class_scopes[16] __asm__("DAT_004bcc90");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int cxx_saved_member_positions[16] __asm__("DAT_004b8620");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern SdsTokenReplay cxx_saved_member_replay __asm__("DAT_004b8660");
extern char position_saved __asm__("DAT_004be4d2");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
extern void *__cdecl lib_memcpy(void *, const void *, size_t) __asm__("FID_conflict:_memcpy__at_004975a0");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope) __asm__("FUN_0042f2ab");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope) __asm__("FUN_0042f21e");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern void __cdecl cxx_scan_function_for_inline(SdsTypeHeaderCandidate *, int, int) __asm__("FUN_0044b976");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol) __asm__("FUN_0044cd96");
extern SdsNominalRecordCandidate *cxx_inline_method_static_record __asm__("DAT_004b8674");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int ccm1q_ref_004bdc44 __asm__("DAT_004bdc44");
extern SdsNodeCandidate *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeaderCandidate *, int, int) __asm__("FUN_0047f76e");
extern char ccm1q_ref_004a7484[] __asm__("DAT_004a7484");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern void *__cdecl cxx_store_default_argument(SdsNominalRecordCandidate *expression_record, SdsNominalRecordCandidate *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count) __asm__("FUN_0042c6c2");
extern SdsNameListBlock *cxx_inline_fragments __asm__("DAT_004bd618");
extern SdsNameListBlock *cxx_inline_scope_markers __asm__("DAT_004bd614");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_inline_owner_records __asm__("DAT_004bd620");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int cxx_saved_inline_count __asm__("DAT_004bd61c");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
void __cdecl cxx_emit_class_inline_bodies(SdsNominalRecordCandidate *parent_class) __asm__("FUN_0044b3e2");

void __cdecl cxx_emit_class_inline_bodies(SdsNominalRecordCandidate *parent_class)
{
  SdsNodeCandidate *first_expression;
  SdsNodeCandidate *dereferenced_parameter;
  int saved_body_index;
  SdsSavedToken *current;
  int class_index;
  SdsSavedToken *saved_body_token;
  SdsNodeCandidate *synthesized_body;
  SdsNominalRecordCandidate *inline_expression;
  SdsNominalRecordCandidate *declaration_tail;
  SdsNominalRecordCandidate *method_formals;
  SdsTypeHeaderCandidate method_type;
  SdsTokenReplay *previous_replay;
  SdsClassLookupState saved_lookup;
  SdsNameListBlock *saved_body_block;
  SdsNominalRecordCandidate *member_view;
  int saved_position_mode;
  SdsNominalRecordCandidate *cursor;
  SdsNominalRecordCandidate *parameter_or_symbol;

  class_index = cxx_class_depth.depth++;
  cxx_current_class = parent_class;
  cxx_class_depth.scopes[class_index] = parent_class;
  for ( cursor = nullptr; ; cxx_emit_class_inline_bodies(cursor) )
  {
    cursor = cxx_next_nested_class(parent_class, cursor);
    if ( !cursor )
      break;
  }
  saved_body_block = cxx_class_scopes[class_index];
  cursor = parent_class;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member_view = cursor;
    if ( cursor->record_class_14 != 'b' )
      break;
    if ( header_is_function(&member_view->type_header_18) && (member_view->flags_08 & 0x4000000) != 0 )
    {
      saved_body_index = cxx_saved_member_positions[class_index];
      if ( saved_body_block->count <= saved_body_index )
      {
        saved_body_block = saved_body_block->next;
        cxx_class_scopes[class_index] = saved_body_block;
        saved_body_index = 0;
        cxx_saved_member_positions[class_index] = 0;
      }
      saved_body_token = (SdsSavedToken *)saved_body_block->records[saved_body_index];
      ++cxx_saved_member_positions[class_index];
      if ( saved_body_token )
      {
        previous_replay = token_replay_list;
        if ( token_replay_list )
          current = token_replay_list->current;
        else
          current = nullptr;
        token_replay_list = &cxx_saved_member_replay;
        cxx_saved_member_replay.first = saved_body_token;
        cxx_saved_member_replay.current = saved_body_token;
        token_replay_list->previous = saved_body_token;
        token_replay_list->last = nullptr;
        saved_position_mode = position_saved;
        position_saved = 0;
        lib_strcpy(identifier_text, member_view->name_prefix_30);
        if ( (member_view->flags_06 & 2) != 0 )
        {
          if ( identifier_text[0] == ':' )
          {
            /* The global identifier moves left by the two-byte scope separator. */
            lib_memcpy(identifier_text, identifier_text + 2,
                              lib_strlen(identifier_text + 2) + 1);
          }
          else
          {
            cxx_copy_lookup_state(&saved_lookup, &cxx_class_depth);
            cxx_rebuild_qualified_scope(&cxx_class_depth);
            cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
          }
        }
        else
        {
          if ( !identifier_text[0] || identifier_text[0] == '~' )
            cxx_append_identifier_component(parent_class->name_prefix_30);
          cxx_prefix_scope_to_identifier(&cxx_class_depth);
        }
        cxx_function_record = cursor;
        copy_words8((_DWORD *)&method_type, (const _DWORD *)&cursor->type_header_18);
        cxx_scan_function_for_inline(&method_type, 0, 0);
        token_replay_list = previous_replay;
        if ( previous_replay )
        {
          token_replay_list->current = current;
          token_replay_list->previous = current;
        }
        else
        {
          position_saved = saved_position_mode;
        }
        member_view = cursor;
        if ( (cursor->flags_06 & 2) == 0 || member_view->name_prefix_30[0] == ':' )
        {
          if ( *(_WORD *)(scope_stack_top + 2) && (member_view->flags_06 & 1) != 0 )
          {
            queue_cxx_static_initializer(cxx_inline_method_static_record);
            cxx_inline_method_static_record->flags_08 |= 2u;
          }
        }
        else
        {
          cxx_copy_lookup_state(&cxx_class_depth, &saved_lookup);
          cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
        }
      }
      else
      {
        declaration_tail = (SdsNominalRecordCandidate *)internal_symbol_tail;
        parameter_or_symbol = (SdsNominalRecordCandidate *)ccm_function_descriptor(&member_view->type_header_18);
        ccm1q_ref_004bdc44 = 1;
        synthesized_body = cxx_build_virtual_cast_thunk_body(&member_view->type_header_18, 4, 0);
        if ( ccm1q_ref_004bdc44 == 2 )
        {
          lib_strcpy(cursor->name_prefix_30, ccm1q_ref_004a7484);
          ccm1q_ref_004bdc44 = 0;
        }
        else
        {
          ccm1q_ref_004bdc44 = 0;
          next_parameter_record(&parameter_or_symbol, &parameter_or_symbol);
          first_expression = make_variable_node((int)parameter_or_symbol);
          if ( synthesized_body )
          {
            dereferenced_parameter = make_indirection(first_expression);
            inline_expression = (SdsNominalRecordCandidate *)ccm1q_construct_49_50(49, synthesized_body, dereferenced_parameter);
          }
          else
          {
            inline_expression = (SdsNominalRecordCandidate *)make_indirection(first_expression);
          }
          cxx_store_default_argument(
            inline_expression,
            declaration_tail,
            &cxx_inline_fragments,
            &cxx_inline_scope_markers,
            0,
            0);
          append_symbol_to_block_list(nullptr, &cxx_inline_owner_records);
          lib_strcpy(identifier_text, cursor->name_prefix_30);
          cxx_prefix_scope_to_identifier(&cxx_class_depth);
          method_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18);
          ccm_create_internal_symbol((int *)&parameter_or_symbol, identifier_text, 8, 1);
          ccm_install_internal_symbol((int)parameter_or_symbol, cxx_symbol_scope_id(method_formals));
          member_view = parameter_or_symbol;
          parameter_or_symbol->flags_08 |= 0x4009u;
          *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
          *(_DWORD *)&member_view->flags_04 = cxx_saved_inline_count++;
          copy_words8((_DWORD *)&member_view->type_header_18, (const _DWORD *)&cursor->type_header_18);
        }
      }
    }
  }
  cxx_current_class = class_index ? cxx_class_depth.scopes[class_index - 1] : nullptr;
  --cxx_class_depth.depth;
}
