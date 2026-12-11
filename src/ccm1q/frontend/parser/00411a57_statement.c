/* 00411a57 statement (READ: the statement parser: labels, case/default ("case value must be a constant", "already used"), break/continue ("found outside all switches/loops"), goto ("needs label identifier"), return, do/while/for ("missing while"), switch, "statement expected") */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int next_token() __asm__("FUN_0041a750");
extern unsigned int __cdecl clear_flag_40(int) __asm__("FUN_004145e0");
extern int __cdecl find_label_record(char *Source) __asm__("FUN_0041481f");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_statement_label_already_use[] __asm__("s_statement_label_'%s'_already_use_004a21d0");
extern int bb_beg() __asm__("FUN_00407a5a");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int token_position __asm__("DAT_004be4d4");
extern char labels_used __asm__("DAT_004bd6f8");
extern SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *, unsigned int) __asm__("FUN_00408411");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl define_label_here(int, int) __asm__("FUN_004148eb");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl name_in_list(char *Str2) __asm__("FUN_00454833");
extern int unget_token() __asm__("FUN_0041a869");
extern char no_effect_reported __asm__("DAT_004bd6c1");
extern int cxx_declaration_seen __asm__("DAT_004bc3f4");
extern int local_frame_bytes __asm__("DAT_004bd6e0");
extern __int16 scope_initializer_counts[64] __asm__("DAT_004be760");
extern int block_nesting_depth __asm__("DAT_004be870");
extern int __cdecl declaration_statement(int, int) __asm__("FUN_004358e3");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern __int16 scope_frame_bytes[64] __asm__("DAT_004be7f0");
extern unsigned int __cdecl clear_flag_40_warned(int) __asm__("FUN_00414596");
extern int cxx_begin_full_expression(void) __asm__("FUN_0043bdeb");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNodeCandidate *__cdecl parse_expression(int) __asm__("FUN_00441093");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **, int) __asm__("FUN_0043c070");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern unsigned int __cdecl place_new_label(int) __asm__("FUN_00454de0");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern int single_expression_record __asm__("DAT_004be7e4");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern char __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char no_effect_warning __asm__("DAT_004a2190");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int __cdecl cxx_declaration_follows(int, int) __asm__("FUN_004325be");
extern _DWORD *__cdecl enter_block_scope(int) __asm__("FUN_0040ab60");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_blknest[] __asm__("s_blknest_004a2404");
extern int __cdecl compound_statement(int a1) __asm__("FUN_00411770");
extern void __cdecl leave_block_scope(int) __asm__("FUN_0040ac04");
extern int __cdecl scope_bytes_above(int) __asm__("FUN_0041497b");
extern __int16 break_scope_depth __asm__("DAT_004b7138");
extern void __cdecl cxx_emit_scope_destructors(int) __asm__("FUN_0043b78e");
extern int __cdecl new_label_symbol(int) __asm__("FUN_00454d7b");
extern int __cdecl ccm1q_prepare_record(_DWORD *, int) __asm__("FUN_0041471c");
extern int break_jumps __asm__("DAT_004b7130");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_break_found_outside_all_switches[] __asm__("s_break_found_outside_all_switches_004a2330");
extern char str_jump_past_initializer[] __asm__("s_jump_past_initializer_004a2150");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int switch_table __asm__("DAT_004b7150");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate switch_case_type __asm__("DAT_004b7140");
extern int switch_block __asm__("DAT_004b714c");
extern int switch_value __asm__("DAT_004b7154");
extern int __cdecl report_warning_with_values(char *Format, int, int) __asm__("FUN_00490060");
extern char unreachable_case_warning[] __asm__("DAT_004a2168");
extern BOOL warning_enabled(int, char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern char switch_case_unsigned __asm__("DAT_004b7148");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char str_case_value_or_default_already_us[] __asm__("s_case_value_or_default_already_us_004a2300");
extern int *__cdecl allocate_block128(int *) __asm__("FUN_004298f3");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
extern int __cdecl make_symbol_101(int) __asm__("FUN_00454f77");
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
extern char str_case_value_must_be_a_constant_in[] __asm__("s_case_value_must_be_a_constant_in_004a22c8");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern char str_case_or_default_found_outside_al[] __asm__("s_case_or_default_found_outside_al_004a2278");
extern __int16 continue_scope_depth __asm__("DAT_004b7160");
extern int continue_jumps __asm__("DAT_004b7158");
extern char str_continue_found_outside_all_loops[] __asm__("s_continue_found_outside_all_loops_004a2360");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern int switch_default_seen __asm__("DAT_004b7164");
extern _DWORD *__cdecl save_jump_list(_DWORD *, _DWORD *) __asm__("FUN_00414690");
extern char str_statement_after_cannot_be_d[] __asm__("s_statement_after_'%s'_cannot_be_d_004a23d8");
extern char keyword_do_text[] __asm__("DAT_004a2420");
extern int __cdecl parse_parenthesized_condition(int) __asm__("FUN_00414554");
extern void __cdecl cxx_convert_condition(SdsNodeCandidate **, char) __asm__("FUN_004643d3");
extern int __cdecl report_syntax_error(char *Source) __asm__("FUN_00418df8");
extern char str_missing_while_for_do_stateme[] __asm__("s_missing_'while'_for_'do'_stateme_004a2200");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern int __cdecl constant_condition(int, _BYTE *) __asm__("FUN_00421e60");
extern int continue_block __asm__("DAT_004b715c");
extern _DWORD *__cdecl patch_jumps(_DWORD *, int) __asm__("FUN_004146d9");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern int __cdecl bb_ebcc(ccm1q_node_candidate *) __asm__("FUN_00408da0");
extern int break_block __asm__("DAT_004b7134");
extern int __cdecl restore_jump_list(_DWORD *, _DWORD *) __asm__("FUN_004146be");
extern SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern int __cdecl ccm1q_set_node_record(int, ccm1q_node_candidate *C) __asm__("FUN_00408cb8");
extern char keyword_for_text[] __asm__("DAT_004a2424");
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern SdsCompilerActionCandidate *add_scope_end() __asm__("FUN_00409bf6");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int __cdecl close_with_labelled_jump(int, int) __asm__("FUN_00408d37");
extern void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags) __asm__("FUN_0042b451");
extern int *__cdecl alloc_pool_2b30_12(int *) __asm__("FUN_00429a46");
extern int cxx_current_scope_mark(void) __asm__("FUN_0042b45c");
extern char str_goto_needs_label_identifier[] __asm__("s_goto_needs_label_identifier_004a2228");
extern char keyword_if_text[] __asm__("DAT_004a240c");
extern char keyword_else_text[] __asm__("DAT_004a2410");
extern char str_missing_return_expression[] __asm__("s_missing_return_expression_004a243c");
extern char returns_void __asm__("DAT_004bd690");
extern int cxx_function_record __asm__("DAT_004bdc18");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char implicit_int_return_warning __asm__("DAT_004a2130");
extern char returns_plain_int __asm__("DAT_004bd691");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_return_without_expression[] __asm__("s_return_without_expression_004a2458");
extern void cxx_finish_destructor_body(void) __asm__("FUN_0043afe9");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl bb_eret(SdsNodeCandidate *) __asm__("FUN_00409125");
extern _DWORD __cdecl return_memory_without_value(int) __asm__("FUN_00409352");
extern int return_in_memory __asm__("DAT_004bd68c");
extern char str_void_function_cannot_return_a_va[] __asm__("s_void_function_cannot_return_a_va_004a23b0");
extern char str_constructor_cannot_return_a_valu[] __asm__("s_constructor_cannot_return_a_valu_004a2474");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_004156a5");
extern char str_trying_to_return_const_as_a_non[] __asm__("s_trying_to_return_const_as_a_non-_004a2498");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNodeCandidate *__cdecl cxx_convert_reference_return(SdsTypeHeaderCandidate *target, SdsNodeCandidate *value, int argument_index) __asm__("FUN_004145f6");
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int) __asm__("FUN_0040bcb5");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern void __cdecl cxx_return_with_cleanup(SdsNodeCandidate **, int) __asm__("FUN_0042eb64");
extern SdsNodeCandidate *__cdecl make_address_node(SdsTypeHeaderCandidate *source) __asm__("FUN_0048ae42");
extern char str_switch_expression_must_have_inte[] __asm__("s_switch_expression_must_have_inte_004a2248");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern int *__cdecl alloc_pool_2b30_88(int *) __asm__("FUN_004298cb");
extern int reset_current_mode() __asm__("FUN_00478451");
extern int take_pending_mode_flag() __asm__("FUN_0047847b");
extern _DWORD *__cdecl bb_esw(int, SdsNodeCandidate *) __asm__("FUN_00409379");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern char str_blknest_2[] __asm__("s_blknest_2_004a2428");
extern char str_switch[] __asm__("s_switch_004a2434");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern SdsNodeCandidate *__cdecl ccm1q_prepare_node_record(_DWORD *, ccm1q_node_candidate *C) __asm__("FUN_004147b4");
extern char str_while[] __asm__("s_while_004a2418");
extern int __cdecl parse_asm_statement(char, int) __asm__("FUN_004058e0");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern char str_statement_expected_use_for_n[] __asm__("s_statement_expected._(use_;_for_n_004a21a0");
unsigned int __cdecl statement(int parse_flags) __asm__("FUN_00411a57");

