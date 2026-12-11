/* 004370d9 parse_declaration_initializer (READ: a declared object's initializer (the data space kind and the scope given): constants emitted or the initializing assignments made) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern int initializer_symbol __asm__("DAT_004bd630");
extern int initializer_offset __asm__("DAT_004bd62c");
extern int initializer_not_file_scope __asm__("DAT_004bd628");
extern int initializer_has_code __asm__("DAT_004bd634");
extern int initializer_pending_count __asm__("DAT_004bd624");
extern int initializer_aggregate __asm__("DAT_004bdc38");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int next_token() __asm__("FUN_0041a750");
extern int cxx_constructor_initializer __asm__("DAT_004bdc10");
extern int unget_token() __asm__("FUN_0041a869");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00449dc1");
extern void finish_initializer() __asm__("FUN_0042d2bb");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern _DWORD __cdecl cxx_reference_to_pointer_type(SdsTypeHeaderCandidate *, int) __asm__("FUN_0042fe27");
extern SdsNodeCandidate *__cdecl parse_postfix_value(int) __asm__("FUN_0043e506");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_use_initializer_with_a[] __asm__("s_cannot_use_()_initializer_with_a_004a5fa0");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char anonymous_name_a[4] __asm__("DAT_004a5fcc");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern SdsTypeHeaderCandidate *__cdecl add_type_qualifier(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_00485e81");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern int cxx_begin_full_expression(void) __asm__("FUN_0043bdeb");
extern int *__cdecl new_scoped_symbol(int *, char *Source, char) __asm__("FUN_00429400");
extern char anonymous_name_b[4] __asm__("DAT_004a5fd0");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern __int16 push_new_scope() __asm__("FUN_0047b2d8");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_004348a4");
extern void advance_scope_stack() __asm__("FUN_0047b303");
extern char anonymous_name_c[4] __asm__("DAT_004a5fd4");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl parse_nested(int, int) __asm__("FUN_00440ca1");
extern unsigned int __cdecl place_new_label(int) __asm__("FUN_00454de0");
extern int home_frames_off __asm__("DAT_004be754");
extern SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *, SdsNodeCandidate *, int) __asm__("FUN_0042cd2e");
extern int const_assignment_allowed __asm__("DAT_004be884");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **, int) __asm__("FUN_0043c070");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern void __cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
extern int __cdecl cxx_record_const_value(SdsTypeHeaderCandidate *, unsigned int) __asm__("FUN_0042b2f0");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern _DWORD __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *) __asm__("FUN_0042f697");
extern void __cdecl cxx_construct_object(SdsTypeHeaderCandidate *object_type, int parenthesized) __asm__("FUN_00426001");
BOOL __cdecl parse_declaration_initializer(int declared_symbol, int scope_kind, int initializer_flags) __asm__("FUN_004370d9");

BOOL __cdecl parse_declaration_initializer(int declared_symbol, int scope_kind, int initializer_flags)
{
  SdsNodeCandidate *reference_variable; // eax
  int constant_alignment; // eax
  int struct_bytes; // eax
  SdsNodeCandidate *target_address; // eax
  SdsNodeCandidate *target_pointer; // eax
  SdsNodeCandidate *value_address; // eax
  SdsNodeCandidate *value_pointer; // eax
  SdsNodeCandidate *initializing_assignment; // eax
  char *constant_label_text; // [esp-4h] [ebp-54h]
  SdsTypeHeaderCandidate struct_type; // [esp+Ch] [ebp-44h] BYREF
  SdsTypeHeaderCandidate constant_type; // [esp+14h] [ebp-3Ch] BYREF
  int in_braces; // [esp+1Ch] [ebp-34h]
  SdsTypeHeaderCandidate *initializer_value; // [esp+20h] [ebp-30h]
  int constant_symbol_slot; // [esp+24h] [ebp-2Ch] BYREF
  int initialized_target; // [esp+28h] [ebp-28h] BYREF
  _DWORD *constant_symbol; // [esp+2Ch] [ebp-24h]
  unsigned int constant_label_id; // [esp+30h] [ebp-20h]
  int parenthesized; // [esp+34h] [ebp-1Ch]
  int base_code; // [esp+38h] [ebp-18h]
  int first_token; // [esp+3Ch] [ebp-14h]
  int member_slot; // [esp+40h] [ebp-10h] BYREF
  SdsTypeHeaderCandidate type_header; // [esp+44h] [ebp-Ch] BYREF
  int symbol_view; // [esp+4Ch] [ebp-4h]

  initializer_symbol = declared_symbol;
  initializer_offset = 0;
  initializer_not_file_scope = scope_kind != 1;
  initializer_has_code = 0;
  initializer_pending_count = 0;
  initializer_aggregate = 0;
  symbol_view = declared_symbol;
  copy_words8(&type_header, (_DWORD *)(declared_symbol + 24));
  base_code = type_base_code(&type_header);
  if ( *(_BYTE *)(declared_symbol + 20) == 8 )
  {
    if ( cxx_constructor_initializer )
      first_token = 13;
    else
      first_token = next_token();
    if ( first_token == 11 && (base_code == 768 || base_code == 10) && peek_token() != 39 )
    {
      if ( next_token() == 58 && base_code == 768 && (type_header.kind_qualifiers & 0xF) == 2 )
      {
        unget_token();
      }
      else
      {
        unget_token();
        if ( !opt_50_dialect || base_code != 10 )
          expect_token(39);
      }
    }
    if ( layout_initializer_type(&type_header) )
      copy_words8((_DWORD *)(declared_symbol + 24), &type_header);
    if ( first_token == 13 )
      expect_token(14);
    finish_initializer();
    return initializer_not_file_scope && initializer_has_code;
  }
  parenthesized = cxx_constructor_initializer;
  cxx_constructor_initializer = 0;
  initializer_has_code = 1;
  if ( derivation_has_kind8(&type_header) )
  {
    reference_variable = make_variable_node(declared_symbol);
    initialized_target = (int)make_indirection(reference_variable);
    cxx_reference_to_pointer_type(&type_header, initialized_target);
  }
  else
  {
    initialized_target = (int)parse_postfix_value(21);
  }
  if ( !parenthesized )
    expect_token(11);
  if ( !opt_50_dialect || !cxx_is_array_of_constructed_type(&type_header) && !cxx_is_constructed_aggregate(&type_header) )
  {
    if ( base_code == 768 || base_code == 10 && peek_token() == 39 )
    {
      if ( parenthesized )
        ccm_raw_template_message(str_cannot_use_initializer_with_a);
      constant_symbol = (_DWORD *)*ccm_create_internal_symbol(&constant_symbol_slot, anonymous_name_a, 8, 0);
      constant_symbol[2] |= 8u;
      constant_label_id = ccm_new_internal_name_id();
      constant_symbol[3] = constant_label_id;
      copy_words8(constant_symbol + 6, &type_header);
      initializer_space_kind = 4;
      constant_label_text = gensym(constant_label_id);
      constant_alignment = type_alignment(&type_header);
      add_data_label(initializer_space_kind, constant_alignment, constant_label_text);
      initializer_symbol = constant_symbol_slot;
      if ( layout_initializer_type(&type_header) )
        copy_words8((_DWORD *)(declared_symbol + 24), &type_header);
      copy_words8(&constant_type, &type_header);
      if ( initializer_space_kind == 4 )
        add_type_qualifier(&constant_type, 64, 1);
      initializer_value = (SdsTypeHeaderCandidate *)make_symbol_value((SdsDerivationEntryCandidate *)constant_symbol_slot, &constant_type, 0);
      if ( opt_50_dialect )
        cxx_begin_full_expression();
      if ( base_code == 768 )
      {
        symbol_view = *new_scoped_symbol(&declared_symbol, anonymous_name_b, 116);
        struct_bytes = backend_type_size_bytes(&type_header);
        *(_DWORD *)(symbol_view + 4) = struct_bytes;
        *(_DWORD *)(symbol_view + 8) |= 0x88u;
        make_tagged_type((int)&struct_type, declared_symbol);
        push_new_scope();
        member_slot = add_member_symbol((SdsNominalRecordCandidate *)declared_symbol, &type_header, 0);
        symbol_view = member_slot;
        *(_DWORD *)(member_slot + 4) = 0;
        *(_DWORD *)(symbol_view + 8) |= 8u;
        advance_scope_stack();
        symbol_view = *ccm_create_internal_symbol(&member_slot, anonymous_name_c, 117, 0);
        *(_DWORD *)(symbol_view + 4) = 0;
        *(_DWORD *)(symbol_view + 8) |= 8u;
        make_pointer_type(&struct_type, &type_header);
        target_address = make_address_of_function(initialized_target);
        target_pointer = backend_convert_expression_type(target_address, &type_header);
        initialized_target = (int)make_indirection(target_pointer);
        value_address = make_address_of_function((int)initializer_value);
        value_pointer = backend_convert_expression_type(value_address, &type_header);
        initializer_value = (SdsTypeHeaderCandidate *)make_indirection(value_pointer);
      }
    }
    else
    {
      in_braces = 0;
      if ( peek_token() == 39 )
      {
        in_braces = 1;
        expect_token(39);
      }
      if ( opt_50_dialect )
        cxx_begin_full_expression();
      initializer_value = (SdsTypeHeaderCandidate *)parse_nested(2, 4);
      if ( in_braces )
      {
        if ( opt_50_dialect && next_token() != 44 )
          unget_token();
        expect_token(40);
      }
    }
    if ( parenthesized )
      expect_token(14);
    if ( !home_frames_off && !initializer_flags )
      place_new_label(32);
    finish_initializer();
    if ( derivation_has_kind8(&type_header) )
      initializer_value = (SdsTypeHeaderCandidate *)cxx_initialize_reference(&type_header, (SdsNodeCandidate *)initializer_value, -1);
    if ( ccm_qualifier_test(&type_header, 0x40u, 1u) )
      const_assignment_allowed = 1;
    initializing_assignment = make_assignment(51, (SdsNodeCandidate *)initialized_target, (SdsNodeCandidate *)initializer_value);
    initialized_target = check_const_assignments((int)initializing_assignment);
    if ( opt_50_dialect && cxx_temporaries_pending )
      cxx_destroy_temporaries((SdsNodeCandidate **)&initialized_target, 0);
    add_or_note_expression(initialized_target);
    const_assignment_allowed = 0;
    *(_DWORD *)(declared_symbol + 8) |= 2u;
    if ( opt_50_dialect
      && ccm_qualifier_test(&type_header, 0x40u, 1u)
      && ccm_header_is_integer(&type_header)
      && LOBYTE(initializer_value[1].derivation_index) == 8
      && ccm_header_is_integer(initializer_value) )
    {
      cxx_record_const_value(&type_header, (unsigned int)initializer_value[3].derivation_table);
    }
    return initializer_not_file_scope && initializer_has_code;
  }
  cxx_construct_object(&type_header, parenthesized);
  if ( parenthesized )
    expect_token(14);
  finish_initializer();
  return 1;
}
