/* Completes nested class defaults and friend declarations, replaying saved argument tokens and recomputing parameter layout where needed. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *__cdecl cxx_next_nested_class(SdsSymbol *, SdsSymbol *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsTokenReplay *token_replay_list;
extern SdsTokenReplay cxx_saved_member_replay;
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
extern SdsNameListBlock *cxx_default_argument_fragments;
extern int default_argument_count;
extern char position_saved;
extern int __cdecl cxx_parse_default_argument(SdsSymbol *, int);
extern int __cdecl cxx_type_has_outermost_scope(SdsSymbol *, const SdsClassLookupState *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern char str_member_layout_context[4];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern void __cdecl cxx_merge_function_defaults(SdsSymbol *owning_class, SdsTypeHeader *type_header);
extern int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int, int);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
void __cdecl cxx_complete_class_default_arguments(SdsSymbol *class_record);

void __cdecl cxx_complete_class_default_arguments(SdsSymbol *class_record)
{
  SdsTypeHeader friend_type;
  SdsClassLookupState saved_class_lookup;
  SdsFunctionDescriptor *function_descriptor;
  SdsTypeDescriptor *aggregate_descriptor;
  int argument_position;
  SdsSavedToken *saved_replay_cursor;
  int enclosing_depth;
  SdsSavedToken *default_argument_start;
  int argument_bytes;
  int needs_layout;
  SdsTypeHeader parameter_type;
  SdsTokenReplay *saved_replay;
  SdsSymbol *record_view;
  int saved_position_mode;
  SdsSymbol *member_cursor;
  SdsSymbol *formal_cursor;

  enclosing_depth = cxx_class_depth.depth;
  ++cxx_class_depth.depth;
  cxx_current_class = class_record;
  cxx_class_depth.scopes[enclosing_depth] = class_record;
  for ( member_cursor = 0; ; cxx_complete_class_default_arguments(member_cursor) )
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
    if ( member_cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&record_view->type_header) )
    {
      argument_position = 1;
      needs_layout = 0;
      function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&record_view->type_header);
      formal_cursor = (SdsSymbol *)function_descriptor;
      while ( 1 )
      {
        record_view = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( record_view->record_class == SDS_SYMBOL_FORMAL_END )
          break;
        if ( (record_view->flags & 0x4000) != 0 )
        {
          saved_replay = token_replay_list;
          if ( token_replay_list )
            saved_replay_cursor = token_replay_list->current;
          else
            saved_replay_cursor = 0;
          token_replay_list = &cxx_saved_member_replay;
          default_argument_start = (SdsSavedToken *)get_compiler_list_entry(
                                                   cxx_default_argument_fragments,
                                                   record_view->default_argument_slot,
                                                   default_argument_count,
                                                   0);
          token_replay_list->first = default_argument_start;
          token_replay_list->current = default_argument_start;
          token_replay_list->previous = default_argument_start;
          token_replay_list->last = 0;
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
        if ( is_struct_or_union_type(&record_view->type_header) )
        {
          SdsSymbol *class_type = (SdsSymbol *)ccm_function_descriptor(&record_view->type_header);
          if ( cxx_type_has_outermost_scope(class_type, &cxx_class_depth) )
            needs_layout = 1;
        }
      }
      if ( needs_layout && (function_descriptor->flags_and_parameter_count & 2) != 0 )
      {
        argument_bytes = 0;
        formal_cursor = (SdsSymbol *)function_descriptor;
        while ( 1 )
        {
          record_view = *next_parameter_record(&formal_cursor, &formal_cursor);
          if ( record_view->record_class == SDS_SYMBOL_FORMAL_END )
            break;
          copy_words8((unsigned int *)&parameter_type, (const unsigned int *)&record_view->type_header);
          if ( is_struct_or_union_type(&parameter_type) && (aggregate_descriptor = struct_descriptor(&parameter_type), !aggregate_descriptor->size)
            || !sizeof_units(&parameter_type) )
          {
            parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
            parameter_type.derivation_count = 0;
          }
          allocate_member_offset(&argument_bytes, &parameter_type, 3, 0);
        }
        function_descriptor->flags_and_parameter_count = 3;
        ccm_set_descriptor_count(function_descriptor, argument_bytes, str_member_layout_context, 1);
      }
      record_view = member_cursor;
      if ( (member_cursor->member_function_flags & 2) != 0 )
      {
        copy_words8((unsigned int *)&friend_type, (const unsigned int *)&record_view->type_header);
        if ( record_view->name[0] == 58 )
        {
          lib_strcpy(&identifier_text, &record_view->name[2]);
          cxx_merge_function_defaults(0, &friend_type);
          declare_implicit_symbol(&friend_type, 0, 0);
        }
        else
        {
          lib_strcpy(&identifier_text, record_view->name);
          cxx_copy_lookup_state(&saved_class_lookup, &cxx_class_depth);
          cxx_rebuild_qualified_scope(&cxx_class_depth);
          cxx_merge_function_defaults(cxx_class_depth.scopes[cxx_class_depth.depth - 1], &friend_type);
          cxx_copy_lookup_state(&cxx_class_depth, &saved_class_lookup);
          cxx_current_class = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
        }
      }
    }
  }
  cxx_current_class = enclosing_depth ? cxx_class_depth.scopes[enclosing_depth - 1] : 0;
  --cxx_class_depth.depth;
}