unsigned int __cdecl statement(int parse_flags)
{
  SdsNodeCandidate *if_false_condition; // eax
  SdsNodeCandidate *while_test_negated; // eax
  SdsNodeCandidate *while_test_condition; // eax
  SdsNodeCandidate *while_condition_copy; // eax
  SdsNodeCandidate *while_copy_negated; // eax
  SdsNodeCandidate *while_copy_condition; // eax
  SdsNodeCandidate *while_back_negated; // eax
  SdsNodeCandidate *while_back_condition; // eax
  int while_back_branch; // eax
  SdsNodeCandidate *do_test_negated; // eax
  SdsNodeCandidate *do_test_condition; // eax
  int do_back_branch; // eax
  SdsNodeCandidate *for_init_expression; // eax
  int for_init_checked; // eax
  SdsNodeCandidate *for_condition_expression; // eax
  SdsNodeCandidate *for_increment_expression; // eax
  SdsNodeCandidate *for_condition_copy; // eax
  SdsNodeCandidate *for_copy_negated; // eax
  SdsNodeCandidate *for_copy_condition; // eax
  SdsNodeCandidate *for_back_negated; // eax
  SdsNodeCandidate *for_back_condition; // eax
  int for_back_branch; // eax
  char switch_type_bytes; // al
  char case_type_bytes; // al
  unsigned int folded_case_bits; // eax
  unsigned int folded_case_minimum; // eax
  unsigned int folded_case_maximum; // eax
  SdsNodeCandidate *case_expression; // eax
  int constructed_object; // eax
  SdsNodeCandidate *constructed_object_node; // eax
  SdsNodeCandidate *return_expression; // eax
  int return_scope_bytes; // eax
  SdsNodeCandidate *expression_tree; // eax
  int expression_checked; // eax
  int while_back_target; // [esp-4h] [ebp-148h]
  int do_back_target; // [esp-4h] [ebp-148h]
  int for_back_target; // [esp-4h] [ebp-148h]
  int warning_argument_1; // [esp+0h] [ebp-144h]
  int warning_argument_2; // [esp+4h] [ebp-140h]
  int case_count_before; // [esp+10h] [ebp-134h]
  int for_body_unreached; // [esp+18h] [ebp-12Ch]
  int while_body_unreached; // [esp+1Ch] [ebp-128h]
  int else_body_unreached; // [esp+20h] [ebp-124h]
  int then_body_unreached; // [esp+24h] [ebp-120h]
  int label_record; // [esp+28h] [ebp-11Ch]
  _DWORD *pending_goto_slot; // [esp+2Ch] [ebp-118h] BYREF
  int pending_label; // [esp+30h] [ebp-114h]
  int goto_label_record; // [esp+34h] [ebp-110h]
  _DWORD *pending_goto; // [esp+38h] [ebp-10Ch]
  SdsTypeHeaderCandidate returned_type; // [esp+3Ch] [ebp-108h] BYREF
  int returned_class_object; // [esp+44h] [ebp-100h]
  SdsTypeHeaderCandidate destination; // [esp+48h] [ebp-FCh] BYREF
  int case_value_extended; // [esp+50h] [ebp-F4h]
  int case_width_mask; // [esp+54h] [ebp-F0h]
  int case_sign_mask; // [esp+58h] [ebp-ECh]
  SdsNodeCandidate *node; // [esp+5Ch] [ebp-E8h]
  char case_duplicate; // [esp+60h] [ebp-E4h]
  int *case_chunk_scan; // [esp+64h] [ebp-E0h]
  int *case_chunk; // [esp+68h] [ebp-DCh]
  unsigned int case_index; // [esp+6Ch] [ebp-D8h]
  int case_switch_table; // [esp+70h] [ebp-D4h]
  int *case_scan; // [esp+74h] [ebp-D0h] BYREF
  _DWORD *folded_chunk; // [esp+78h] [ebp-CCh]
  unsigned int fold_index; // [esp+7Ch] [ebp-C8h]
  _DWORD *fold_chunk; // [esp+80h] [ebp-C4h]
  SdsTypeHeaderCandidate switch_value_type; // [esp+84h] [ebp-C0h] BYREF
  int bit_width; // [esp+8Ch] [ebp-B8h]
  int saved_default_seen; // [esp+90h] [ebp-B4h]
  _BYTE saved_switch_state[24]; // [esp+94h] [ebp-B0h] BYREF
  int switch_table_record; // [esp+ACh] [ebp-98h] BYREF
  int switch_record; // [esp+B0h] [ebp-94h]
  _DWORD *for_init_label; // [esp+B4h] [ebp-90h]
  _DWORD *for_init_tail; // [esp+B8h] [ebp-8Ch]
  unsigned int for_break_label; // [esp+BCh] [ebp-88h]
  int for_declares; // [esp+C0h] [ebp-84h]
  int increment_position; // [esp+C4h] [ebp-80h]
  unsigned int for_test_label; // [esp+C8h] [ebp-7Ch]
  unsigned int for_continue_label; // [esp+CCh] [ebp-78h]
  SdsCompilerActionCandidate *do_reserved_label; // [esp+D0h] [ebp-74h]
  int while_body_block; // [esp+D4h] [ebp-70h]
  int while_test_branch; // [esp+D8h] [ebp-6Ch]
  unsigned int test_label; // [esp+DCh] [ebp-68h]
  SdsCompilerActionCandidate *reserved_label; // [esp+E0h] [ebp-64h]
  int frame_bytes_before; // [esp+E4h] [ebp-60h]
  _DWORD saved_break_jumps[2]; // [esp+E8h] [ebp-5Ch] BYREF
  char constant_truth[4]; // [esp+F0h] [ebp-54h] BYREF
  int case_value; // [esp+F4h] [ebp-50h]
  SdsTypeHeaderCandidate *condition; // [esp+F8h] [ebp-4Ch] BYREF
  int next_token_value; // [esp+FCh] [ebp-48h]
  int token; // [esp+100h] [ebp-44h]
  int result_flags; // [esp+104h] [ebp-40h]
  __int16 saved_continue_depth; // [esp+108h] [ebp-3Ch]
  SdsTypeHeaderCandidate target_type; // [esp+10Ch] [ebp-38h] BYREF
  SdsTypeHeaderCandidate *case_node; // [esp+114h] [ebp-30h]
  int loop_body_flag; // [esp+118h] [ebp-2Ch]
  int condition_constant; // [esp+11Ch] [ebp-28h]
  int label_entry; // [esp+120h] [ebp-24h]
  __int16 saved_break_depth; // [esp+124h] [ebp-20h]
  SdsNodeCandidate *increment; // [esp+128h] [ebp-1Ch] BYREF
  int join_block; // [esp+12Ch] [ebp-18h]
  int label_symbol; // [esp+130h] [ebp-14h] BYREF
  _DWORD saved_continue_jumps[2]; // [esp+134h] [ebp-10h] BYREF
  int body_flags; // [esp+13Ch] [ebp-8h]
  int branch_block; // [esp+140h] [ebp-4h]
  unsigned int statement_flags; // [esp+14Ch] [ebp+8h]
  unsigned int if_flags; // [esp+14Ch] [ebp+8h]
  __int16 while_flags; // [esp+14Ch] [ebp+8h]
  __int16 do_flags; // [esp+14Ch] [ebp+8h]
  __int16 for_flags; // [esp+14Ch] [ebp+8h]
  __int16 switch_flags; // [esp+14Ch] [ebp+8h]
  unsigned int default_flags; // [esp+14Ch] [ebp+8h]
  __int16 continue_flags; // [esp+14Ch] [ebp+8h]
  unsigned int return_flags; // [esp+14Ch] [ebp+8h]
  unsigned int goto_flags; // [esp+14Ch] [ebp+8h]
  __int16 asm_flags; // [esp+14Ch] [ebp+8h]
  unsigned int label_flags; // [esp+14Ch] [ebp+8h]
  unsigned int expression_flags; // [esp+14Ch] [ebp+8h]

  result_flags = 0;
  if ( (unsigned int)++poll_break_counter >= 5 )
    poll_break();
  loop_body_flag = parse_flags & 0x100;
  statement_flags = parse_flags & 0xFFFFFEFF;
  if ( identifier_pending )
  {
    token = 57;
    identifier_pending = 0;
LABEL_454:
    next_token_value = next_token();
    if ( next_token_value == 43 )
    {
      label_flags = clear_flag_40(statement_flags);
      label_record = find_label_record(&identifier_text);
      if ( *(_BYTE *)(label_record + 8) == 1 )
      {
        report_error_with_text(str_statement_label_already_use, (int)&identifier_text);
      }
      else
      {
        if ( (label_flags & 0x200) == 0 )
        {
          bb_beg();
          label_entry = *ccm_create_internal_symbol(&label_symbol, &identifier_text, 20, 0);
          *(_DWORD *)(label_entry + 12) = 0;
          *(_DWORD *)(label_entry + 8) &= ~4u;
          *(_WORD *)(label_entry + 18) = token_position;
          labels_used = 1;
          add_label_action((_DWORD *)current_block, label_symbol);
        }
        define_label_here(label_record, label_flags);
        if ( (label_flags & 0x200) == 0 )
        {
          *(_DWORD *)(current_block + 4) |= 8u;
          bb_beg();
        }
      }
      if ( listing_open )
        listing_note_label(&identifier_text, 1);
      return statement(label_flags | (loop_body_flag == 0 ? 0 : 0x100));
    }
    else
    {
      if ( next_token_value == 13 && name_in_list(&identifier_text) )
        result_flags = 64;
LABEL_470:
      unget_token();
      no_effect_reported = 0;
      if ( opt_50_dialect && cxx_declaration_follows(token == 57, next_token_value) )
      {
        if ( token == 57 )
          cxx_declaration_seen = 1;
        frame_bytes_before = local_frame_bytes;
        if ( declaration_statement((statement_flags & 0x40) == 0 ? 4 : 2, 0) )
          ++scope_initializer_counts[block_nesting_depth];
        result_flags |= 0x80u;
        statement_kinds_seen |= 0x80u;
        if ( (statement_flags & 0x200) == 0 && frame_bytes_before != local_frame_bytes )
          scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
      }
      else
      {
        expression_flags = clear_flag_40_warned(statement_flags);
        if ( opt_50_dialect )
          cxx_begin_full_expression();
        expression_tree = parse_expression(token == 57);
        expression_checked = check_const_assignments((int)expression_tree);
        condition = (SdsTypeHeaderCandidate *)effects_of(expression_checked);
        if ( opt_50_dialect && cxx_temporaries_pending )
          cxx_destroy_temporaries((SdsNodeCandidate **)&condition, 0);
        if ( (expression_flags & 0x200) == 0 )
          place_new_label(35);
        if ( condition )
        {
          if ( (expression_flags & 0x200) != 0 && !statement_kinds_seen )
            append_expression_sequence((SdsNodeCandidate **)&single_expression_record, (SdsNodeCandidate *)condition);
          if ( (expression_flags & 0x200) == 0 )
            add_statement_expression((int)condition);
        }
        else if ( !no_effect_reported )
        {
          ccm_pragma_warning(&no_effect_warning);
        }
        expect_token(32);
      }
    }
  }
  else
  {
    token = next_token();
    switch ( token )
    {
      case ' ':
        result_flags = statement_flags & 0x40;
        if ( (statement_flags & 0x200) == 0 )
          place_new_label(33);
        return result_flags;
      case '\'':
        unget_token();
        enter_block_scope(1);
        if ( ++block_nesting_depth == 64 )
          ccm_template_error(str_blknest);
        result_flags = compound_statement(statement_flags);
        --block_nesting_depth;
        leave_block_scope(1);
        return result_flags;
      case 'C':
        result_flags = 64;
        if ( (statement_flags & 0x40) == 0 )
          result_flags |= 2u;
        if ( (statement_flags & 2) != 0 )
        {
          if ( (statement_flags & 0x200) == 0 )
          {
            body_flags = scope_bytes_above((unsigned __int16)break_scope_depth);
            if ( body_flags )
              cxx_emit_scope_destructors(body_flags);
            place_new_label(70);
            label_symbol = new_label_symbol(80);
            ccm1q_prepare_record(&break_jumps, label_symbol);
          }
        }
        else
        {
          ccm_raw_template_message(str_break_found_outside_all_switches);
        }
        goto LABEL_354;
      case 'D':
        do
        {
          statement_flags = clear_flag_40(statement_flags);
          if ( opt_50_dialect && scope_initializer_counts[block_nesting_depth] )
            ccm_raw_template_message(str_jump_past_initializer);
          case_expression = parse_expression(0);
          condition = (SdsTypeHeaderCandidate *)decay_operand(case_expression);
          expect_token(43);
          if ( (statement_flags & 4) != 0 )
          {
            case_node = condition;
            if ( LOBYTE(condition[1].derivation_index) == 8 && ccm_header_is_integer(case_node) )
            {
              case_switch_table = switch_table;
              condition = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)condition, &switch_case_type);
              case_value = (int)condition[3].derivation_table;
              if ( *(char *)(case_switch_table + 87) > *(char *)(case_switch_table + 86)
                && !(switch_case_unsigned
                   ? fits_unsigned(case_value, *(char *)(case_switch_table + 86))
                   : fits_signed(case_value, *(char *)(case_switch_table + 86))) )
              {
                if ( (statement_flags & 0x200) == 0 )
                {
                  node = *(SdsNodeCandidate **)(switch_block + 48);
                  switch_value = (int)backend_convert_expression_type(node, &switch_case_type);
                  *(_DWORD *)(switch_block + 48) = switch_value;
                }
                if ( warning_enabled(opt_19, unreachable_case_warning, warning_argument_1, warning_argument_2) )
                  report_warning_with_values(unreachable_case_warning, case_value, case_value);
              }
              copy_words8(&target_type, &switch_case_type);
              target_type.kind_qualifiers |= 0x20u;
              condition = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)condition, &target_type);
              case_value = (int)condition[3].derivation_table;
              case_chunk = *(int **)(case_switch_table + 8);
              case_scan = *(int **)(case_switch_table + 4);
              case_duplicate = 0;
              while ( !case_duplicate && case_scan )
              {
                case_chunk_scan = case_scan;
                for ( case_index = 0; case_chunk_scan[1] > case_index && case_chunk_scan[2 * case_index + 2] != case_value; ++case_index )
                  ;
                if ( case_chunk_scan[1] > case_index )
                  case_duplicate = 1;
                case_scan = (int *)*case_scan;
              }
              if ( case_duplicate )
              {
                ccm_raw_template_message(str_case_value_or_default_already_us);
              }
              else
              {
                if ( (statement_flags & 0x200) == 0 )
                  bb_beg();
                if ( !case_chunk || case_chunk[1] == 15 )
                {
                  allocate_block128((int *)&case_scan);
                  case_chunk_scan = case_scan;
                  *case_scan = 0;
                  case_chunk_scan[1] = 0;
                  case_switch_table = switch_table;
                  if ( case_chunk )
                  {
                    *(_DWORD *)(case_switch_table + 8) = case_scan;
                    *case_chunk = (int)case_scan;
                  }
                  else
                  {
                    *(_DWORD *)(case_switch_table + 8) = case_scan;
                    *(_DWORD *)(case_switch_table + 4) = *(_DWORD *)(case_switch_table + 8);
                  }
                  case_chunk = case_scan;
                }
                case_chunk_scan = case_chunk;
                case_chunk[2 * case_chunk[1] + 3] = current_block;
                case_chunk_scan[2 * case_chunk_scan[1]++ + 2] = case_value;
                case_switch_table = switch_table;
                *(_DWORD *)(switch_table + 32) |= case_value;
                case_count_before = *(_DWORD *)(case_switch_table + 20);
                *(_DWORD *)(case_switch_table + 20) = case_count_before + 1;
                if ( case_count_before )
                {
                  if ( *(_DWORD *)(case_switch_table + 12) > (unsigned int)case_value )
                    *(_DWORD *)(case_switch_table + 12) = case_value;
                  if ( *(_DWORD *)(case_switch_table + 16) < (unsigned int)case_value )
                    *(_DWORD *)(case_switch_table + 16) = case_value;
                  case_width_mask = low_bit_masks[*(char *)(case_switch_table + 87)];
                  case_sign_mask = sign_bit_masks[*(char *)(case_switch_table + 87)];
                  case_value_extended = case_value & case_width_mask;
                  if ( (case_value & case_width_mask & case_sign_mask) != 0 )
                    case_value_extended |= ~case_width_mask;
                  if ( (signed __int32)*(_DWORD *)(case_switch_table + 24) > (signed __int32)case_value_extended )
                    *(_DWORD *)(case_switch_table + 24) = case_value_extended;
                  if ( (signed __int32)*(_DWORD *)(case_switch_table + 28) < (signed __int32)case_value_extended )
                    *(_DWORD *)(case_switch_table + 28) = case_value_extended;
                }
                else
                {
                  *(_DWORD *)(case_switch_table + 16) = case_value;
                  *(_DWORD *)(case_switch_table + 12) = *(_DWORD *)(case_switch_table + 16);
                  *(_DWORD *)(case_switch_table + 28) = case_value;
                  *(_DWORD *)(case_switch_table + 24) = *(_DWORD *)(case_switch_table + 28);
                }
                if ( (statement_flags & 0x200) == 0 )
                {
                  place_new_label(56);
                  make_symbol_101(case_value);
                  add_predecessors(current_block, 1);
                }
                if ( loop_body_flag )
                  statement_flags |= 0x100u;
              }
            }
            else
            {
              ccm_raw_template_message(str_case_value_must_be_a_constant_in);
            }
          }
          else
          {
            ccm_raw_template_message(str_case_or_default_found_outside_al);
          }
        }
        while ( next_token() == 68 );
        unget_token();
        return statement(statement_flags);
      case 'G':
        continue_flags = clear_flag_40_warned(statement_flags);
        result_flags = 64;
        if ( (continue_flags & 8) != 0 )
        {
          if ( (continue_flags & 0x200) == 0 )
          {
            body_flags = scope_bytes_above((unsigned __int16)continue_scope_depth);
            if ( body_flags )
              cxx_emit_scope_destructors(body_flags);
            place_new_label(68);
            label_symbol = new_label_symbol(80);
            ccm1q_prepare_record(&continue_jumps, label_symbol);
          }
        }
        else
        {
          ccm_raw_template_message(str_continue_found_outside_all_loops);
        }
