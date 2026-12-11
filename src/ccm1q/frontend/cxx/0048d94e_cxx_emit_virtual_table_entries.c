/* 0048d94e cxx_emit_virtual_table_entries (READ: IDA. Follows the primary table chain, resolves overrides, and emits direct entries, pure handlers or adjustment thunks.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_vt_gen[] __asm__("s_vt_gen_004b525c");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table() __asm__("FUN_0047f742");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *) __asm__("FUN_0048c8b7");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_virtual_function_is_amb[] __asm__("s_virtual_function_'%s::%s'_is_amb_004b5264");
extern int __cdecl cxx_resolve_virtual_override(SdsNominalRecordCandidate *lookup_class, SdsNominalRecordCandidate **a2, SdsNominalRecordCandidate **a3, SdsTypeHeaderCandidate *requested_type, SdsNominalRecordCandidate **a5, int a6) __asm__("FUN_00431008");
extern char str_vt_gen_004b528c[] __asm__("s_vt_gen_004b528c");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char str_vtbl[] __asm__("s_:vtbl_004a3fb0");
extern SdsNominalRecordCandidate *__cdecl cxx_get_or_declare_vtable_symbol(SdsNominalRecordCandidate *, int, const SdsTypeHeaderCandidate *) __asm__("FUN_0048e08a");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern char str_vtable_pure_entry_prefix[] __asm__("DAT_004b5294");
extern int cxx_get_pure_virtual_handler(void) __asm__("FUN_0048e1ba");
extern _BYTE *__cdecl ccm_symbol_text(int) __asm__("FUN_00454d09");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int *, int *) __asm__("FUN_0041e748");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *, SdsClassLookupState *) __asm__("FUN_00414cfe");
extern char str_vt_gen2[] __asm__("s_vt_gen2_004b5298");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_static_initializers __asm__("DAT_004bc474");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern SdsNameListBlock *cxx_deferred_virtual_thunks __asm__("DAT_004bc478");
extern char str_vtable_function_entry_prefix[] __asm__("DAT_004b52a0");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
int __cdecl cxx_emit_virtual_table_entries(SdsNominalRecordCandidate *table_owner, SdsNominalRecordCandidate *record, SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count, int emit_entries) __asm__("FUN_0048d94e");

int __cdecl cxx_emit_virtual_table_entries(
        SdsNominalRecordCandidate *table_owner,
        SdsNominalRecordCandidate *record,
        SdsNominalRecordCandidate *base,
        SdsNominalRecordCandidate **visited,
        int *count,
        int emit_entries)
{
  SdsNominalRecordCandidate *primary_base_type;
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
  SdsNominalRecordCandidate *override_base;
  /* The original reuses [ebp-0x17c] for the saved count and the name length. */
  int saved_count_or_name_length;
  BOOL local_table;
  SdsTypeHeaderCandidate type_header;
  SdsClassLookupState lookup_state;
  __int16 member_scope_number;
  SdsNominalRecordCandidate *class_record;
  int offset_scratch;
  SdsTypeHeaderCandidate method_type;
  SdsNominalRecordCandidate *override_method;
  SdsNominalRecordCandidate *member_view;
  char saved_identifier[260];
  int scope_pushed;
  SdsNominalRecordCandidate *cursor;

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
    primary_base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18);
    next_slot = cxx_emit_virtual_table_entries(table_owner, primary_base_type, cursor, visited, count, emit_entries);
    *count = saved_count_or_name_length;
  }
  if ( emit_entries )
  {
    type_header.kind_qualifiers = 1;
    type_header.derivation_count = 2;
    type_header.derivation_table = cxx_default_function_derivation_table();
    type_header.derivation_index = -4;
    entry_type_size = backend_type_size_bytes(&type_header);
    cursor = cxx_find_unmarked_nonpure_virtual(table_owner);
    local_table = cursor == nullptr;
  }
  saved_count_or_name_length = *count;
  if ( saved_count_or_name_length && base )
    cxx_visit_base_once(base, visited, count);
  cursor = record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 'b' )
      break;
    member_view = cursor;
    if ( header_is_function(&cursor->type_header_18)
      && (member_view->flags_06 & 1) != 0
      && (unsigned __int16)*(_DWORD *)&member_view->flags_04 >= next_slot )
    {
      ++next_slot;
      lib_strcpy(saved_identifier, identifier_text);
      lib_strcpy(identifier_text, member_view->name_prefix_30);
      copy_words8((_DWORD *)&method_type, (const _DWORD *)&member_view->type_header_18);
      if ( cxx_resolve_virtual_override(table_owner, &override_method, &override_base, &method_type, visited, *count) == 1 && !emit_entries )
      {
        declaring_type_name = cxx_class_name_text(record);
        report_error_with_two_texts(str_virtual_function_is_amb, (int)declaring_type_name, (int)identifier_text);
      }
      lib_strcpy(identifier_text, saved_identifier);
      if ( emit_entries )
      {
        if ( !override_method )
          ccm_template_error(str_vt_gen_004b528c);
        saved_count_or_name_length = lib_strlen(identifier_text);
        if ( !(unsigned __int16)*(_DWORD *)&cursor->flags_04 )
        {
          cxx_append_identifier_component(str_vtbl);
          class_record = cxx_get_or_declare_vtable_symbol(table_owner, 1, &type_header);
          if ( local_table )
            class_record->flags_08 |= 1u;
          table_label = gensym(*nominal_record_label_slot(class_record));
          table_type_code = type_alignment(&type_header);
          add_data_space(4u, 0, table_type_code, 0, table_label);
          identifier_text[saved_count_or_name_length] = 0;
        }
        if ( (override_method->flags_06 & 0x40) != 0 )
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
            base_offset = cxx_base_offset(table_owner, base, &offset_scratch, nullptr);
          else
            base_offset = 0;
          if ( override_base )
            override_offset = cxx_base_offset(table_owner, override_base, &offset_scratch, nullptr);
          else
            override_offset = 0;
          this_adjustment = base_offset - override_offset;
          if ( override_base )
            class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&override_base->type_header_18);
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
            *(_WORD *)scope_stack_top = cxx_symbol_scope_id(lookup_state.scopes[0]);
            *(_WORD *)(scope_stack_top + 2) = 0;
          }
          class_record = cxx_find_or_declare_qualified_method(override_method, &lookup_state);
          if ( scope_pushed )
            scope_stack_top += 4;
          if ( class_record->record_class_14 == 8 && (BYTE1(class_record->flags_08) & 0x44) == 0x40 )
          {
            if ( scope_pushed )
              ccm_template_error(str_vt_gen2);
            append_symbol_to_block_list(class_record, &cxx_static_initializers);
            class_record->flags_08 |= 0x400u;
          }
          if ( this_adjustment )
          {
            member_scope_number = cxx_symbol_scope_id(class_record);
            ccm_create_internal_symbol((_DWORD *)&class_record, identifier_text, 82, 0);
            member_view = class_record;
            copy_words8((_DWORD *)&class_record->type_header_18, (const _DWORD *)&override_method->type_header_18);
            *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
            cxx_set_symbol_scope_id(member_view, member_scope_number);
            *(_DWORD *)&member_view->flags_04 = this_adjustment;
            member_view->flags_08 |= 1u;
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
