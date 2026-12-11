/* 00474afb parse_member_declarations (READ: a struct or union member list to "}": each declaration's specifiers and declarators, bit fields (declare_bit_field) and members (allocate_member_offset, add_member_symbol), the C++ class parts under opt_50; an empty one an error) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int cxx_base_classes __asm__("DAT_004bcc78");
extern int cxx_base_flags __asm__("DAT_004bcc80");
extern int __cdecl cxx_parse_base_classes(SdsNominalRecordCandidate *, int) __asm__("FUN_0041bbf0");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_base_class_illegal_for_union[] __asm__("s_base_class_illegal_for_union_004adf48");
extern char str_maximum_class_nesting_level_exce[] __asm__("s_maximum_class_nesting_level_exce_004adf68");
extern int cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNameListBlock *cxx_class_scopes[16] __asm__("DAT_004bcc90");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int cxx_class_flags __asm__("DAT_004bc3f8");
extern int cxx_pending_names __asm__("DAT_004bcc88");
extern int cxx_pending_names_count __asm__("DAT_004bcc8c");
extern int cxx_class_stack[16] __asm__("DAT_004bcc34");
extern int __cdecl cxx_member_access_specifier(int *) __asm__("FUN_00475c21");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int member_access_current __asm__("DAT_004bcc7c");
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _BYTE *) __asm__("FUN_00488640");
extern void __cdecl cxx_access_declaration(SdsNominalRecordCandidate *, int) __asm__("FUN_00401010");
extern char str_access_declaration_must_be_follo[] __asm__("s_access_declaration_must_be_follo_004adf90");
extern int next_token() __asm__("FUN_0041a750");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern int cxx_access_scope_found __asm__("DAT_004bc450");
extern int cxx_access_scope_kind __asm__("DAT_004bc448");
extern int cxx_access_scope_names[17] __asm__("DAT_004bc400");
extern int peek_token() __asm__("FUN_0041a8b7");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern int cxx_access_symbol __asm__("DAT_004bc44c");
extern int cxx_access_class __asm__("DAT_004bdc40");
extern int cxx_access_flags __asm__("DAT_004bdc3c");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *) __asm__("FUN_00431eb0");
extern int cxx_is_type_after_paren(void) __asm__("FUN_004327f9");
extern char str_invalid_storage_class_for_member[] __asm__("s_invalid_storage_class_for_member_004addf8");
extern char str_members_do_not_take_storage_clas[] __asm__("s_members_do_not_take_storage_clas_004addd0");
extern char member_storage_class __asm__("DAT_004bccd0");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_0041ceb1");
extern SdsNominalRecordCandidate * __cdecl cxx_add_friend(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00401282");
extern void __cdecl flush_bit_fields(SdsNominalRecordCandidate **first_member, int *byte_count,
                                     signed char *used_bits, int allocation_mode) __asm__("FUN_004410e0");
extern int allocation_size __asm__("DAT_004bdc20");
extern void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeaderCandidate *, SdsNameListBlock *const *, const short *) __asm__("FUN_0048bc20");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int cxx_destructor_seen __asm__("DAT_004bcc84");
extern int __cdecl make_tagged_type(int a1, int a2) __asm__("FUN_0045528d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl parse_declared_type(_DWORD *, int, int) __asm__("FUN_00437ce9");
extern char str_qualifier_not_allowed_in_me[] __asm__("s_'::'_qualifier_not_allowed_in_me_004adec0");
extern BOOL cxx_qualifier_allowed(void) __asm__("FUN_00475bce");
extern int __cdecl report_syntax_error(char *Source) __asm__("FUN_00418df8");
extern char str_skipping_garbage_004adfc4[] __asm__("s_skipping_garbage_004adfc4");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_members_cannot_be_functions[] __asm__("s_members_cannot_be_functions_004ade20");
extern char str_cannot_instantiate_abstract_clas[] __asm__("s_cannot_instantiate_abstract_clas_004a52c8");
extern BOOL __cdecl cxx_is_abstract_class(SdsTypeHeaderCandidate *, int) __asm__("FUN_0042fda1");
extern char str_decl_specifier_missing_for_non_f[] __asm__("s_decl-specifier_missing_for_non-f_004adef8");
extern char str_inline_applies_only_to_functio[] __asm__("s_'inline'_applies_only_to_functio_004a5b68");
extern char str_operator_applies_only_to_funct[] __asm__("s_'operator'_applies_only_to_funct_004a5b90");
extern char str_operator_new[] __asm__("s_operator_new_004ae000");
extern char str_operator_delete[] __asm__("s_operator_delete_004ae010");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern char str_virtual_applies_only_to_function[] __asm__("s_virtual_applies_only_to_function_004ae020");
extern char str_friend_applies_only_to_functions[] __asm__("s_friend_applies_only_to_functions_004ae044");
extern char str_union_may_not_have_static_data_m[] __asm__("s_union_may_not_have_static_data_m_004ae078");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_member_has_same_name_as_class[] __asm__("s_member_has_same_name_as_class_'%_004ade98");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl typedef_tag_type(_DWORD *a1, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042a96e");
extern char str_static_members_not_allowed_for_l[] __asm__("s_static_members_not_allowed_for_l_004ae0a0");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *a1, SdsTypeHeaderCandidate *a2, int a3) __asm__("FUN_004348a4");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern void __cdecl cxx_check_union_member(SdsTypeHeaderCandidate *) __asm__("FUN_0048c65a");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern _BYTE *__cdecl parse_nested(int a1, int a2) __asm__("FUN_00440ca1");
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern char str_field_width_must_be_positive[] __asm__("s_field_width_must_be_positive_004ae0f4");
extern char str_field_width_must_be_integral_con[] __asm__("s_field_width_must_be_integral_con_004ae0cc");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern int __cdecl report_error_with_value(char *Format, int) __asm__("FUN_00490090");
extern char str_field_width_must_be_less_than[] __asm__("s_field_width_must_be_less_than_%d_004ade70");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern char str_only_integer_and_unsigned_fields[] __asm__("s_only_integer_and_unsigned_fields_004ade40");
extern void __cdecl declare_bit_field(SdsNominalRecordCandidate **first_member, int *byte_count, signed char *used_bits,
                                      int allocation_mode, SdsNominalRecordCandidate *owner_record,
                                      SdsTypeHeaderCandidate *member_type, int width, int member_flags) __asm__("FUN_00441270");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern char str_union_may_not_have_virtual_funct[] __asm__("s_union_may_not_have_virtual_funct_004adfd8");
extern int __cdecl cxx_declare_member_function(char, char, SdsTypeHeaderCandidate *, int, int, char) __asm__("FUN_0041c061");
extern int unget_token() __asm__("FUN_0041a869");
extern int __cdecl expect_token(int a1) __asm__("FUN_0045519a");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern _DWORD __cdecl set_derivation_at(SdsTypeHeaderCandidate *, _DWORD, int, int) __asm__("FUN_0048587c");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl begin_parameter_scope(SdsNominalRecordCandidate *a1) __asm__("FUN_00437afd");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern void __cdecl cxx_complete_virtual_class_layout(SdsNominalRecordCandidate *) __asm__("FUN_0041d0d9");
extern SdsNominalRecordCandidate *__cdecl cxx_check_class_initialization(SdsNominalRecordCandidate *, int) __asm__("FUN_0042737c");
extern int cxx_class_pending_names __asm__("DAT_004bcc2c");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsTypeHeaderCandidate signed_char_type_header __asm__("DAT_004b4b48");
extern const char *__cdecl aggregate_kind_text(int allocation_mode) __asm__("FUN_00475b8c");
extern char str_invalid_empty[] __asm__("s_invalid_empty_%s_004ae114");
int __cdecl parse_member_declarations(int allocation_mode, SdsNominalRecordCandidate *struct_record, int friend_list, int private_by_default, int base_list) __asm__("FUN_00474afb");

int __cdecl parse_member_declarations(int allocation_mode, SdsNominalRecordCandidate *struct_record, int friend_list, int private_by_default, int base_list)
{
  _BYTE *field_width_expression; // eax
  int result; // eax
  const char *aggregate_text; // eax
  char *saved_identifier_text; // [esp+10h] [ebp-F0h]
  SdsTypeHeaderCandidate implicit_destructor_type; // [esp+14h] [ebp-ECh] BYREF
  int saved_lookup_pending; // [esp+1Ch] [ebp-E4h]
  int parameter_scope; // [esp+20h] [ebp-E0h]
  SdsTypeHeaderCandidate class_object_type;
  SdsNominalRecordCandidate *record_view; // [esp+2Ch] [ebp-D4h]
  SdsTypeHeaderCandidate source; // [esp+30h] [ebp-D0h] BYREF
  int scope_index; // [esp+38h] [ebp-C8h]
  SdsNameListBlock *saved_class_scopes[16]; // [esp+3Ch] [ebp-C4h] BYREF
  short saved_scope_counts[16]; // [esp+7Ch] [ebp-84h] BYREF
  SdsTypeHeaderCandidate destination; // [esp+9Ch] [ebp-64h] BYREF
  char *saved_operand_text; // [esp+A4h] [ebp-5Ch]
  int member_storage; // [esp+A8h] [ebp-58h] BYREF
  int inline_flag; // [esp+ACh] [ebp-54h] BYREF
  int member_access_flags; // [esp+B0h] [ebp-50h] BYREF
  int untyped_declarator; // [esp+B4h] [ebp-4Ch]
  int saved_base_classes; // [esp+B8h] [ebp-48h]
  int saved_base_flags; // [esp+BCh] [ebp-44h]
  SdsNominalRecordCandidate *pending_bit_fields; // [esp+C0h] [ebp-40h] BYREF
  int aggregate_kind; // [esp+C4h] [ebp-3Ch]
  int after_declarator_token; // [esp+C8h] [ebp-38h]
  int scratch_index; // [esp+CCh] [ebp-34h]
  int member_symbol; // [esp+D0h] [ebp-30h] BYREF
  SdsTypeHeaderCandidate member_type; // [esp+D4h] [ebp-2Ch] BYREF
  SdsNominalRecordCandidate *saved_class_record; // [esp+DCh] [ebp-24h]
  SdsTypeHeaderCandidate *type_header; // [esp+E0h] [ebp-20h]
  int created_symbol; // [esp+E4h] [ebp-1Ch]
  int saved_class_flags; // [esp+E8h] [ebp-18h]
  int field_width; // [esp+ECh] [ebp-14h]
  int member_offset; // [esp+F0h] [ebp-10h]
  signed char bit_field_bits[4]; // [esp+F4h] [ebp-Ch] BYREF
  int defines_type; // [esp+F8h] [ebp-8h]
  int saved_pending_names; // [esp+FCh] [ebp-4h]

  bit_field_bits[0] = 0;
  member_access_flags = 0;
  pending_bit_fields = 0;
  if ( opt_50_dialect )
  {
    saved_base_classes = cxx_base_classes;
    saved_base_flags = cxx_base_flags;
    if ( base_list )
    {
      cxx_base_classes = cxx_parse_base_classes(struct_record, private_by_default);
      if ( allocation_mode == 6 )
        ccm_raw_template_message(str_base_class_illegal_for_union);
    }
    else
    {
      cxx_base_flags = 0;
      cxx_base_classes = 0;
    }
    if ( (__int16)cxx_class_depth == 16 )
    {
      ccm_raw_template_message(str_maximum_class_nesting_level_exce);
      LOWORD(cxx_class_depth) = 15;
    }
    else if ( (_WORD)cxx_class_depth )
    {
      struct_record->flags_08 |= 0x2000u;
    }
    else
    {
      for ( scratch_index = 0; scratch_index < 16; ++scratch_index )
        cxx_class_scopes[scratch_index] = 0;
    }
    saved_class_record = cxx_current_class;
    saved_class_flags = cxx_class_flags;
    saved_pending_names = cxx_pending_names;
    cxx_current_class = struct_record;
    cxx_pending_names = 0;
    cxx_pending_names_count = 1;
    cxx_class_stack[(__int16)cxx_class_depth] = (int)struct_record;
    LOWORD(cxx_class_depth) = cxx_class_depth + 1;
    if ( private_by_default )
      member_access_flags = 2048;
    cxx_member_access_specifier(&member_access_flags);
  }
  while ( peek_token() != 40 )
  {
    if ( opt_50_dialect )
    {
      for ( scope_index = 0; scope_index < 16; ++scope_index )
      {
        saved_class_scopes[scope_index] = cxx_class_scopes[scope_index];
        if ( saved_class_scopes[scope_index] )
          saved_scope_counts[scope_index] = saved_class_scopes[scope_index]->count;
        else
          saved_scope_counts[scope_index] = 0;
      }
    }
    member_access_current = member_access_flags;
    defines_type = parse_type_specifiers(&destination, &member_storage, &inline_flag, nullptr);
    if ( opt_50_dialect
      && base_list
      && !(_BYTE)member_storage
      && !(_BYTE)inline_flag
      && (!destination.kind_qualifiers && identifier_pending && cxx_explicit_scope && LOWORD(name_lookup_cache[0])
       || destination.kind_qualifiers && cxx_access_scope_found && cxx_access_scope_kind && LOWORD(cxx_access_scope_names[0]) && peek_token() == 32) )
    {
      cxx_access_declaration(struct_record, member_access_flags);
      if ( next_token() != 32 )
        ccm_raw_template_message(str_access_declaration_must_be_follo);
      goto LABEL_192;
    }
    untyped_declarator = 0;
    if ( opt_50_dialect && cxx_access_scope_found && cxx_access_scope_kind )
      cxx_check_member_access((SdsNominalRecordCandidate *)cxx_access_symbol, 1, (SdsNominalRecordCandidate *)cxx_access_scope_names[SLOWORD(cxx_access_scope_names[0])], (SdsTypeHeaderCandidate *)cxx_access_class, cxx_access_flags, nullptr, 0);
    if ( opt_50_dialect
      && cxx_access_scope_found
      && !cxx_access_scope_kind
      && (!(_BYTE)member_storage || (char)member_storage == 89 || (char)member_storage == 126)
      && peek_token() == 13
      && !cxx_is_type_after_paren() )
    {
      identifier_pending = 1;
      cxx_explicit_scope = 0;
      cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(&cxx_class_depth));
      untyped_declarator = 1;
      destination.kind_qualifiers = 4;
      destination.derivation_count = 0;
      cxx_pop_matching_pending_name((SdsNameListBlock *)cxx_pending_names);
    }
    if ( !destination.kind_qualifiers && (!(_BYTE)member_storage || (char)member_storage == 126 || (char)member_storage == 115) )
    {
      if ( !opt_50_dialect )
        break;
      untyped_declarator = 1;
    }
    if ( (_BYTE)member_storage && (!opt_50_dialect || (char)member_storage != 89 && (char)member_storage != 92 && (char)member_storage != 115 && (char)member_storage != 126) )
    {
      ccm_raw_template_message(&str_invalid_storage_class_for_member[(str_members_do_not_take_storage_clas - str_invalid_storage_class_for_member) & ((opt_50_dialect != 0) - 1)]);
      LOBYTE(member_storage) = 0;
    }
    member_storage_class = member_storage;
    if ( !destination.kind_qualifiers )
      destination.kind_qualifiers = 4;
    if ( opt_50_dialect )
    {
      if ( (char)member_storage != 92 && !destination.derivation_count )
      {
        aggregate_kind = destination.kind_qualifiers & 0xF;
        if ( aggregate_kind == 10 || aggregate_kind == 12 || aggregate_kind == 9 )
        {
          if ( defines_type )
          {
            if ( (char)member_storage == 115 )
              ccm_raw_template_message(str_type_definition_not_allowed_in_t);
            else
              cxx_declare_nested_type(&destination, 0);
          }
          if ( peek_token() == 32 )
          {
            next_token();
            if ( aggregate_kind != 12 || (member_symbol = ccm_function_descriptor(&destination), *(_BYTE *)(member_symbol + 48)) )
            {
              if ( (char)member_storage == 115 )
                friend_list = (int)cxx_add_friend((SdsNominalRecordCandidate *)friend_list, &destination);
            }
            else
            {
              flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, 6);
              cxx_promote_anonymous_union_members(allocation_mode, (char)member_storage, &destination, saved_class_scopes, saved_scope_counts);
            }
            goto LABEL_192;
          }
        }
      }
    }
    while ( 1 )
    {
      if ( untyped_declarator && peek_token() == 41 )
      {
        ++untyped_declarator;
        cxx_destructor_seen = 1;
        next_token();
      }
      if ( (_BYTE)member_storage || untyped_declarator || peek_token() != 43 )
      {
        if ( untyped_declarator )
        {
          destination.kind_qualifiers = 4;
          destination.derivation_count = 0;
          if ( untyped_declarator == 1 && identifier_pending && !lib_strcmp(struct_record->name_prefix_30, &identifier_text) )
          {
            make_tagged_type((int)&destination, (int)struct_record);
            make_pointer_type(&destination, &destination);
          }
        }
        parse_declared_type(&destination, (int)&member_type, 1);
        if ( cxx_explicit_scope && (char)member_storage != 115 && !cxx_qualifier_allowed() )
          ccm_raw_template_message(str_qualifier_not_allowed_in_me);
        if ( !identifier_text )
        {
          if ( untyped_declarator )
          {
            report_syntax_error(str_skipping_garbage_004adfc4);
            goto LABEL_192;
          }
          goto LABEL_187;
        }
      }
      else
      {
        identifier_text = 0;
        copy_words8(&member_type, &destination);
      }
      if ( !header_is_function(&member_type) )
        goto LABEL_123;
      if ( !opt_50_dialect )
      {
        ccm_raw_template_message(str_members_cannot_be_functions);
LABEL_123:
        if ( opt_50_dialect && cxx_is_abstract_class(&member_type, 0) )
          ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
        if ( untyped_declarator )
          ccm_raw_template_message(str_decl_specifier_missing_for_non_f);
        if ( (_BYTE)inline_flag )
          ccm_raw_template_message(str_inline_applies_only_to_functio);
        if ( cxx_scope_qualifier )
        {
          ccm_raw_template_message(str_operator_applies_only_to_funct);
          if ( !lib_strcmp(&identifier_text, str_operator_new) || !lib_strcmp(&identifier_text, str_operator_delete) )
            identifier_text = 79;
        }
        if ( (char)member_storage == 126 )
          ccm_raw_template_message(str_virtual_applies_only_to_function);
        if ( (char)member_storage == 115 )
          ccm_raw_template_message(str_friend_applies_only_to_functions);
        if ( (char)member_storage == 89 && allocation_mode == 6 )
        {
          LOBYTE(member_storage) = 0;
          ccm_raw_template_message(str_union_may_not_have_static_data_m);
        }
        if ( (char)member_storage == 92 )
        {
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          if ( !lib_strcmp(struct_record->name_prefix_30, &identifier_text) )
            report_error_with_text(str_member_has_same_name_as_class, (int)&identifier_text);
          created_symbol = *ccm_create_internal_symbol(&member_symbol, &identifier_text, 99, 0);
          copy_words8((_DWORD *)(created_symbol + 24), &member_type);
          if ( typedef_tag_type((_DWORD *)member_symbol, &member_type) )
            copy_words8(&destination, &member_type);
          cxx_declare_nested_type(&member_type, 2);
          if ( member_access_flags )
            *(_DWORD *)(member_symbol + 8) |= member_access_flags;
        }
        else if ( (char)member_storage == 89 )
        {
          if ( !lib_strcmp(struct_record->name_prefix_30, &identifier_text) )
            report_error_with_text(str_member_has_same_name_as_class, (int)&identifier_text);
          if ( *(_WORD *)(scope_stack_top + 2) )
            ccm_raw_template_message(str_static_members_not_allowed_for_l);
          member_symbol = add_member_symbol(struct_record, &member_type, member_access_flags);
          *(_DWORD *)(member_symbol + 8) |= 0x2000000u;
        }
        else
        {
          scratch_index = type_base_code(&member_type);
          if ( scratch_index == 10 || scratch_index == 768 )
          {
            copy_words8(&source, &member_type);
            while ( scratch_index == 768 )
            {
              ccm_header_base_step(&source, &source);
              scratch_index = type_base_code(&source);
            }
            if ( scratch_index == 10 )
            {
              member_symbol = (int)complete_struct_descriptor(&source);
              created_symbol = member_symbol;
              if ( !*(_DWORD *)(member_symbol + 4) )
              {
                make_pointer_type(&member_type, &source);
                copy_words8(&member_type, &source);
              }
            }
            if ( opt_50_dialect && allocation_mode == 6 && type_base_code(&source) == 10 )
              cxx_check_union_member(&source);
          }
          after_declarator_token = peek_token();
          if ( after_declarator_token != 43 || allocation_mode == 6 )
            flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode);
          if ( after_declarator_token == 43 )
          {
            next_token();
            saved_operand_text = backend_save_operand_text(&identifier_text);
            field_width = 1;
            field_width_expression = parse_nested(1, 0);
            member_symbol = (int)decay_operand(field_width_expression);
            type_header = (SdsTypeHeaderCandidate *)member_symbol;
            if ( *(_BYTE *)(member_symbol + 10) == 8 && ccm_header_is_integer(type_header) )
            {
              if ( (int)type_header[3].derivation_table >= 0 )
                field_width = (int)type_header[3].derivation_table;
              else
                ccm_raw_template_message(str_field_width_must_be_positive);
            }
            else
            {
              ccm_raw_template_message(str_field_width_must_be_integral_con);
            }
            ccm_restore_diagnostic_text(&identifier_text, saved_operand_text);
            if ( 8 * int_type_width < field_width )
            {
              report_error_with_value(str_field_width_must_be_less_than, 8 * int_type_width);
              field_width = 1;
            }
            if ( !ccm_header_is_integer(&member_type) )
            {
              ccm_raw_template_message(str_only_integer_and_unsigned_fields);
              member_type.kind_qualifiers = 4;
              member_type.derivation_count = 0;
            }
            if ( (member_type.kind_qualifiers & 0xF) == 9 )
            {
              member_type.kind_qualifiers = 4;
              member_type.derivation_count = 0;
            }
            declare_bit_field(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode, struct_record, &member_type, field_width, member_access_flags);
          }
          else
          {
            member_offset = allocate_member_offset(&allocation_size, &member_type, allocation_mode, nullptr);
            member_symbol = add_member_symbol(struct_record, &member_type, member_access_flags);
            *(_DWORD *)(member_symbol + 4) = member_offset;
          }
        }
        goto LABEL_187;
      }
      if ( cxx_is_abstract_class(&member_type, 1) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( (char)member_storage == 92 )
      {
        mark_parameters(&member_type);
        goto LABEL_123;
      }
      if ( (char)member_storage == 126 && allocation_mode == 6 )
      {
        ccm_raw_template_message(str_union_may_not_have_virtual_funct);
        LOBYTE(member_storage) = 0;
      }
      if ( cxx_declare_member_function(member_storage, inline_flag, &member_type, untyped_declarator, member_access_flags, 1) )
        break;
      if ( untyped_declarator == 2 )
        untyped_declarator = 1;
LABEL_187:
      if ( next_token() != 44 )
      {
        if ( identifier_pending )
          identifier_pending = 0;
        else
          unget_token();
        expect_token(32);
        goto LABEL_192;
      }
    }
    if ( next_token() != 32 )
      unget_token();
LABEL_192:
    if ( opt_50_dialect )
      cxx_member_access_specifier(&member_access_flags);
  }
  flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode);
  result = opt_50_dialect;
  if ( opt_50_dialect )
  {
    record_view = struct_record;
    if ( (struct_record->record_class_14 == 116 || record_view->record_class_14 == 118) && (record_view->flags_08 & 0x400) == 0 )
    {
      /* 00475983–004759c6 constructs one header at [ebp-0xdc]. */
      class_object_type.kind_qualifiers = struct_record->record_class_14 == 116 ? 10 : 12;
      class_object_type.derivation_count = 0;
      class_object_type.derivation_index = 0;
      allocate_derivation_table((_DWORD *)&class_object_type.derivation_table, 1);
      set_derivation_at(&class_object_type, 0, 0, (int)struct_record);
      if ( cxx_type_needs_destruction(&class_object_type) )
      {
        saved_lookup_pending = cxx_lookup_pending;
        cxx_lookup_pending = 1;
        saved_identifier_text = backend_save_operand_text(&identifier_text);
        lib_strcpy(&identifier_text, struct_record->name_prefix_30);
        parameter_scope = begin_parameter_scope(struct_record);
        cxx_scope_qualifier = 0;
        implicit_destructor_type.kind_qualifiers = 1;
        implicit_destructor_type.derivation_count = 1;
        implicit_destructor_type.derivation_index = 0;
        allocate_derivation_table(&implicit_destructor_type.derivation_table, 1);
        set_derivation_at(&implicit_destructor_type, 0, 2, parameter_scope);
        cxx_declare_member_function(0, 0, &implicit_destructor_type, 2, 0, 0);
        ccm_restore_diagnostic_text(&identifier_text, saved_identifier_text);
        cxx_lookup_pending = saved_lookup_pending;
      }
    }
    if ( cxx_base_classes || base_list )
      cxx_complete_virtual_class_layout(struct_record);
    cxx_check_class_initialization(struct_record, 1);
    cxx_current_class = saved_class_record;
    LOWORD(cxx_class_depth) = cxx_class_depth - 1;
    cxx_class_flags = saved_class_flags;
    cxx_base_classes = saved_base_classes;
    cxx_base_flags = saved_base_flags;
    cxx_class_pending_names = cxx_pending_names;
    cxx_pending_names = saved_pending_names;
    result = (__int16)cxx_class_depth;
    if ( !(_WORD)cxx_class_depth )
      cxx_pending_names_count = 0;
  }
  if ( !allocation_size )
  {
    if ( opt_50_dialect )
    {
      result = backend_type_size_bytes(&signed_char_type_header);
      allocation_size = result;
    }
    else
    {
      aggregate_text = aggregate_kind_text(allocation_mode);
      return report_error_with_text(str_invalid_empty, (int)aggregate_text);
    }
  }
  return result;
}
