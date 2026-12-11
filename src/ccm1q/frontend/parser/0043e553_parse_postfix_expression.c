/* 0043e553 parse_postfix_expression (READ: the primaries (identifiers, constants, strings, casts, parentheses) and postfix operators (calls, [], ., ->, ++, --) of parse_unary's default case) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int next_token(void) __asm__("FUN_0041a750");
extern char identifier_text __asm__("DAT_004be4e0");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern int copy_token_name(void) __asm__("FUN_0041a8da");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int cxx_type_name_follows(void) __asm__("FUN_00432c27");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern _DWORD __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, char *, char *, _DWORD) __asm__("FUN_00488640");
extern char str_storage_class_invalid_in_type_na[] __asm__("s_storage_class_invalid_in_type_na_004a65f0");
extern _DWORD __cdecl parse_comma_expression(int, _BYTE *) __asm__("FUN_004410b1");
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int __cdecl cxx_call_operator(SdsNodeCandidate **, _BYTE *) __asm__("FUN_00464f1b");
extern _DWORD __cdecl apply_pending_indirection(SdsTypeHeaderCandidate *, _BYTE *) __asm__("FUN_004405c0");
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern char str_expected_function_to_left_of_par[] __asm__("s_expected_function_to_left_of_par_004a66d8");
extern int __cdecl unget_token(void) __asm__("FUN_0041a869");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int cxx_call_object __asm__("DAT_004bd6c4");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern int cxx_call_object_flags __asm__("DAT_004bd6c8");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern _DWORD __cdecl parse_expression(int) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_00415752");
extern SdsNodeCandidate *__cdecl cxx_resolve_call(SdsTypeHeaderCandidate *function_type, SdsNodeCandidate *arguments, SdsNodeCandidate *leading_argument) __asm__("FUN_004163d5");
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern void __cdecl cxx_after_call(SdsNodeCandidate **) __asm__("FUN_00416470");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern int frame_object_bytes __asm__("DAT_004bd6bc");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern int __cdecl cxx_resolve_binary_operator(int, SdsNodeCandidate **, _BYTE *, SdsNodeCandidate **) __asm__("FUN_0046468b");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern _DWORD __cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern int __cdecl cxx_resolve_unary_operator(int, SdsNodeCandidate **, _BYTE *, int) __asm__("FUN_0046449a");
extern void __cdecl cxx_report_bad_member_access(SdsTypeHeaderCandidate *) __asm__("FUN_0043ac8e");
extern char str_structure_pointer_should_precede[] __asm__("s_structure_pointer_should_precede_004a6670");
extern char str_structure_should_precede_member[] __asm__("s_structure_should_precede_.member_004a6648");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern char str_need_member_after_or[] __asm__("s_need_member_after_._or_->_004a66a0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_member(int, SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate **, int *) __asm__("FUN_0045b392");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern _DWORD __cdecl find_member_record(SdsNominalRecordCandidate *cursor) __asm__("FUN_0047b7fc");
extern SdsNodeCandidate * __cdecl cxx_member_fallback(SdsNodeCandidate *) __asm__("FUN_0043ac1b");
extern _DWORD __cdecl describe_type_text(SdsTypeHeaderCandidate *) __asm__("FUN_00474ab0");
extern int __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_has_no_member[] __asm__("s_%s_has_no_member_'%s'_004a66c0");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern char str_type_name_invalid_in_expression[] __asm__("s_type_name_invalid_in_expression_004a6800");
extern int __cdecl cxx_type_name_expression(SdsNodeCandidate **result, int token, SdsNominalRecordCandidate *type_name, int parser_flags) __asm__("FUN_0042d495");
extern _DWORD __cdecl cxx_reference_to_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042fe27");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void *__cdecl cxx_push_class_scope(void *, SdsNominalRecordCandidate *) __asm__("FUN_0042efbb");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *) __asm__("FUN_0042f21e");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int cxx_name_context __asm__("DAT_004bdbc4");
extern _DWORD __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int, _DWORD) __asm__("FUN_00434dc5");
extern int __cdecl make_register_node(int, _DWORD *) __asm__("FUN_00455541");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern _DWORD __cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern int cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern SdsNodeCandidate *__cdecl cxx_static_member_value(SdsNominalRecordCandidate *member) __asm__("FUN_0045c0de");
extern int __cdecl ccm_template_diagnostic(char *Format, int) __asm__("FUN_00492fa0");
extern char str_primary_004a67f0[] __asm__("s_primary_'%s'_004a67f0");
extern _DWORD __cdecl make_symbol_reference(int, SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_0043e392");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char *symbol_use_limit_message __asm__("DAT_004bd6cc");
extern int symbol_use_limit_active __asm__("DAT_004bd6d0");
extern __int16 symbol_use_limit_position __asm__("DAT_004bd6d4");
extern SdsNodeCandidate *__cdecl cxx_anonymous_union_member_expression(const SdsNominalRecordCandidate *) __asm__("FUN_0048c4b1");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_primary_004a6820[] __asm__("s_primary_%d_004a6820");
extern int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner) __asm__("FUN_0045bf99");
extern SdsNodeCandidate *__cdecl cxx_adjust_member_object(SdsNodeCandidate *, unsigned int *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0045b736");
extern _DWORD __cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_00485e81");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern _DWORD __cdecl make_member_offset_constant(int, SdsTypeHeaderCandidate *source) __asm__("FUN_004553f3");
extern _DWORD __cdecl make_increment(int, _DWORD, int) __asm__("FUN_0048b8e7");
extern _DWORD __cdecl parse_declared_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_00437ce9");
extern _DWORD __cdecl parse_unary_value(int) __asm__("FUN_004405fd");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern SdsNominalRecordCandidate *__cdecl cxx_lookup_name(int, int, SdsClassLookupState *, SdsTypeHeaderCandidate **, int *) __asm__("FUN_0042c82a");
extern SdsNominalRecordCandidate *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags) __asm__("FUN_00414b97");
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **) __asm__("FUN_00431d90");
extern int cxx_pending_names __asm__("DAT_004bcc88");
extern int cxx_pending_names_count __asm__("DAT_004bcc8c");
extern int __cdecl cxx_validate_implicit_member_object(SdsNominalRecordCandidate *) __asm__("FUN_0045b2b0");
extern char str_not_followed_by_identifier[] __asm__("s_::_not_followed_by_identifier_004a5288");
extern int implicit_function_derivations(void) __asm__("FUN_004395d0");
extern char str_undeclared_symbol[] __asm__("s_undeclared_symbol_'%s'_004a65d8");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
extern int current_block_scope __asm__("DAT_004be878");
extern int peek_token(void) __asm__("FUN_0041a8b7");
extern int char_kind_code __asm__("DAT_004b4b3c");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _DWORD __cdecl new_valued_label_symbol(int, char) __asm__("FUN_00454e17");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern _DWORD __cdecl emit_string_data(int, int, int, _DWORD) __asm__("FUN_00409c39");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern void begin_char_constant(void) __asm__("FUN_0041aaad");
extern _DWORD __cdecl next_char_constant_char(char *) __asm__("FUN_0041ab29");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern char str_invalid_character_value[] __asm__("s_invalid_character_value_004a682c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int copy_number_token_text(void) __asm__("FUN_0041a9bd");
extern char identifier_text_second __asm__("DAT_004be4e1");
extern _DWORD __cdecl convert_decimal_double(SdsDerivationEntryCandidate **, char **, int) __asm__("FUN_00492fd0");
extern char str_constant_invalid_or_overflow[] __asm__("s_%s:_constant_invalid_or_overflow_004a6708");
extern BOOL __cdecl double_is_infinite(const unsigned int *) __asm__("FUN_0048f8b1");
extern BOOL __cdecl double_is_denormal(const unsigned int *) __asm__("FUN_0048f8ef");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern _DWORD __cdecl ascii_lower(_DWORD) __asm__("FUN_004925d0");
extern char ccm_digit_values[256] __asm__("DAT_004becc0");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern char str_this_illegal_outside_nonstatic[] __asm__("s_'this'_illegal_outside_nonstatic_004a67bc");
extern int __cdecl report_syntax_error(char *Source) __asm__("FUN_00418df8");
extern char str_invalid_expression[] __asm__("s_invalid_expression_004a6844");
SdsTypeHeaderCandidate *__cdecl parse_postfix_expression(int parse_flags, _BYTE *pending_indirection, int after_scope_operator) __asm__("FUN_0043e553");

SdsTypeHeaderCandidate *__cdecl parse_postfix_expression(int parse_flags, _BYTE *pending_indirection, int after_scope_operator)
{
  unsigned int cxx_class_descriptor; // eax
  _BYTE *this_object_node; // eax
  SdsNodeCandidate *cast_operand; // eax
  int string_label_id; // eax
  int string_alignment; // eax
  int increment_operand; // eax
  int decrement_operand; // eax
  SdsNodeCandidate *subscript_base; // eax
  SdsNodeCandidate *subscript_sum; // eax
  SdsTypeHeaderCandidate *cxx_address_operand; // eax
  int address_operand; // eax
  _BYTE *arrow_operand; // eax
  SdsTypeDescriptorCandidate *member_struct_descriptor; // eax
  int type_description; // eax
  SdsTypeDescriptorCandidate *cxx_member_descriptor; // eax
  SdsNodeCandidate *offset_constant; // eax
  SdsNodeCandidate *member_sum; // eax
  _BYTE *call_operand; // eax
  _BYTE *argument_list; // eax
  int call_result_class; // eax
  int string_label_number; // [esp-8h] [ebp-120h]
  SdsNodeCandidate *subscript_index; // [esp-4h] [ebp-11Ch]
  SdsTypeHeaderCandidate *cxx_member_scope; // [esp-4h] [ebp-11Ch]
  SdsTypeHeaderCandidate char_constant_type; // [esp+38h] [ebp-E0h] BYREF
  SdsTypeHeaderCandidate target_type; // [esp+40h] [ebp-D8h] BYREF
  int char_count; // [esp+48h] [ebp-D0h]
  int char_value; // [esp+4Ch] [ebp-CCh]
  int char_bits; // [esp+50h] [ebp-C8h]
  char *number_end; // [esp+54h] [ebp-C4h] BYREF
  int shadowing_symbol; // [esp+58h] [ebp-C0h]
  int string_data_label; // [esp+5Ch] [ebp-BCh]
  SdsTypeHeaderCandidate *cxx_scope_symbol; // [esp+60h] [ebp-B8h] BYREF
  char type_storage_flag_2[4]; // [esp+64h] [ebp-B4h] BYREF
  char char_constant_end[4]; // [esp+68h] [ebp-B0h] BYREF
  SdsTypeHeaderCandidate *cxx_descriptor; // [esp+6Ch] [ebp-ACh]
  int cxx_scope_flags; // [esp+70h] [ebp-A8h] BYREF
  int cxx_call_flags; // [esp+74h] [ebp-A4h]
  SdsTypeHeaderCandidate *source; // [esp+78h] [ebp-A0h] BYREF
  _BYTE cxx_saved_lookup[68]; // [esp+7Ch] [ebp-9Ch] BYREF
  int token; // [esp+C0h] [ebp-58h]
  BOOL (__cdecl *fits_test)(int, int); // [esp+C4h] [ebp-54h]
  int cxx_overload_symbol; // [esp+C8h] [ebp-50h]
  int inner_flags; // [esp+CCh] [ebp-4Ch]
  BOOL is_hex_constant; // [esp+D0h] [ebp-48h]
  SdsTypeHeaderCandidate destination; // [esp+D4h] [ebp-44h] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+DCh] [ebp-3Ch]
  SdsTypeHeaderCandidate member_type; // [esp+E0h] [ebp-38h] BYREF
  int requires_nonregister_path; // [esp+E8h] [ebp-30h] BYREF
  int suffix_char; // [esp+ECh] [ebp-2Ch]
  int symbol_record; // [esp+F0h] [ebp-28h]
  SdsNodeCandidate *second; // [esp+F4h] [ebp-24h] BYREF
  int constant_kind; // [esp+F8h] [ebp-20h]
  int digit_value; // [esp+FCh] [ebp-1Ch]
  int found_symbol; // [esp+100h] [ebp-18h] BYREF
  int member_offset; // [esp+104h] [ebp-14h] BYREF
  int cxx_call_scope_explicit; // [esp+108h] [ebp-10h]
  char *text_cursor; // [esp+10Ch] [ebp-Ch]
  char type_storage_flag_1[4]; // [esp+110h] [ebp-8h] BYREF
  SdsTypeHeaderCandidate *call_object_value; // [esp+114h] [ebp-4h]

  *pending_indirection = 0;
  if ( (parse_flags & 1) != 0 )
  {
    identifier_pending = 0;
    if ( identifier_text )
      token = 57;
    else
      token = next_token();
  }
  else
  {
    cxx_lookup_pending = 0;
    cxx_scope_qualifier = 0;
    LOWORD(name_lookup_cache[0]) = -1;
    if ( after_scope_operator )
    {
      token = 53;
    }
    else
    {
      token = next_token();
      if ( token == 57 )
        copy_token_name();
    }
  }
  inner_flags = parse_flags & 4;
  cxx_overload_symbol = 0;
  switch ( token )
  {
    case 13:
      if ( opt_50_dialect && !cxx_type_name_follows() )
        goto LABEL_167;
      if ( parse_type_specifiers(&destination, type_storage_flag_1, type_storage_flag_2, 0) && opt_50_dialect )
        ccm_raw_template_message(str_type_definition_not_allowed_in_t);
      if ( type_storage_flag_1[0] || type_storage_flag_2[0] )
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);
      if ( !destination.kind_qualifiers )
      {
LABEL_167:
        if ( identifier_pending )
          source = (SdsTypeHeaderCandidate *)parse_comma_expression(inner_flags | 1, pending_indirection);
        else
          source = (SdsTypeHeaderCandidate *)parse_comma_expression(inner_flags, pending_indirection);
        expect_token(14);
        type_header = source;
        if ( LOBYTE(source[1].derivation_index) == 72 || LOBYTE(type_header[1].derivation_index) == 74 )
          type_header[4].derivation_table = (SdsDerivationEntryCandidate *)1;
LABEL_191:
        if ( (parse_flags & 0x10) != 0 )
          return source;
        call_object_value = nullptr;
        cxx_call_flags = 0;
        cxx_call_scope_explicit = 0;
        while ( 1 )
        {
          token = next_token();
          switch ( token )
          {
            case 13:
              if ( opt_50_dialect && cxx_call_operator((SdsNodeCandidate **)&source, pending_indirection) )
                goto LABEL_309;
              call_operand = (_BYTE *)apply_pending_indirection(source, pending_indirection);
              source = (SdsTypeHeaderCandidate *)decay_operand(call_operand);
              type_header = source;
              if ( !header_is_pointer(source) && !derivation_has_kind16(type_header)
                || (ccm_header_base_step(type_header, &destination), !header_is_function(&destination)) )
              {
                ccm_raw_template_message(str_expected_function_to_left_of_par);
                unget_token();
                return (SdsTypeHeaderCandidate *)make_int_constant(0);
              }
              if ( LOBYTE(type_header[1].derivation_index) == 12 || LOBYTE(type_header[1].derivation_index) == 13 )
                found_symbol = (int)type_header[3].derivation_table;
              else
                found_symbol = 0;
              if ( opt_50_dialect && !found_symbol && derivation_has_kind16(type_header) )
              {
                make_pointer_type(&destination, source);
                call_object_value = (SdsTypeHeaderCandidate *)cxx_call_object;
                cxx_call_flags = 0;
                cxx_call_scope_explicit = 0;
              }
              source = (SdsTypeHeaderCandidate *)make_indirection(source);
              if ( opt_50_dialect )
              {
                if ( found_symbol )
                {
                  cxx_copy_lookup_state((void *)(cxx_saved_lookup), (const void *)(name_lookup_cache));
                  if ( cxx_explicit_scope )
                  {
                    if ( !cxx_call_scope_explicit )
                    {
                      call_object_value = (SdsTypeHeaderCandidate *)cxx_call_object;
                      cxx_call_flags = cxx_call_object_flags;
                      cxx_call_scope_explicit = 1;
                    }
                  }
                }
              }
              if ( next_token() == 14 )
              {
                second = nullptr;
              }
              else
              {
                unget_token();
                argument_list = (_BYTE *)parse_expression(inner_flags | 2);
                second = (SdsNodeCandidate *)decay_operand(argument_list);
                expect_token(14);
              }
              if ( opt_50_dialect )
              {
                if ( found_symbol )
                {
                  if ( !call_object_value )
                    cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_saved_lookup));
                  if ( *(_BYTE *)(found_symbol + 20) != 98 && cxx_overload_symbol )
                    found_symbol = cxx_overload_symbol;
                  second = (SdsNodeCandidate *)cxx_resolve_member_call((SdsNominalRecordCandidate **)&found_symbol, source, second, (SdsNodeCandidate *)call_object_value, (SdsNominalRecordCandidate *)cxx_call_flags, cxx_call_scope_explicit != 0);
                }
                else
                {
                  second = (SdsNodeCandidate *)cxx_resolve_call(source, second, (SdsNodeCandidate *)call_object_value);
                }
              }
              diagnostic_function_symbol = found_symbol;
              source = (SdsTypeHeaderCandidate *)bcall(second, (SdsNodeCandidate *)source);
              if ( opt_50_dialect )
                cxx_after_call((SdsNodeCandidate **)&source);
              if ( !header_is_void(source) )
              {
                call_result_class = backend_type_class(source);
                backend_select_result_rule(call_result_class, &requires_nonregister_path);
                if ( requires_nonregister_path )
                  frame_object_bytes += backend_type_size_bytes(source);
              }
              cxx_call_object = 0;
              cxx_call_object_flags = 0;
LABEL_309:
              cxx_overload_symbol = 0;
              break;
            case 15:
              *(_WORD *)&source[1].kind_qualifiers &= ~0x100u;
              second = (SdsNodeCandidate *)parse_expression(inner_flags);
              if ( !opt_50_dialect || !cxx_resolve_binary_operator(token, (SdsNodeCandidate **)&source, pending_indirection, &second) )
              {
                subscript_index = second;
                subscript_base = (SdsNodeCandidate *)apply_pending_indirection(source, pending_indirection);
                subscript_sum = ccm1q_construct_72(subscript_base, subscript_index);
                source = (SdsTypeHeaderCandidate *)make_indirection(subscript_sum);
              }
              expect_token(16);
              goto LABEL_309;
            case 29:
              if ( opt_50_dialect )
              {
                cxx_address_operand = (SdsTypeHeaderCandidate *)apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeaderCandidate *)cxx_member_address((SdsNodeCandidate *)cxx_address_operand);
              }
              else
              {
                address_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeaderCandidate *)make_address_of_function(address_operand);
              }
              goto LABEL_211;
            case 31:
              *(_WORD *)&source[1].kind_qualifiers &= ~0x100u;
              if ( opt_50_dialect )
              {
                while ( cxx_resolve_unary_operator(token, (SdsNodeCandidate **)&source, pending_indirection, 0) )
                  ;
              }
              arrow_operand = (_BYTE *)apply_pending_indirection(source, pending_indirection);
              source = (SdsTypeHeaderCandidate *)decay_operand(arrow_operand);
LABEL_211:
              type_header = source;
              if ( !header_is_pointer(source)
                || derivation_kind_at(type_header, 1)
                || (type_header->kind_qualifiers & 0xF) != 0xA && (type_header->kind_qualifiers & 0xF) != 0xC )
              {
                if ( opt_50_dialect && token == 31 && header_is_pointer(type_header) )
                {
                  cxx_report_bad_member_access(source);
                  source = (SdsTypeHeaderCandidate *)make_int_constant(0);
                }
                else
                {
                  ccm_raw_template_message(&str_structure_pointer_should_precede[(str_structure_should_precede_member - str_structure_pointer_should_precede) & ((token == 31) - 1)]);
                  if ( next_token() == 57 )
                    copy_token_name();
                  else
                    unget_token();
                  source = (SdsTypeHeaderCandidate *)make_int_constant(0);
                }
                goto LABEL_309;
              }
              token = next_token();
              if ( token != 57 && (!opt_50_dialect || token != 118 && token != 41) )
              {
                ccm_raw_template_message(str_need_member_after_or);
                unget_token();
                source = (SdsTypeHeaderCandidate *)make_int_constant(0);
                goto LABEL_309;
              }
              if ( token == 57 )
                copy_token_name();
              ccm_header_base_step(type_header, &destination);
              if ( opt_50_dialect )
              {
                found_symbol = (int)cxx_find_member(token, &destination, &cxx_scope_symbol, &cxx_scope_flags);
              }
              else
              {
                member_struct_descriptor = complete_struct_descriptor(&destination);
                found_symbol = find_member_record((SdsNominalRecordCandidate *)member_struct_descriptor);
              }
              if ( !found_symbol )
              {
                if ( opt_50_dialect && cxx_lookup_pending )
                {
                  source = (SdsTypeHeaderCandidate *)cxx_member_fallback((SdsNodeCandidate *)source);
                }
                else
                {
                  type_description = describe_type_text(&destination);
                  report_error_with_two_texts(str_has_no_member, type_description, (int)&identifier_text);
                  source = (SdsTypeHeaderCandidate *)make_int_constant(0);
                }
                goto LABEL_309;
              }
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              if ( !opt_50_dialect )
                goto LABEL_253;
              cxx_check_member_access((SdsNominalRecordCandidate *)found_symbol, cxx_explicit_scope, (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])], (SdsTypeHeaderCandidate *)cxx_scope_symbol, cxx_scope_flags, source, 0);
              symbol_record = found_symbol;
              if ( *(_BYTE *)(found_symbol + 20) == 99
                || *(_BYTE *)(symbol_record + 20) == 116
                || *(_BYTE *)(symbol_record + 20) == 118
                || *(_BYTE *)(symbol_record + 20) == 120 )
              {
LABEL_84:
                if ( !opt_50_dialect || !cxx_type_name_expression((SdsNodeCandidate **)&source, 57, (SdsNominalRecordCandidate *)found_symbol, inner_flags) )
                {
                  ccm_raw_template_message(str_type_name_invalid_in_expression);
                  source = (SdsTypeHeaderCandidate *)make_int_constant(0);
                }
LABEL_89:
                if ( opt_50_dialect )
                {
                  if ( *pending_indirection )
                  {
                    ccm_header_base_step(source, &destination);
                    if ( derivation_has_kind8(&destination) )
                    {
                      source = (SdsTypeHeaderCandidate *)make_indirection(source);
                      type_header = source;
                      cxx_reference_to_pointer_type(source, source);
                    }
                  }
                }
                goto LABEL_191;
              }
              if ( (*(_BYTE *)(symbol_record + 9) & 4) != 0 )
                goto LABEL_74;
              if ( (*(_BYTE *)(symbol_record + 11) & 2) != 0 && !header_is_function((SdsTypeHeaderCandidate *)(symbol_record + 24)) )
              {
                LOWORD(name_lookup_cache[0]) = 0;
                if ( cxx_scope_symbol )
                  cxx_descriptor = (SdsTypeHeaderCandidate *)ccm_function_descriptor(cxx_scope_symbol + 3);
                else
                  cxx_descriptor = (SdsTypeHeaderCandidate *)struct_descriptor(&destination);
                cxx_push_class_scope(name_lookup_cache, (SdsNominalRecordCandidate *)cxx_descriptor);
LABEL_47:
                cxx_prefix_scope_to_identifier((const SdsClassLookupState *)name_lookup_cache);
                copy_words8(&destination, (_DWORD *)(found_symbol + 24));
                found_symbol = ccm_find_internal_symbol(*(_WORD *)(cxx_name_context + 16) == 0 ? 0 : 4);
                if ( !found_symbol || *(_BYTE *)(found_symbol + 20) != 103 )
                {
                  if ( found_symbol )
                    copy_words8(&destination, (_DWORD *)(found_symbol + 24));
                  found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 1);
                }
LABEL_52:
                symbol_record = found_symbol;
                switch ( *(_BYTE *)(found_symbol + 20) )
                {
                  case 1:
                  case 8:
                  case 0x10:
                    goto LABEL_81;
                  case 0x60:
                    goto LABEL_54;
                  case 0x61:
                    symbol_record = found_symbol;
                    *(_DWORD *)(found_symbol + 8) |= 2u;
                    source = (SdsTypeHeaderCandidate *)make_register_node(*(_DWORD *)(symbol_record + 4), (_DWORD *)(symbol_record + 24));
                    goto LABEL_89;
                  case 0x62:
                    if ( !opt_50_dialect || (*(_BYTE *)(symbol_record + 9) & 4) != 0 )
                    {
                      if ( opt_50_dialect && LOWORD(name_lookup_cache[0]) )
                      {
                        cxx_check_member_access(
                          (SdsNominalRecordCandidate *)found_symbol,
                          cxx_explicit_scope,
                          (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])],
                          (SdsTypeHeaderCandidate *)cxx_scope_symbol,
                          cxx_scope_flags,
                          nullptr,
                          0);
                        symbol_record = found_symbol;
                      }
LABEL_74:
                      copy_words8(&destination, (_DWORD *)(symbol_record + 24));
                      source = (SdsTypeHeaderCandidate *)make_typed_constant(*(_DWORD *)(symbol_record + 4), int_type_header);
                      type_header = source;
                      if ( opt_50_dialect )
                      {
                        copy_words8(type_header, &destination);
                      }
                      else
                      {
                        type_header->kind_qualifiers = 4;
                        type_header->derivation_count = 0;
                      }
                      normalize_constant((SdsNodeCandidate *)type_header);
                      goto LABEL_89;
                    }
                    if ( !cxx_explicit_scope
                      && (__int16)cxx_class_depth == SLOWORD(name_lookup_cache[0])
                      && (cxx_descriptor = (SdsTypeHeaderCandidate *)cxx_this_symbol()) != nullptr )
                    {
                      ccm_header_base_step(cxx_descriptor + 3, &destination);
                      this_object_node = (_BYTE *)make_variable_node(cxx_descriptor);
                      source = (SdsTypeHeaderCandidate *)make_indirection(this_object_node);
                    }
                    else
                    {
                      source = nullptr;
                    }
                    cxx_check_member_access(
                      (SdsNominalRecordCandidate *)found_symbol,
                      cxx_explicit_scope,
                      (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])],
                      (SdsTypeHeaderCandidate *)cxx_scope_symbol,
                      cxx_scope_flags,
                      source,
                      1);
                    if ( cxx_explicit_scope )
                    {
                      source = (SdsTypeHeaderCandidate *)cxx_static_member_value((SdsNominalRecordCandidate *)found_symbol);
                      goto LABEL_89;
                    }
                    break;
                  case 0x63:
                  case 0x74:
                  case 0x76:
                  case 0x78:
                    goto LABEL_84;
                  case 0x64:
                    cxx_overload_symbol = found_symbol;
                    found_symbol = ccm_find_internal_symbol(16);
                    if ( !found_symbol )
                      ccm_template_diagnostic(str_primary_004a67f0, (int)&identifier_text);
                    symbol_record = found_symbol;
LABEL_81:
                    if ( !opt_50_dialect || (*(_BYTE *)(symbol_record + 9) & 0x20) == 0 )
                      goto LABEL_83;
                    goto LABEL_59;
                  case 0x67:
                    if ( (*(_BYTE *)(symbol_record + 8) & 1) != 0 )
                    {
LABEL_83:
                      copy_words8(&destination, (_DWORD *)(symbol_record + 24));
                      source = (SdsTypeHeaderCandidate *)make_symbol_reference(found_symbol, &destination, 0);
                      *pending_indirection = 1;
                    }
                    else
                    {
LABEL_54:
                      if ( symbol_use_limit_active && *(unsigned __int16 *)(symbol_record + 16) < (int)(unsigned __int16)symbol_use_limit_position )
                        report_error_with_text(symbol_use_limit_message, (int)&identifier_text);
                      if ( opt_50_dialect && (*(_BYTE *)(symbol_record + 9) & 0x20) != 0 )
                      {
LABEL_59:
                        source = (SdsTypeHeaderCandidate *)cxx_anonymous_union_member_expression((SdsNominalRecordCandidate *)found_symbol);
                      }
                      else
                      {
                        *(_DWORD *)(found_symbol + 8) |= 2u;
                        source = (SdsTypeHeaderCandidate *)make_variable_node(found_symbol);
                        *pending_indirection = 1;
                      }
                    }
                    goto LABEL_89;
                  default:
                    ccm1q_table_failure(str_primary_004a6820, *(char *)(symbol_record + 20));
                    goto LABEL_89;
                }
              }
LABEL_253:
              if ( opt_50_dialect && header_is_function((SdsTypeHeaderCandidate *)(found_symbol + 24)) )
              {
                call_object_value = source;
                cxx_call_flags = (int)cxx_scope_symbol;
                cxx_call_scope_explicit = cxx_explicit_scope;
                if ( cxx_scope_symbol )
                {
                  cxx_descriptor = (SdsTypeHeaderCandidate *)ccm_function_descriptor(cxx_scope_symbol + 3);
                }
                else if ( source )
                {
                  cxx_descriptor = (SdsTypeHeaderCandidate *)struct_descriptor(&destination);
                }
                else
                {
                  cxx_descriptor = (SdsTypeHeaderCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])];
                }
                copy_words8(&destination, (_DWORD *)(found_symbol + 24));
                source = (SdsTypeHeaderCandidate *)make_symbol_reference(found_symbol, &destination, 0);
                cxx_bind_member_function(source, &destination, (SdsNominalRecordCandidate *)cxx_descriptor);
                ccm_header_base_step(&destination, source);
                source = (SdsTypeHeaderCandidate *)make_indirection(source);
              }
              else
              {
                call_object_value = nullptr;
                cxx_call_flags = 0;
                cxx_call_scope_explicit = 0;
                member_offset = *(_DWORD *)(found_symbol + 4);
                if ( opt_50_dialect && cxx_scope_symbol )
                {
                  cxx_member_scope = cxx_scope_symbol;
                  cxx_member_descriptor = complete_struct_descriptor(&destination);
                  source = (SdsTypeHeaderCandidate *)cxx_adjust_member_object((SdsNodeCandidate *)source, (unsigned int *)&member_offset, (SdsNominalRecordCandidate *)cxx_member_descriptor, (SdsNominalRecordCandidate *)cxx_member_scope);
                }
                type_header = source;
                source->kind_qualifiers = 0;
                type_header->derivation_count = 1;
                type_header->derivation_index = -4;
                copy_words8(&member_type, (_DWORD *)(found_symbol + 24));
                if ( ccm_qualifier_test(&destination, 0x40u, 1u) )
                  add_type_qualifier(&member_type, 64, 1);
                if ( ccm_qualifier_test(&destination, 0x80u, 2u) )
                  add_type_qualifier(&member_type, 128, 2);
                offset_constant = (SdsNodeCandidate *)make_member_offset_constant(member_offset, &member_type);
                member_sum = ccm1q_construct_72((SdsNodeCandidate *)source, offset_constant);
                source = (SdsTypeHeaderCandidate *)make_indirection(member_sum);
                if ( derivation_has_kind8(&member_type) )
                {
                  type_header = source;
                  cxx_reference_to_pointer_type(source, source);
                  source = (SdsTypeHeaderCandidate *)make_indirection(source);
                }
              }
              goto LABEL_309;
            case 35:
              if ( !opt_50_dialect || !cxx_resolve_unary_operator(token, (SdsNodeCandidate **)&source, pending_indirection, 1) )
              {
                increment_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeaderCandidate *)make_increment(increment_operand, 1, 1);
              }
              goto LABEL_309;
            case 36:
              if ( !opt_50_dialect || !cxx_resolve_unary_operator(token, (SdsNodeCandidate **)&source, pending_indirection, 1) )
              {
                decrement_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeaderCandidate *)make_increment(decrement_operand, 0, 1);
              }
              goto LABEL_309;
            default:
              unget_token();
              return source;
          }
        }
      }
      parse_declared_type(&destination, &member_type, 2);
      expect_token(14);
      cast_operand = (SdsNodeCandidate *)parse_unary_value(inner_flags);
      source = (SdsTypeHeaderCandidate *)convert_for_address(cast_operand, &member_type);
      if ( !opt_50_dialect || !derivation_has_kind8(&member_type) )
        *(_WORD *)&source[1].kind_qualifiers |= 0x100u;
      return source;
    case 53:
      token = next_token();
      if ( token == 57 || token == 118 )
      {
        LOWORD(name_lookup_cache[0]) = -1;
        if ( token == 57 )
          copy_token_name();
        found_symbol = cxx_lookup_name(token, 1, (SdsClassLookupState *)name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = (int)cxx_undeclared_name(1, parse_flags);
LABEL_38:
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( cxx_pending_names_count )
          cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
        if ( opt_50_dialect && *(_BYTE *)(found_symbol + 20) == 98 && cxx_validate_implicit_member_object((SdsNominalRecordCandidate *)found_symbol) )
        {
          cxx_check_member_access((SdsNominalRecordCandidate *)found_symbol, cxx_explicit_scope, (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])], (SdsTypeHeaderCandidate *)cxx_scope_symbol, cxx_scope_flags, nullptr, 0);
          if ( cxx_scope_symbol )
          {
            LOWORD(name_lookup_cache[0]) = 0;
            cxx_class_descriptor = ccm_function_descriptor(cxx_scope_symbol + 3);
            cxx_push_class_scope(name_lookup_cache, (SdsNominalRecordCandidate *)cxx_class_descriptor);
          }
          goto LABEL_47;
        }
        goto LABEL_52;
      }
      unget_token();
      source = (SdsTypeHeaderCandidate *)make_int_constant(0);
      ccm_raw_template_message(str_not_followed_by_identifier);
      goto LABEL_191;
    case 57:
    case 118:
      if ( opt_50_dialect )
      {
        found_symbol = cxx_lookup_name(token, 0, (SdsClassLookupState *)name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = (int)cxx_undeclared_name(1, parse_flags);
      }
      else
      {
        found_symbol = ccm_find_internal_symbol(0);
        if ( !found_symbol
          || (symbol_record = found_symbol, (*(_BYTE *)(found_symbol + 8) & 0x20) != 0)
          && *(unsigned __int16 *)scope_stack_top != *(_DWORD *)(symbol_record + 4) )
        {
          if ( peek_token() == 13 )
          {
            destination.kind_qualifiers = 20;
            destination.derivation_count = 1;
            destination.derivation_table = (SdsDerivationEntryCandidate *)implicit_function_derivations();
            destination.derivation_index = 0;
            found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 0);
          }
          else
          {
            report_error_with_text(str_undeclared_symbol, (int)&identifier_text);
            if ( *(_WORD *)scope_stack_top && !found_symbol )
            {
              ccm_create_internal_symbol(&found_symbol, &identifier_text, 1, 1);
              symbol_record = found_symbol;
              *(_BYTE *)(found_symbol + 24) = 4;
              *(_BYTE *)(symbol_record + 25) = 0;
              *(_DWORD *)(symbol_record + 8) |= 0x20u;
              *(_WORD *)(symbol_record + 16) = 0;
              *(_DWORD *)(symbol_record + 4) = *(unsigned __int16 *)scope_stack_top;
              ccm_install_internal_symbol(found_symbol, 1);
            }
            if ( !found_symbol || *(_WORD *)scope_stack_top && (shadowing_symbol = ccm_find_internal_symbol(8)) != 0 )
              ccm_create_internal_symbol(&found_symbol, &identifier_text, *(_WORD *)scope_stack_top == 0 ? 1 : 100, 1);
            symbol_record = found_symbol;
            *(_BYTE *)(found_symbol + 24) = 4;
            *(_BYTE *)(symbol_record + 25) = 0;
            *(_DWORD *)(symbol_record + 44) = current_block_scope;
          }
        }
      }
      goto LABEL_38;
    case 58:
      destination.kind_qualifiers = char_kind_code | 0x50;
      destination.derivation_count = 0;
      string_label_id = ccm_new_internal_name_id();
      found_symbol = new_valued_label_symbol(string_label_id, 8);
      string_label_number = *(_DWORD *)(found_symbol + 12);
      string_alignment = type_alignment(&destination);
      string_data_label = emit_string_data(1, string_alignment, string_label_number, 0);
      *(_DWORD *)(found_symbol + 8) |= 9u;
      if ( (*(_BYTE *)(found_symbol + 8) & 0x40) != 0 )
        *(_BYTE *)(found_symbol + 48) = 0;
      destination.derivation_count = 1;
      destination.derivation_index = 0;
      allocate_derivation_table(&destination.derivation_table, 1);
      set_derivation((int)&destination, 0, 3, string_data_label);
      source = (SdsTypeHeaderCandidate *)make_symbol_reference(found_symbol, &destination, 1);
      *pending_indirection = 1;
      statement_kinds_seen |= 0x80u;
      goto LABEL_191;
    case 59:
      char_count = 0;
      char_bits = 8 * char_type_width;
      source = (SdsTypeHeaderCandidate *)make_int_constant(0);
      type_header = source;
      begin_char_constant();
      while ( 2 )
      {
        char_value = next_char_constant_char(char_constant_end);
        if ( !char_constant_end[0] )
        {
          ++char_count;
          if ( fits_unsigned(char_value, char_bits) )
          {
            type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((int)type_header[3].derivation_table << char_bits);
            type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((char *)type_header[3].derivation_table
                                                                            + char_value);
            continue;
          }
          ccm_raw_template_message(str_invalid_character_value);
        }
        break;
      }
      if ( char_count == 1 )
      {
        if ( opt_50_dialect )
        {
          type_header->kind_qualifiers = char_kind_code | 0x10;
        }
        else
        {
          copy_words8(&target_type, type_header);
          target_type.kind_qualifiers = char_kind_code;
          copy_words8(&char_constant_type, type_header);
          source = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)source, &target_type);
          source = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)source, &char_constant_type);
          type_header = source;
        }
      }
      normalize_constant((SdsNodeCandidate *)type_header);
      goto LABEL_191;
    case 60:
      source = (SdsTypeHeaderCandidate *)make_int_constant(0);
      type_header = source;
      copy_number_token_text();
      is_hex_constant = identifier_text == 48 && (identifier_text_second == 120 || identifier_text_second == 88);
      if ( !is_hex_constant )
      {
        for ( text_cursor = &identifier_text; *text_cursor && *text_cursor != 46 && *text_cursor != 101 && *text_cursor != 69; ++text_cursor )
          ;
        if ( *text_cursor )
        {
          number_end = &identifier_text;
          digit_value = convert_decimal_double(&type_header[3].derivation_table, &number_end, -1);
          if ( number_end == &identifier_text
            || digit_value == 1
            || digit_value == -1
            || double_is_infinite((const unsigned int *)&type_header[3].derivation_table)
            || double_is_denormal((const unsigned int *)&type_header[3].derivation_table) )
          {
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          }
          if ( *number_end == 102 || *number_end == 70 )
          {
            constant_kind = 6;
            ++number_end;
          }
          else if ( *number_end == 108 || *number_end == 76 )
          {
            constant_kind = 8;
            ++number_end;
          }
          else
          {
            constant_kind = 7;
          }
          if ( *number_end )
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          type_header->kind_qualifiers = constant_kind;
          normalize_constant((SdsNodeCandidate *)type_header);
          goto LABEL_191;
        }
      }
      type_header->kind_qualifiers = 0;
      constant_kind = 4;
      for ( text_cursor = lib_strchr(&identifier_text, 0); ; *text_cursor = 0 )
      {
        suffix_char = ascii_lower(*--text_cursor);
        if ( suffix_char != 108 && suffix_char != 117 )
          break;
        if ( suffix_char == 108 )
          constant_kind = 5;
        else
          type_header->kind_qualifiers = 32;
      }
      if ( identifier_text == 48 )
      {
        fits_test = fits_unsigned;
        for ( text_cursor = &identifier_text + 2 - !is_hex_constant; ; ++text_cursor )
        {
          if ( !*text_cursor )
            goto LABEL_149;
          digit_value = (unsigned __int8)ccm_digit_values[(unsigned __int8)*text_cursor];
          if ( is_hex_constant )
          {
            type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((int)type_header[3].derivation_table * 16);
            if ( digit_value >= 16 )
              goto LABEL_138;
          }
          else
          {
            type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((int)type_header[3].derivation_table * 8);
            if ( digit_value >= 8 )
              goto LABEL_138;
          }
          type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((char *)type_header[3].derivation_table + digit_value);
        }
      }
      if ( type_header->kind_qualifiers )
        fits_test = fits_unsigned;
      else
        fits_test = fits_signed;
      for ( text_cursor = &identifier_text; *text_cursor; ++text_cursor )
      {
        type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((int)type_header[3].derivation_table * 10);
        digit_value = (unsigned __int8)ccm_digit_values[(unsigned __int8)*text_cursor];
        if ( digit_value >= 10 )
        {
LABEL_138:
          report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          break;
        }
        type_header[3].derivation_table = (SdsDerivationEntryCandidate *)((char *)type_header[3].derivation_table + digit_value);
      }
LABEL_149:
      if ( !fits_test((int)type_header[3].derivation_table, 8 * int_type_width) )
        constant_kind = 5;
      if ( !fits_unsigned((int)type_header[3].derivation_table, 8 * ccm_type_widths[constant_kind] - 1) )
        type_header->kind_qualifiers = 32;
      type_header->kind_qualifiers |= constant_kind;
      normalize_constant((SdsNodeCandidate *)type_header);
      goto LABEL_191;
    case 123:
      found_symbol = cxx_this_symbol();
      if ( found_symbol )
      {
        source = (SdsTypeHeaderCandidate *)make_variable_node(found_symbol);
        *pending_indirection = 1;
      }
      else
      {
        ccm_raw_template_message(str_this_illegal_outside_nonstatic);
        source = (SdsTypeHeaderCandidate *)make_int_constant(0);
      }
      goto LABEL_191;
    default:
      if ( !opt_50_dialect || !cxx_type_name_expression((SdsNodeCandidate **)&source, token, (SdsNominalRecordCandidate *)0, inner_flags) )
      {
        report_syntax_error(str_invalid_expression);
        source = (SdsTypeHeaderCandidate *)make_int_constant(1);
      }
      goto LABEL_191;
  }
}
