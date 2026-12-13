/* Follows the primary table chain, resolves overrides, and emits direct entries, pure handlers or adjustment thunks. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char __cdecl ccm_template_error(char *);
extern char str_vt_gen[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text[256];
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_virtual_function_is_amb[];
extern int __cdecl cxx_resolve_virtual_override(SdsSymbol *lookup_class, SdsSymbol **, SdsSymbol **, SdsTypeHeader *requested_type, SdsSymbol **, int);
extern char str_vt_gen_2[];
extern size_t __cdecl lib_strlen(const char *Str);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char str_vtbl[];
extern SdsSymbol *__cdecl cxx_get_or_declare_vtable_symbol(SdsSymbol *, int, const SdsTypeHeader *);
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern char str_vtable_pure_entry_prefix[];
extern int cxx_get_pure_virtual_handler(void);
extern unsigned char *__cdecl ccm_symbol_text(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl cxx_base_offset(SdsSymbol *, SdsSymbol *, int *, int *);
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern int scope_stack_top;
extern SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *, SdsClassLookupState *);
extern char str_vt_gen2[];
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_initializers;
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern int ccm_new_internal_name_id();
extern SdsNameListBlock *cxx_deferred_virtual_thunks;
extern char str_vtable_function_entry_prefix[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
int __cdecl cxx_emit_virtual_table_entries(SdsSymbol *table_owner, SdsSymbol *record, SdsSymbol *base, SdsSymbol **visited, int *count, int emit_entries);

int __cdecl cxx_emit_virtual_table_entries(
        SdsSymbol *table_owner,
        SdsSymbol *record,
        SdsSymbol *base,
        SdsSymbol **visited,
        int *count,
        int emit_entries)
{
  SdsSymbol *primary_base_type;
  char *declaring_type_name;
  unsigned int table_type_code;
  int pure_handler_symbol;
  const char *pure_handler_name;
  int pure_entry_type_code;
  const char *target_link_name;
  int target_entry_type_code;
  char *table_label;
  int override_offset;
  int base_offset;
  int next_slot;
  int entry_type_size;
  int this_adjustment;
  SdsSymbol *override_base;
  /* The original reuses [ebp-0x17c] for the saved count and the name length. */
  int saved_count_or_name_length;
  int local_table;
  SdsTypeHeader type_header;
  SdsClassLookupState lookup_state;
  short member_scope_number;
  SdsSymbol *class_record;
  int offset_scratch;
  SdsTypeHeader method_type;
  SdsSymbol *override_method;
  SdsSymbol *member_view;
  char saved_identifier[260];
  int scope_pushed;
  SdsSymbol *cursor;

  next_slot = 0;
  cursor = cxx_find_vtable_pointer(record);
  if ( !cursor )
  {
    saved_count_or_name_length = *count;
    if ( base )
      cxx_visit_base_once(base, visited, count);
    cursor = next_base_class_record(record);
    if ( !cursor )
      ccm_template_error(str_vt_gen);
    primary_base_type = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
    next_slot = cxx_emit_virtual_table_entries(table_owner, primary_base_type, cursor, visited, count, emit_entries);
    *count = saved_count_or_name_length;
  }
  if ( emit_entries )
  {
    type_header.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    type_header.derivation_count = 2;
    type_header.derivation_table = cxx_default_function_derivation_table();
    type_header.derivation_index = -4;
    entry_type_size = backend_type_size_bytes(&type_header);
    cursor = cxx_find_unmarked_nonpure_virtual(table_owner);
    local_table = cursor == 0;
  }
  saved_count_or_name_length = *count;
  if ( saved_count_or_name_length && base )
    cxx_visit_base_once(base, visited, count);
  cursor = record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    member_view = cursor;
    if ( header_is_function(&cursor->type_header)
      && (member_view->member_function_flags & 1) != 0
      && (unsigned short)member_view->payload >= next_slot )
    {
      ++next_slot;
      lib_strcpy(saved_identifier, identifier_text);
      lib_strcpy(identifier_text, member_view->name);
      copy_words8((unsigned int *)&method_type, (const unsigned int *)&member_view->type_header);
      if ( cxx_resolve_virtual_override(table_owner, &override_method, &override_base, &method_type, visited, *count) == 1 && !emit_entries )
      {
        declaring_type_name = cxx_class_name_text(record);
        report_error_with_two_texts(str_virtual_function_is_amb, (int)declaring_type_name, (int)identifier_text);
      }
      lib_strcpy(identifier_text, saved_identifier);
      if ( emit_entries )
      {
        if ( !override_method )
          ccm_template_error(str_vt_gen_2);
        saved_count_or_name_length = lib_strlen(identifier_text);
        if ( !(unsigned short)cursor->payload )
        {
          cxx_append_identifier_component(str_vtbl);
          class_record = cxx_get_or_declare_vtable_symbol(table_owner, 1, &type_header);
          if ( local_table )
            class_record->flags |= 1u;
          table_label = gensym(*nominal_record_label_slot(class_record));
          table_type_code = type_alignment(&type_header);
          add_data_space(4u, 0, table_type_code, 0, table_label);
          identifier_text[saved_count_or_name_length] = 0;
        }
        if ( (override_method->member_function_flags & 0x40) != 0 )
        {
          lib_strcpy(saved_identifier, str_vtable_pure_entry_prefix);
          pure_handler_symbol = cxx_get_pure_virtual_handler();
          pure_handler_name = ccm_symbol_text(pure_handler_symbol);
          lib_strcat(saved_identifier, pure_handler_name);
          pure_entry_type_code = backend_type_class(&type_header);
          add_data_address(4, entry_type_size, pure_entry_type_code, saved_identifier);
        }
        else
        {
          if ( base )
            base_offset = cxx_base_offset(table_owner, base, &offset_scratch, 0);
          else
            base_offset = 0;
          if ( override_base )
            override_offset = cxx_base_offset(table_owner, override_base, &offset_scratch, 0);
          else
            override_offset = 0;
          this_adjustment = base_offset - override_offset;
          if ( override_base )
            class_record = (SdsSymbol *)ccm_function_descriptor(&override_base->type_header);
          else
            class_record = table_owner;
          lib_strcpy(saved_identifier, identifier_text);
          lookup_state.depth = 0;
          cxx_push_class_scope(&lookup_state, class_record);
          scope_pushed = 0;
          if ( cxx_symbol_scope_id(lookup_state.scopes[0]) )
          {
            scope_pushed = 1;
            scope_stack_top -= 4;
            *(unsigned short *)scope_stack_top = cxx_symbol_scope_id(lookup_state.scopes[0]);
            *(unsigned short *)(scope_stack_top + 2) = 0;
          }
          class_record = cxx_find_or_declare_qualified_method(override_method, &lookup_state);
          if ( scope_pushed )
            scope_stack_top += 4;
          if ( class_record->record_class == 8 && (CCM1Q_BYTE_1(class_record->flags) & 0x44) == 0x40 )
          {
            if ( scope_pushed )
              ccm_template_error(str_vt_gen2);
            append_symbol_to_block_list(class_record, &cxx_static_initializers);
            class_record->flags |= 0x400u;
          }
          if ( this_adjustment )
          {
            member_scope_number = cxx_symbol_scope_id(class_record);
            ccm_create_internal_symbol((unsigned int *)&class_record, identifier_text, 82, 0);
            member_view = class_record;
            copy_words8((unsigned int *)&class_record->type_header, (const unsigned int *)&override_method->type_header);
            *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
            cxx_set_symbol_scope_id(member_view, member_scope_number);
            member_view->payload = this_adjustment;
            member_view->flags |= 1u;
            append_symbol_to_block_list(class_record, &cxx_deferred_virtual_thunks);
          }
          lib_strcpy(identifier_text, saved_identifier);
          lib_strcpy(saved_identifier, str_vtable_function_entry_prefix);
          target_link_name = ccm_symbol_text((int)class_record);
          lib_strcat(saved_identifier, target_link_name);
          target_entry_type_code = backend_type_class(&type_header);
          add_data_address(4, entry_type_size, target_entry_type_code, saved_identifier);
        }
      }
    }
  }
  *count = saved_count_or_name_length;
  return next_slot;
}