LABEL_354:
        expect_token(32);
        return result_flags;
      case 'H':
        default_flags = clear_flag_40(statement_flags);
        if ( opt_50_dialect && scope_initializer_counts[block_nesting_depth] )
          ccm_raw_template_message(str_jump_past_initializer);
        expect_token(43);
        if ( (default_flags & 4) != 0 )
        {
          if ( switch_default_seen )
          {
            ccm_raw_template_message(str_case_value_or_default_already_us);
          }
          else if ( (default_flags & 0x200) == 0 )
          {
            bb_beg();
            set_jump_target(switch_block, current_block);
            place_new_label(44);
          }
          switch_default_seen = 1;
        }
        else
        {
          ccm_raw_template_message(str_case_or_default_found_outside_al);
        }
        return statement(default_flags);
      case 'I':
        statement_kinds_seen |= 8u;
        do_flags = clear_flag_40(statement_flags);
        if ( (do_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
          branch_block = bb_beg();
          place_new_label(39);
          do_reserved_label = add_label_action((_DWORD *)current_block, 0);
        }
        body_flags = statement(do_flags & 0x204 | 0xA);
        if ( opt_50_dialect && (body_flags & 0x80u) != 0 )
          report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_do_text);
        if ( next_token() == 97 )
        {
          if ( opt_50_dialect )
            cxx_begin_full_expression();
          condition = (SdsTypeHeaderCandidate *)parse_parenthesized_condition(0);
          expect_token(32);
          if ( opt_50_dialect )
            cxx_convert_condition((SdsNodeCandidate **)&condition, 2);
        }
        else
        {
          unget_token();
          report_syntax_error(str_missing_while_for_do_stateme);
          condition = (SdsTypeHeaderCandidate *)make_int_constant(0);
        }
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( condition_constant && constant_truth[0] && (body_flags & 2) == 0 )
          result_flags = 64;
        if ( (do_flags & 0x200) == 0 )
        {
          continue_block = bb_beg();
          patch_jumps((_DWORD *)continue_jumps, continue_block);
          place_new_label(67);
          label_symbol = new_label_symbol(80);
          do_reserved_label->polymorphic_payload_18 = label_symbol;
          do_back_target = branch_block;
          do_test_negated = make_logical_not((SdsNodeCandidate *)condition);
          do_test_condition = make_logical_not(do_test_negated);
          do_back_branch = bb_ebcc((ccm1q_node_candidate *)do_test_condition);
          set_jump_target(do_back_branch, do_back_target);
          break_block = bb_beg();
          patch_jumps((_DWORD *)break_jumps, break_block);
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case 'O':
        for_declares = 0;
        statement_kinds_seen |= 8u;
        if ( (statement_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
        }
        expect_token(13);
        if ( peek_token() == 32 )
        {
          if ( (statement_flags & 0x200) == 0 )
            place_new_label(40);
        }
        else
        {
          statement_flags = clear_flag_40_warned(statement_flags);
          no_effect_reported = 0;
          if ( opt_50_dialect && cxx_declaration_follows(0, 0) )
          {
            for_declares = 1;
            statement_kinds_seen |= 0x80u;
            frame_bytes_before = local_frame_bytes;
            if ( loop_body_flag )
            {
              enter_block_scope(1);
              if ( (statement_flags & 0x200) == 0 )
              {
                add_scope_begin();
                label_symbol = place_new_label(18);
                *(_WORD *)(label_symbol + 18) = 0;
              }
            }
            if ( (statement_flags & 0x200) == 0 )
            {
              for_init_tail = (_DWORD *)internal_symbol_tail;
              for_init_label = (_DWORD *)place_new_label(40);
            }
            if ( declaration_statement((statement_flags & 0x40) == 0 ? 4 : 2, 1) )
            {
              statement_flags &= ~0x40u;
              if ( !loop_body_flag )
                ++scope_initializer_counts[block_nesting_depth];
            }
            if ( (statement_flags & 0x200) == 0 && loop_body_flag && (_DWORD *)internal_symbol_tail != for_init_label )
            {
              *for_init_tail = *for_init_label;
              *(_DWORD *)internal_symbol_tail = for_init_label;
              *for_init_label = 0;
              internal_symbol_tail = (int)for_init_label;
            }
            if ( (statement_flags & 0x200) == 0 && frame_bytes_before != local_frame_bytes )
              scope_frame_bytes[block_nesting_depth] = local_frame_bytes + scope_frame_bytes[block_nesting_depth] - frame_bytes_before;
          }
          else
          {
            if ( (statement_flags & 0x200) == 0 )
              place_new_label(40);
            if ( opt_50_dialect )
              cxx_begin_full_expression();
            for_init_expression = parse_expression(0);
            for_init_checked = check_const_assignments((int)for_init_expression);
            condition = (SdsTypeHeaderCandidate *)effects_of(for_init_checked);
            if ( opt_50_dialect && cxx_temporaries_pending )
              cxx_destroy_temporaries((SdsNodeCandidate **)&condition, 0);
            if ( condition )
            {
              if ( (statement_flags & 0x200) == 0 )
                add_statement_expression((int)condition);
            }
            else if ( !no_effect_reported )
            {
              ccm_pragma_warning(&no_effect_warning);
            }
          }
        }
        if ( !for_declares )
          expect_token(32);
        for_flags = clear_flag_40(statement_flags);
        if ( peek_token() == 32 )
        {
          condition = (SdsTypeHeaderCandidate *)make_int_constant(1u);
        }
        else
        {
          if ( opt_50_dialect )
            cxx_begin_full_expression();
          for_condition_expression = parse_expression(0);
          condition = (SdsTypeHeaderCandidate *)check_const_assignments((int)for_condition_expression);
          if ( opt_50_dialect )
            cxx_convert_condition((SdsNodeCandidate **)&condition, 2);
        }
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( (for_flags & 0x200) == 0 )
          for_test_label = new_label_symbol(41);
        expect_token(32);
        if ( peek_token() == 14 )
        {
          increment = nullptr;
        }
        else
        {
          no_effect_reported = 0;
          if ( opt_50_dialect )
            cxx_begin_full_expression();
          for_increment_expression = parse_expression(0);
          increment = effects_of((int)for_increment_expression);
          if ( opt_50_dialect && cxx_temporaries_pending )
            cxx_destroy_temporaries((SdsNodeCandidate **)&increment, 0);
          if ( !increment && !no_effect_reported )
            ccm_pragma_warning(&no_effect_warning);
        }
        increment_position = token_position;
        if ( (for_flags & 0x200) == 0 )
        {
          for_continue_label = new_label_symbol(69);
          for_break_label = new_label_symbol(80);
        }
        expect_token(14);
        if ( (for_flags & 0x200) == 0 )
        {
          if ( condition_constant && constant_truth[0] )
          {
            add_label_action((_DWORD *)current_block, for_test_label);
            add_label_action((_DWORD *)current_block, for_break_label);
          }
          else
          {
            if ( condition_constant )
            {
              ccm1q_record_existing(current_block);
            }
            else
            {
              for_condition_copy = copy_expression_tree(condition);
              for_copy_negated = make_logical_not(for_condition_copy);
              for_copy_condition = make_logical_not(for_copy_negated);
              ccm1q_set_node_record(current_block, (ccm1q_node_candidate *)for_copy_condition);
            }
            branch_block = current_block;
          }
          join_block = bb_beg();
        }
        if ( peek_token() == 32 )
        {
          next_token();
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              result_flags = 64;
            }
            else if ( warning_enabled(opt_19, &no_effect_warning) )
            {
              ccm_pragma_warning(&no_effect_warning);
            }
          }
          if ( (for_flags & 0x200) == 0 )
            place_new_label(33);
        }
        else
        {
          if ( !condition_constant || constant_truth[0] )
            for_body_unreached = 0;
          else
            for_body_unreached = 64;
          body_flags = statement(for_body_unreached | for_flags & 0x204 | 0x10A);
          if ( opt_50_dialect && (body_flags & 0x80u) != 0 )
            report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_for_text);
          if ( condition_constant && constant_truth[0] && (body_flags & 2) == 0 )
            result_flags = 64;
        }
        if ( (for_flags & 0x200) == 0 )
        {
          continue_block = bb_beg();
          patch_jumps((_DWORD *)continue_jumps, continue_block);
          add_label_action((_DWORD *)current_block, for_continue_label);
          label_symbol = place_new_label(71);
          *(_WORD *)(label_symbol + 18) = 0;
          place_new_label(80);
          if ( increment )
            add_statement_expression((int)increment);
        }
        push_diagnostic_position(increment_position);
        check_const_assignments((int)increment);
        pop_diagnostic_position();
        if ( for_declares && loop_body_flag )
          leave_block_scope(1);
        if ( (for_flags & 0x200) == 0 )
        {
          if ( !condition_constant || !constant_truth[0] )
          {
            bb_beg();
            set_jump_target(branch_block, current_block);
            add_label_action((_DWORD *)current_block, for_test_label);
            add_label_action((_DWORD *)current_block, for_break_label);
          }
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              ccm1q_record_existing(current_block);
              set_jump_target(current_block, join_block);
            }
          }
          else
          {
            for_back_target = join_block;
            for_back_negated = make_logical_not((SdsNodeCandidate *)condition);
            for_back_condition = make_logical_not(for_back_negated);
            for_back_branch = bb_ebcc((ccm1q_node_candidate *)for_back_condition);
            set_jump_target(for_back_branch, for_back_target);
          }
          break_block = bb_beg();
          patch_jumps((_DWORD *)break_jumps, break_block);
          if ( for_declares && loop_body_flag )
          {
            frame_bytes_before = local_frame_bytes - frame_bytes_before;
            if ( frame_bytes_before )
            {
              cxx_emit_scope_destructors(frame_bytes_before);
              scope_frame_bytes[block_nesting_depth] -= frame_bytes_before;
              local_frame_bytes -= frame_bytes_before;
            }
            add_scope_end();
            label_symbol = place_new_label(19);
            *(_WORD *)(label_symbol + 18) = 0;
          }
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case 'P':
        statement_kinds_seen |= 2u;
        goto_flags = clear_flag_40_warned(statement_flags);
        result_flags = 64;
        if ( next_token() == 57 )
        {
          copy_token_name();
          expect_token(32);
          if ( (goto_flags & 0x200) == 0 )
          {
            place_new_label(65);
            label_symbol = new_label_symbol(80);
            close_with_labelled_jump(current_block, label_symbol);
          }
          goto_label_record = find_label_record(&identifier_text);
          if ( *(_BYTE *)(goto_label_record + 8) == 1 )
          {
            if ( (goto_flags & 0x200) == 0 )
              set_jump_target(current_block, *(_DWORD *)(goto_label_record + 12));
            if ( opt_50_dialect )
              cxx_note_defined_goto((const void *)goto_label_record, goto_flags);
          }
          else
          {
            alloc_pool_2b30_12((int *)&pending_goto_slot);
            pending_goto = pending_goto_slot;
            pending_goto_slot[1] = current_block;
            if ( opt_50_dialect )
              pending_goto[2] = cxx_current_scope_mark();
            else
              pending_goto[2] = 0;
            pending_label = goto_label_record;
            *pending_goto = *(_DWORD *)(goto_label_record + 12);
            *(_DWORD *)(pending_label + 12) = pending_goto_slot;
          }
          if ( (goto_flags & 0x200) == 0 )
            bb_beg();
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
        }
        else
        {
          report_syntax_error(str_goto_needs_label_identifier);
        }
        return result_flags;
      case 'Q':
        statement_kinds_seen |= 0x100u;
        if_flags = clear_flag_40_warned(statement_flags);
        if ( (if_flags & 0x200) == 0 )
          place_new_label(36);
        if ( opt_50_dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeaderCandidate *)parse_parenthesized_condition(0);
        if ( opt_50_dialect )
          cxx_convert_condition((SdsNodeCandidate **)&condition, 2);
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( (if_flags & 0x200) == 0 )
        {
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              branch_block = 0;
            }
            else
            {
              ccm1q_record_existing(current_block);
              branch_block = current_block;
            }
          }
          else
          {
            if_false_condition = make_logical_not((SdsNodeCandidate *)condition);
            branch_block = bb_ebcc((ccm1q_node_candidate *)if_false_condition);
          }
          bb_beg();
        }
        if ( !condition_constant || constant_truth[0] )
          then_body_unreached = 0;
        else
          then_body_unreached = 64;
        body_flags = statement(then_body_unreached | if_flags | 0x100);
        if ( (body_flags & 0x80u) != 0 )
        {
          report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_if_text);
          body_flags &= ~0x80u;
        }
        result_flags = body_flags;
        if ( next_token() == 75 )
        {
          if ( (if_flags & 0x200) == 0 )
          {
            if ( (result_flags & 0x40) != 0 )
            {
              join_block = 0;
            }
            else
            {
              ccm1q_record_existing(current_block);
              join_block = current_block;
            }
            bb_beg();
            set_jump_target(branch_block, current_block);
            branch_block = join_block;
          }
          if ( (if_flags & 0x200) == 0 )
            place_new_label(37);
          if ( condition_constant && constant_truth[0] )
            else_body_unreached = 64;
          else
            else_body_unreached = 0;
          body_flags = statement(else_body_unreached | if_flags | 0x100);
          if ( (body_flags & 0x80u) != 0 )
          {
            report_error_with_text(str_statement_after_cannot_be_d, (int)keyword_else_text);
            body_flags &= ~0x80u;
          }
          result_flags = (unsigned __int8)result_flags & (unsigned __int8)body_flags & 0x40 | (result_flags | body_flags) & 0xFFFFFFBF;
        }
        else
        {
          unget_token();
          if ( !condition_constant || !constant_truth[0] )
            result_flags &= ~0x40u;
        }
        if ( (if_flags & 0x200) == 0 && branch_block )
        {
          bb_beg();
          set_jump_target(branch_block, current_block);
        }
        return result_flags;
      case 'U':
        return_flags = clear_flag_40_warned(statement_flags);
        result_flags = 64;
        if ( next_token() == 32 )
        {
          condition = nullptr;
          body_flags = scope_bytes_above(-1);
          if ( (return_flags & 0x200) == 0 && body_flags )
            cxx_emit_scope_destructors(body_flags);
          if ( opt_50_dialect )
          {
            if ( !returns_void && (!cxx_function_record || (*(_BYTE *)(cxx_function_record + 6) & 4) == 0) )
              ccm_raw_template_message(str_missing_return_expression);
          }
          else if ( returns_void || returns_plain_int )
          {
            if ( returns_plain_int && warning_enabled(opt_19, &implicit_int_return_warning) )
            {
              label_entry = current_function_symbol;
              report_warning_with_text(&implicit_int_return_warning, current_function_symbol + 48);
            }
          }
          else
          {
            report_message_0x12(str_return_without_expression);
          }
          if ( opt_50_dialect && cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 8) != 0 )
            cxx_finish_destructor_body();
          if ( (return_flags & 0x200) == 0 )
          {
            place_new_label(34);
            if ( returns_void || !return_in_memory )
            {
              if ( opt_50_dialect && cxx_function_record && (*(_BYTE *)(cxx_function_record + 6) & 4) != 0 )
              {
                constructed_object = cxx_this_symbol();
                constructed_object_node = make_variable_node(constructed_object);
                condition = (SdsTypeHeaderCandidate *)make_indirection(constructed_object_node);
              }
              bb_eret((SdsNodeCandidate *)condition);
            }
            else
            {
              return_memory_without_value(current_block);
            }
            bb_beg();
          }
        }
        else
        {
          unget_token();
          if ( opt_50_dialect )
            cxx_begin_full_expression();
          return_expression = parse_expression(0);
          condition = (SdsTypeHeaderCandidate *)check_const_assignments((int)return_expression);
          expect_token(32);
          if ( returns_void )
          {
            ccm_raw_template_message(str_void_function_cannot_return_a_va);
          }
          else if ( opt_50_dialect && cxx_function_record && (*(_BYTE *)(cxx_function_record + 10) & 4) != 0 )
          {
            ccm_raw_template_message(str_constructor_cannot_return_a_valu);
          }
          else
          {
            if ( (return_flags & 0x200) == 0 )
              place_new_label(34);
            if ( derivation_has_kind8(&return_type) )
            {
              ccm_header_base_step(&return_type, &destination);
              if ( ccm_qualifier_test(&destination, 0x40u, 1u) || !ccm_qualifier_test(condition, 0x40u, 1u) )
              {
                copy_words8(&returned_type, condition);
                returned_class_object = (int)cxx_find_indirection_operand((const SdsNodeCandidate *)condition);
                if ( returned_class_object
                  && !types_assignable(&destination, &returned_type, 32)
                  && (type_base_code(&destination) != 10
                   || type_base_code(&returned_type) != 10
                   || !pointer_targets_compatible(&returned_type, &destination)) )
                {
                  condition = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)condition, &return_type);
                }
              }
              else
              {
                report_message_0x12(str_trying_to_return_const_as_a_non);
              }
              condition = (SdsTypeHeaderCandidate *)cxx_convert_reference_return(&return_type, (SdsNodeCandidate *)condition, 0);
            }
            else
            {
              condition = (SdsTypeHeaderCandidate *)convert_for_assignment(&return_type, (SdsNodeCandidate *)condition, 0);
            }
            if ( condition )
            {
              if ( opt_50_dialect )
              {
                return_scope_bytes = scope_bytes_above(-1);
                cxx_return_with_cleanup((SdsNodeCandidate **)&condition, return_scope_bytes);
              }
              else if ( return_in_memory )
              {
                condition = (SdsTypeHeaderCandidate *)make_address_node(condition);
              }
            }
            else
            {
              condition = (SdsTypeHeaderCandidate *)make_int_constant(0);
            }
            if ( (return_flags & 0x200) != 0 && !statement_kinds_seen )
            {
              append_expression_sequence((SdsNodeCandidate **)&single_expression_record, (SdsNodeCandidate *)condition);
              statement_kinds_seen |= 0x10u;
            }
            if ( (return_flags & 0x200) == 0 )
            {
              bb_eret((SdsNodeCandidate *)condition);
              bb_beg();
            }
          }
        }
        return result_flags;
      case '[':
        statement_kinds_seen |= 4u;
        switch_flags = clear_flag_40_warned(statement_flags);
        if ( (switch_flags & 0x200) == 0 )
          place_new_label(42);
        if ( opt_50_dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeaderCandidate *)parse_parenthesized_condition(0);
        if ( opt_50_dialect )
          cxx_convert_condition((SdsNodeCandidate **)&condition, 3);
        copy_words8(&target_type, condition);
        if ( !ccm_header_is_integer(&target_type) )
        {
          ccm_raw_template_message(str_switch_expression_must_have_inte);
          condition = (SdsTypeHeaderCandidate *)make_int_constant(0);
          target_type.kind_qualifiers = 4;
          target_type.derivation_count = 0;
        }
        if ( (target_type.kind_qualifiers & 0xF) == 0xB )
        {
          target_type.kind_qualifiers = bit_field_kind_code(&target_type);
          target_type.derivation_count = 0;
          condition = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)condition, &target_type);
        }
        qmemcpy(saved_switch_state, &switch_case_type, sizeof(saved_switch_state));
        saved_default_seen = switch_default_seen;
        switch_default_seen = 0;
        if ( (switch_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          saved_break_depth = break_scope_depth;
          break_scope_depth = block_nesting_depth;
        }
        alloc_pool_2b30_88(&switch_table_record);
        switch_table = switch_table_record;
        switch_record = switch_table_record;
        if ( (switch_flags & 0x200) == 0 )
          *(_DWORD *)switch_record = new_label_symbol(43);
        *(_DWORD *)(switch_record + 4) = 0;
        *(_DWORD *)(switch_record + 8) = 0;
        *(_DWORD *)(switch_record + 32) = 0;
        *(_DWORD *)(switch_record + 20) = 0;
        *(_BYTE *)(switch_record + 84) = reset_current_mode();
        *(_BYTE *)(switch_record + 85) = take_pending_mode_flag();
        if ( (switch_flags & 0x200) != 0 )
        {
          switch_value = (int)condition;
          switch_block = current_block;
        }
        else
        {
          bb_esw(switch_table_record, (SdsNodeCandidate *)condition);
          switch_value = *(_DWORD *)(current_block + 48);
          switch_block = current_block;
          bb_beg();
        }
        switch_case_type.kind_qualifiers = arithmetic_conversion_code(&target_type, &target_type);
        switch_case_type.derivation_count = 0;
        switch_case_unsigned = target_type.kind_qualifiers & 0x20;
        switch_type_bytes = backend_type_size_bytes(&target_type);
        *(_BYTE *)(switch_table_record + 86) = 8 * switch_type_bytes;
        case_type_bytes = backend_type_size_bytes(&switch_case_type);
        *(_BYTE *)(switch_table_record + 87) = 8 * case_type_bytes;
        if ( !opt_50_dialect || peek_token() == 39 )
        {
          body_flags = statement(switch_flags & 0x208 | 0x146);
        }
        else
        {
          if ( ++block_nesting_depth == 64 )
            ccm_template_error(str_blknest_2);
          scope_initializer_counts[block_nesting_depth] = 0;
          body_flags = statement(switch_flags & 0x208 | 0x146);
          --block_nesting_depth;
        }
        if ( opt_50_dialect && (body_flags & 0x80u) != 0 )
          report_error_with_text(str_statement_after_cannot_be_d, (int)str_switch);
        if ( (switch_flags & 0x200) == 0 )
        {
          break_block = bb_beg();
          patch_jumps((_DWORD *)break_jumps, break_block);
        }
        if ( !switch_default_seen )
        {
          if ( (switch_flags & 0x200) == 0 )
            set_jump_target(switch_block, current_block);
          body_flags |= 2u;
        }
        switch_record = switch_table_record;
        copy_words8(&switch_value_type, (_DWORD *)switch_value);
        bit_width = 8 * backend_type_size_bytes(&switch_value_type);
        if ( *(char *)(switch_record + 86) == bit_width && *(char *)(switch_record + 87) > bit_width )
        {
          for ( fold_chunk = *(_DWORD **)(switch_record + 4); fold_chunk; fold_chunk = (_DWORD *)*fold_chunk )
          {
            folded_chunk = fold_chunk;
            for ( fold_index = 0; folded_chunk[1] > fold_index; ++fold_index )
              folded_chunk[2 * fold_index + 2] = fold_to_width(folded_chunk[2 * fold_index + 2], bit_width, 0);
          }
          switch_record = switch_table_record;
          *(_BYTE *)(switch_table_record + 87) = bit_width;
          folded_case_bits = fold_to_width(*(_DWORD *)(switch_record + 32), bit_width, 0);
          *(_DWORD *)(switch_record + 32) = folded_case_bits;
          folded_case_minimum = fold_to_width(*(_DWORD *)(switch_record + 12), bit_width, 0);
          *(_DWORD *)(switch_record + 12) = folded_case_minimum;
          folded_case_maximum = fold_to_width(*(_DWORD *)(switch_record + 16), bit_width, 0);
          *(_DWORD *)(switch_record + 16) = folded_case_maximum;
        }
        if ( (switch_flags & 0x200) == 0 )
        {
          restore_jump_list(&break_jumps, saved_break_jumps);
          break_scope_depth = saved_break_depth;
        }
        switch_default_seen = saved_default_seen;
        qmemcpy(&switch_case_type, saved_switch_state, 0x18u);
        if ( (body_flags & 0x40) != 0 && (body_flags & 2) == 0 )
          result_flags = 64;
        if ( (switch_flags & 0x200) == 0 )
          place_new_label(45);
        return result_flags;
      case 'a':
        statement_kinds_seen |= 8u;
        while_flags = clear_flag_40(statement_flags);
        if ( (while_flags & 0x200) == 0 )
        {
          save_jump_list(&break_jumps, saved_break_jumps);
          save_jump_list(&continue_jumps, saved_continue_jumps);
          saved_break_depth = break_scope_depth;
          saved_continue_depth = continue_scope_depth;
          continue_scope_depth = block_nesting_depth;
          break_scope_depth = block_nesting_depth;
          test_label = new_label_symbol(38);
        }
        if ( opt_50_dialect )
          cxx_begin_full_expression();
        condition = (SdsTypeHeaderCandidate *)parse_parenthesized_condition(0);
        if ( opt_50_dialect )
          cxx_convert_condition((SdsNodeCandidate **)&condition, 2);
        condition_constant = constant_condition((int)condition, constant_truth);
        if ( peek_token() == 32 )
        {
          next_token();
          if ( (while_flags & 0x200) == 0 )
          {
            place_new_label(33);
            bb_beg();
            add_label_action((_DWORD *)current_block, test_label);
          }
          if ( condition_constant )
          {
            if ( constant_truth[0] )
            {
              result_flags = 64;
              if ( (while_flags & 0x200) == 0 )
              {
                ccm1q_record_existing(current_block);
                set_jump_target(current_block, current_block);
              }
            }
            else if ( warning_enabled(opt_19, &no_effect_warning) )
            {
              ccm_pragma_warning(&no_effect_warning);
            }
          }
          else if ( (while_flags & 0x200) == 0 )
          {
            while_body_block = current_block;
            while_test_negated = make_logical_not((SdsNodeCandidate *)condition);
            while_test_condition = make_logical_not(while_test_negated);
            while_test_branch = bb_ebcc((ccm1q_node_candidate *)while_test_condition);
            set_jump_target(while_test_branch, while_body_block);
          }
          if ( (while_flags & 0x200) == 0 )
          {
            bb_beg();
            reserved_label = add_label_action((_DWORD *)current_block, 0);
          }
        }
        else
        {
          if ( (while_flags & 0x200) == 0 )
          {
            if ( condition_constant )
            {
              bb_beg();
              continue_block = current_block;
              add_label_action((_DWORD *)current_block, test_label);
              reserved_label = add_label_action((_DWORD *)current_block, 0);
              if ( !constant_truth[0] )
                ccm1q_prepare_record(&break_jumps, 0);
            }
            else
            {
              while_condition_copy = copy_expression_tree(condition);
              while_copy_negated = make_logical_not(while_condition_copy);
              while_copy_condition = make_logical_not(while_copy_negated);
              ccm1q_prepare_node_record(&continue_jumps, (ccm1q_node_candidate *)while_copy_condition);
            }
            bb_beg();
            branch_block = current_block;
          }
          if ( !condition_constant || constant_truth[0] )
            while_body_unreached = 0;
          else
            while_body_unreached = 64;
          body_flags = statement(while_body_unreached | while_flags & 0x204 | 0x10A);
          if ( opt_50_dialect && (body_flags & 0x80u) != 0 )
            report_error_with_text(str_statement_after_cannot_be_d, (int)str_while);
          if ( condition_constant )
          {
            if ( constant_truth[0] && (body_flags & 2) == 0 )
              result_flags = 64;
            if ( (while_flags & 0x200) == 0 )
              ccm1q_prepare_record(&continue_jumps, 0);
          }
          else if ( (while_flags & 0x200) == 0 )
          {
            continue_block = bb_beg();
            patch_jumps((_DWORD *)continue_jumps, continue_block);
            add_label_action((_DWORD *)current_block, test_label);
            reserved_label = add_label_action((_DWORD *)current_block, 0);
            while_back_target = branch_block;
            while_back_negated = make_logical_not((SdsNodeCandidate *)condition);
            while_back_condition = make_logical_not(while_back_negated);
            while_back_branch = bb_ebcc((ccm1q_node_candidate *)while_back_condition);
            set_jump_target(while_back_branch, while_back_target);
          }
          if ( (while_flags & 0x200) == 0 )
          {
            break_block = bb_beg();
            patch_jumps((_DWORD *)break_jumps, break_block);
          }
        }
        if ( (while_flags & 0x200) == 0 )
        {
          label_symbol = place_new_label(66);
          *(_WORD *)(label_symbol + 18) = 0;
          label_symbol = new_label_symbol(80);
          reserved_label->polymorphic_payload_18 = label_symbol;
          restore_jump_list(&break_jumps, saved_break_jumps);
          restore_jump_list(&continue_jumps, saved_continue_jumps);
          break_scope_depth = saved_break_depth;
          continue_scope_depth = saved_continue_depth;
        }
        return result_flags;
      case 'b':
        statement_kinds_seen |= 0x200u;
        asm_flags = clear_flag_40(statement_flags);
        if ( (asm_flags & 0x200) == 0 )
        {
          bb_beg();
          place_new_label(46);
        }
        parse_asm_statement(1, asm_flags & 0x200);
        expect_token(32);
        if ( (asm_flags & 0x200) == 0 )
          bb_beg();
        return result_flags;
      default:
        next_token_value = 0;
        if ( token == 57 )
        {
          copy_token_name();
          LOWORD(name_lookup_cache[0]) = -1;
          goto LABEL_454;
        }
        if ( token != 40 )
          goto LABEL_470;
        unget_token();
        ccm_raw_template_message(str_statement_expected_use_for_n);
        break;
    }
  }
  return result_flags;
}
