/* 0044af23 cxx_complete_class_default_arguments (READ: IDA. Completes nested class defaults and friend declarations, replaying saved argument tokens and recomputing parameter layout where needed.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *__cdecl cxx_next_nested_class(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_00430093");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern SdsTokenReplay cxx_saved_member_replay __asm__("DAT_004b8660");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_default_argument_fragments __asm__("DAT_004bd250");
extern int default_argument_count __asm__("DAT_004bd248");
extern char position_saved __asm__("DAT_004be4d2");
extern int __cdecl cxx_parse_default_argument(SdsNominalRecordCandidate *, int) __asm__("FUN_0042b67a");
extern int __cdecl cxx_type_has_outermost_scope(SdsNominalRecordCandidate *, const SdsClassLookupState *) __asm__("FUN_0042f113");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern char str_member_layout_context[4] __asm__("DAT_004a7480");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern void __cdecl cxx_merge_function_defaults(SdsNominalRecordCandidate *owning_class, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042b786");
extern int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00434dc5");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *) __asm__("FUN_0042f2ab");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
void __cdecl cxx_complete_class_default_arguments(SdsNominalRecordCandidate *class_record) __asm__("FUN_0044af23");

void __cdecl cxx_complete_class_default_arguments(SdsNominalRecordCandidate *class_record)
{
  SdsTypeHeaderCandidate friend_type;
  SdsClassLookupState saved_class_lookup;
  SdsFunctionDescriptorCandidate *function_descriptor;
  SdsTypeDescriptorCandidate *aggregate_descriptor;
  int argument_position;
  SdsSavedToken *saved_replay_cursor;
  int enclosing_depth;
  SdsSavedToken *default_argument_start;
  int argument_bytes;
  int needs_layout;
  SdsTypeHeaderCandidate parameter_type;
  SdsTokenReplay *saved_replay;
  SdsNominalRecordCandidate *record_view;
  int saved_position_mode;
  SdsNominalRecordCandidate *member_cursor;
  SdsNominalRecordCandidate *formal_cursor;

  enclosing_depth = cxx_class_depth.depth;
  ++cxx_class_depth.depth;
  cxx_current_class = class_record;
  cxx_class_depth.scopes[enclosing_depth] = class_record;
  for ( member_cursor = nullptr; ; cxx_complete_class_default_arguments(member_cursor) )
  {
    member_cursor = cxx_next_nested_class(class_record, member_cursor);
    if ( !member_cursor )
      break;
  }
  member_cursor = class_record;
  while ( 1 )
  {
    next_member_record(&member_cursor, &member_cursor);
    if ( !member_cursor )
      break;
    record_view = member_cursor;
    if ( member_cursor->record_class_14 != 'b' )
      break;
    if ( header_is_function(&record_view->type_header_18) )
    {
      argument_position = 1;
      needs_layout = 0;
      function_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&record_view->type_header_18);
      formal_cursor = (SdsNominalRecordCandidate *)function_descriptor;
      while ( 1 )
      {
        record_view = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( record_view->record_class_14 == 115 )
          break;
        if ( (record_view->flags_08 & 0x4000) != 0 )
        {
          saved_replay = token_replay_list;
          if ( token_replay_list )
            saved_replay_cursor = token_replay_list->current;
          else
            saved_replay_cursor = nullptr;
          token_replay_list = &cxx_saved_member_replay;
          default_argument_start = (SdsSavedToken *)get_compiler_list_entry(
                                                   cxx_default_argument_fragments,
                                                   record_view->default_argument_slot_12,
                                                   default_argument_count,
                                                   0);
          token_replay_list->first = default_argument_start;
          token_replay_list->current = default_argument_start;
          token_replay_list->previous = default_argument_start;
          token_replay_list->last = nullptr;
          saved_position_mode = position_saved;
          position_saved = 0;
          cxx_parse_default_argument(formal_cursor, argument_position);
          token_replay_list = saved_replay;
          if ( saved_replay )
          {
            token_replay_list->current = saved_replay_cursor;
            token_replay_list->previous = saved_replay_cursor;
          }
          else
          {
            position_saved = saved_position_mode;
          }
          ++argument_position;
        }
        if ( is_struct_or_union_type(&record_view->type_header_18) )
        {
          SdsNominalRecordCandidate *class_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record_view->type_header_18);
          if ( cxx_type_has_outermost_scope(class_type, &cxx_class_depth) )
            needs_layout = 1;
        }
      }
      if ( needs_layout && (function_descriptor->flags_and_argument_count_04 & 2) != 0 )
      {
        argument_bytes = 0;
        formal_cursor = (SdsNominalRecordCandidate *)function_descriptor;
        while ( 1 )
        {
          record_view = *next_parameter_record(&formal_cursor, &formal_cursor);
          if ( record_view->record_class_14 == 115 )
            break;
          copy_words8((_DWORD *)&parameter_type, (const _DWORD *)&record_view->type_header_18);
          if ( is_struct_or_union_type(&parameter_type) && (aggregate_descriptor = struct_descriptor(&parameter_type), !aggregate_descriptor->size_04)
            || !sizeof_units(&parameter_type) )
          {
            parameter_type.kind_qualifiers = 4;
            parameter_type.derivation_count = 0;
          }
          allocate_member_offset(&argument_bytes, &parameter_type, 3, nullptr);
        }
        function_descriptor->flags_and_argument_count_04 = 3;
        ccm_set_descriptor_count(function_descriptor, argument_bytes, str_member_layout_context, 1);
      }
      record_view = member_cursor;
      if ( (member_cursor->flags_06 & 2) != 0 )
      {
        copy_words8((_DWORD *)&friend_type, (const _DWORD *)&record_view->type_header_18);
        if ( record_view->name_prefix_30[0] == 58 )
        {
          lib_strcpy(&identifier_text, &record_view->name_prefix_30[2]);
          cxx_merge_function_defaults(nullptr, &friend_type);
          declare_implicit_symbol(&friend_type, 0, 0);
        }
        else
        {
          lib_strcpy(&identifier_text, record_view->name_prefix_30);
          cxx_copy_lookup_state(&saved_class_lookup, &cxx_class_depth);
          cxx_rebuild_qualified_scope(&cxx_class_depth);
          cxx_merge_function_defaults(cxx_class_depth.scopes[cxx_class_depth.depth - 1], &friend_type);
          cxx_copy_lookup_state(&cxx_class_depth, &saved_class_lookup);
          cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
        }
      }
    }
  }
  cxx_current_class = enclosing_depth ? cxx_class_depth.scopes[enclosing_depth - 1] : nullptr;
  --cxx_class_depth.depth;
}
