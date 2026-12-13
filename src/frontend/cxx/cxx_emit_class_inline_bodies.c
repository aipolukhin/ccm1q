/* Walks nested classes, replays recorded inline method bodies and records synthesized definitions. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *__cdecl cxx_next_nested_class(SdsSymbol *parent_class, SdsSymbol *nested_cursor);
extern SdsNameListBlock *cxx_class_scopes[16];
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int cxx_saved_member_positions[16];
extern SdsTokenReplay *token_replay_list;
extern SdsTokenReplay cxx_saved_member_replay;
extern char position_saved;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text[256];
extern size_t __cdecl lib_strlen(const char *);
extern void *__cdecl lib_memcpy(void *, const void *, size_t);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);
extern SdsSymbol *cxx_function_record;
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl cxx_scan_function_for_inline(SdsTypeHeader *, int, int);
extern short __cdecl queue_cxx_static_initializer(SdsSymbol *symbol);
extern SdsSymbol *cxx_inline_method_static_record;
extern int scope_stack_top;
extern int internal_symbol_tail;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int copy_operation_synthesis_state;
extern SdsExpression *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeader *, int, int);
extern char anonymous_inline_class_name[];
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern void *__cdecl cxx_store_default_argument(SdsSymbol *expression_record, SdsSymbol *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count);
extern SdsNameListBlock *cxx_inline_fragments;
extern SdsNameListBlock *cxx_inline_scope_markers;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_inline_owner_records;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int __cdecl ccm_install_internal_symbol(int, int);
extern int ccm_new_internal_name_id();
extern int cxx_saved_inline_count;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
void __cdecl cxx_emit_class_inline_bodies(SdsSymbol *parent_class);

void __cdecl cxx_emit_class_inline_bodies(SdsSymbol *parent_class)
{
  SdsExpression *first_expression;
  SdsExpression *dereferenced_parameter;
  int saved_body_index;
  SdsSavedToken *current;
  int class_index;
  SdsSavedToken *saved_body_token;
  SdsExpression *synthesized_body;
  SdsSymbol *inline_expression;
  SdsSymbol *declaration_tail;
  SdsSymbol *method_formals;
  SdsTypeHeader method_type;
  SdsTokenReplay *previous_replay;
  SdsClassLookupState saved_lookup;
  SdsNameListBlock *saved_body_block;
  SdsSymbol *member_view;
  int saved_position_mode;
  SdsSymbol *cursor;
  SdsSymbol *parameter_or_symbol;

  class_index = cxx_class_depth.depth++;
  cxx_current_class = parent_class;
  cxx_class_depth.scopes[class_index] = parent_class;
  for ( cursor = 0; ; cxx_emit_class_inline_bodies(cursor) )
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
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&member_view->type_header) && (member_view->flags & 0x4000000) != 0 )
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
          current = 0;
        token_replay_list = &cxx_saved_member_replay;
        cxx_saved_member_replay.first = saved_body_token;
        cxx_saved_member_replay.current = saved_body_token;
        token_replay_list->previous = saved_body_token;
        token_replay_list->last = 0;
        saved_position_mode = position_saved;
        position_saved = 0;
        lib_strcpy(identifier_text, member_view->name);
        if ( (member_view->member_function_flags & 2) != 0 )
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
            cxx_append_identifier_component(parent_class->name);
          cxx_prefix_scope_to_identifier(&cxx_class_depth);
        }
        cxx_function_record = cursor;
        copy_words8((unsigned int *)&method_type, (const unsigned int *)&cursor->type_header);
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
        if ( (cursor->member_function_flags & 2) == 0 || member_view->name[0] == ':' )
        {
          if ( *(unsigned short *)(scope_stack_top + 2) && (member_view->member_function_flags & 1) != 0 )
          {
            queue_cxx_static_initializer(cxx_inline_method_static_record);
            cxx_inline_method_static_record->flags |= 2u;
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
        declaration_tail = (SdsSymbol *)internal_symbol_tail;
        parameter_or_symbol = (SdsSymbol *)ccm_function_descriptor(&member_view->type_header);
        copy_operation_synthesis_state = 1;
        synthesized_body = cxx_build_virtual_cast_thunk_body(&member_view->type_header, 4, 0);
        if ( copy_operation_synthesis_state == 2 )
        {
          lib_strcpy(cursor->name, anonymous_inline_class_name);
          copy_operation_synthesis_state = 0;
        }
        else
        {
          copy_operation_synthesis_state = 0;
          next_parameter_record(&parameter_or_symbol, &parameter_or_symbol);
          first_expression = make_variable_node((int)parameter_or_symbol);
          if ( synthesized_body )
          {
            dereferenced_parameter = make_indirection(first_expression);
            inline_expression = (SdsSymbol *)make_comma_expression(EXPR_COMMA, synthesized_body, dereferenced_parameter);
          }
          else
          {
            inline_expression = (SdsSymbol *)make_indirection(first_expression);
          }
          cxx_store_default_argument(
            inline_expression,
            declaration_tail,
            &cxx_inline_fragments,
            &cxx_inline_scope_markers,
            0,
            0);
          append_symbol_to_block_list(0, &cxx_inline_owner_records);
          lib_strcpy(identifier_text, cursor->name);
          cxx_prefix_scope_to_identifier(&cxx_class_depth);
          method_formals = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
          ccm_create_internal_symbol((int *)&parameter_or_symbol, identifier_text, 8, 1);
          ccm_install_internal_symbol((int)parameter_or_symbol, cxx_symbol_scope_id(method_formals));
          member_view = parameter_or_symbol;
          parameter_or_symbol->flags |= 0x4009u;
          *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
          member_view->payload = cxx_saved_inline_count++;
          copy_words8((unsigned int *)&member_view->type_header, (const unsigned int *)&cursor->type_header);
        }
      }
    }
  }
  cxx_current_class = class_index ? cxx_class_depth.scopes[class_index - 1] : 0;
  --cxx_class_depth.depth;
}
