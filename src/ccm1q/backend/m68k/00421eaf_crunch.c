/* 00421eaf crunch (BINARY_PREFIX: strings crunch - no barg, crunch: %d) */
/* Complete Hex-Rays-based function421eaf; interior422c28/423c01 stay here.
 * This readable recovery preserves call order, branch topology, qualifiers,
 * unknown field contents and the qualified void-return interfaces. */
#include "ccm_backend_views.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_crunch_en[] __asm__("s_crunch(_en=_004a4c18");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_wantpl_0x_flags_0x_jump[] __asm__("s_,_wantpl=0x%lX,_flags=0x%X,_jump_004a4c24");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern char opt_37 __asm__("DAT_004be677");
extern int __cdecl set_rule_mode(int) __asm__("FUN_004398e0");
extern int get_state() __asm__("FUN_00439914");
extern int __cdecl reads_volatile(SdsTypeHeaderCandidate *snapshot_node) __asm__("FUN_00485fd4");
extern char opt_78 __asm__("DAT_004be6b8");
extern int __cdecl find_reused_register(unsigned int, int, int, int, int) __asm__("FUN_00484db6");
extern void __cdecl backend_copy_node48(ccm1q_node_candidate *conversion_type, ccm1q_node_candidate *source_type) __asm__("FUN_004291a0");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern char backend_opcode_class_flags[] __asm__("DAT_004bd5a0");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *snapshot_node) __asm__("FUN_004866cd");
extern int __cdecl integer_class_of_size(int object_size) __asm__("FUN_00486c62");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl backend_copy_header8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern int parent_rules_for_opcode_66 __asm__("DAT_004bd368");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *snapshot_node) __asm__("FUN_00486135");
extern void __cdecl crunch_node_operands(SdsNodeCandidate *node) __asm__("FUN_004250d5");
extern SdsNodeCandidate *__cdecl ccm_make_register_load(_DWORD *, unsigned int) __asm__("FUN_00421496");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern int __cdecl register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id) __asm__("FUN_00470029");
extern int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class) __asm__("FUN_004701fa");
extern int __cdecl unary_conversion_none(int ignored_opcode, int ignored_type_class) __asm__("FUN_004702a4");
extern int __cdecl backend_prepare_register_rule(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");
extern int __cdecl ccm_is_address_register_id(int operand_register_id) __asm__("FUN_00471155");
extern int __cdecl simple_address_operand(SdsNodeCandidate *node) __asm__("FUN_0043d7f1");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern BOOL __cdecl ccm_is_temporary_register_node(int) __asm__("FUN_0042157d");
extern __int16 backend_opcode_register_classes[] __asm__("DAT_004bd4d0");
extern __int16 register_type_class_masks[] __asm__("DAT_004bc590");
extern SdsNodeCandidate *__cdecl backend_clone_expression_form(ccm1q_node_candidate *, int) __asm__("FUN_004215d8");
extern char split_constant_compound_assignments __asm__("DAT_004ac118");
extern int __cdecl unary_float_conversion(int opcode, int type_class) __asm__("FUN_004702cc");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern BOOL __cdecl operand_reusable(int) __asm__("FUN_00420e1a");
extern int __cdecl rule_register_supports(int, char) __asm__("FUN_0043422a");
extern int parent_rules_for_opcode_53 __asm__("DAT_004bd334");
extern int __cdecl backend_match_parent_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, SdsRuleCandidate *wanted_record, unsigned int class_size_or_flags) __asm__("FUN_0044db64");
extern SdsRuleCandidate **backend_parent_rules_by_opcode[] __asm__("DAT_004bd260");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *snapshot_node, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern int pending_stack_pop_bytes __asm__("DAT_004bcce0");
extern int stack_pop_region_begin __asm__("DAT_004bcce4");
extern int stack_pop_region_end __asm__("DAT_004bcce8");
extern void __cdecl backend_begin_saved_codegen_context() __asm__("FUN_00474a42");
extern void backend_end_saved_codegen_context() __asm__("FUN_00474a6b");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern SdsNodeCandidate *__cdecl ccm1q_construct_86_91(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040dc5e");
extern unsigned int backend_register_masks[24] __asm__("DAT_004bc490");
extern int backend_blocked_register_mask __asm__("DAT_004bdc24");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_crunch_notcrunched[] __asm__("s_crunch_-_notcrunched_004a4c68");
extern char ccm_drop_left_fragment __asm__("DAT_004bd124");
extern int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00489a91");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *snapshot_node) __asm__("FUN_00485a6d");
extern int __cdecl backend_lower_condition_selector(int condition_code, signed __int8 type_class, int *auxiliary_output) __asm__("FUN_00470323");
extern SdsRuleCandidate **__cdecl backend_condition_preparation_rules() __asm__("FUN_00470520");
extern int __cdecl spill_temporary_register(int) __asm__("FUN_004213c7");
extern int __cdecl ccm_any_register_rule_free(SdsRuleCandidate **records) __asm__("FUN_00421354");
extern void backend_prepare_codegen_state() __asm__("FUN_004211db");
extern SdsRuleCandidate **__cdecl backend_alternate_preparation_rules() __asm__("FUN_0047050b");
extern int condition_code_map[] __asm__("DAT_004bd460");
extern SdsDerivationEntryCandidate *__cdecl test_condition(ccm1q_node_candidate *, int *) __asm__("FUN_00421e02");
extern void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");
extern int last_statement_symbol __asm__("DAT_004bd608");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *conversion_type) __asm__("FUN_00486a80");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern char str_bad_non_register_return[] __asm__("s_bad_non-register_return_004a4c80");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern int ccm_note_call_clobbers(void) __asm__("FUN_00483cdb");
extern int __cdecl invalidate_memory_class(int write_type_class) __asm__("FUN_00483dc7");
extern unsigned int char_type_class __asm__("DAT_004bc454");
extern char str_bad_non_register_return_value[] __asm__("s_bad_non-register_return_value_004a4c98");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *snapshot_node) __asm__("FUN_004857aa");
extern char str_crunch_no_barg[] __asm__("s_crunch_-_no_barg_004a4cb8");
extern char *__cdecl format_number(char *stack_offset_text, unsigned int, int) __asm__("FUN_0048f510");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_stk[] __asm__("s_.STK_-%s_004a4ccc");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern void __cdecl emit_stack_pop(int) __asm__("FUN_00474913");
extern char __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char str_eqmark_found_in_tree[] __asm__("s_EQMARK_found_in_tree_004a4cd8");
extern char opt_58 __asm__("DAT_004be698");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_crunch_004a4d08[] __asm__("s_crunch:_%d_004a4d08");
extern int __cdecl constant_condition(int, _BYTE *) __asm__("FUN_00421e60");
extern int branch_always_code __asm__("DAT_004bc814");
extern int condition_never_code __asm__("DAT_004bc790");
extern int ccm_condition_text __asm__("DAT_004bd120");
extern char *branch_condition_names[] __asm__("PTR_DAT_004abfe0");
extern SdsRuleCandidate **__cdecl condition_rule_list(int type_class) __asm__("FUN_004704e2");
extern int __cdecl backend_match_operand_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, unsigned int operand_mask, int wanted_register, unsigned int class_size_or_flags) __asm__("FUN_0045e840");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int backend_pending_rule_bits __asm__("DAT_004bdc68");
extern int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int) __asm__("FUN_0044d0f0");
extern int backend_pending_node_bits __asm__("DAT_004bdc64");
extern char str_crunch_004a4d14[] __asm__("s_crunch_004a4d14");
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");
extern int __cdecl rputs(const char *, FILE *File) __asm__("FUN_0046f698");
extern char *backend_operand_text __asm__("DAT_004bdc50");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_ternary_node(unsigned __int8, unsigned int, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b717");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern void *__cdecl negate_in_place(void *) __asm__("FUN_0045020f");
extern void __cdecl jump_on_condition(int, int, char *Source) __asm__("FUN_0045015f");
extern char str_empty_inverted_jump[4] __asm__("DAT_004a4cf4");
extern int __cdecl jump_pair_first_label(int) __asm__("FUN_004501b6");
extern char str_empty_second_operand_jump[4] __asm__("DAT_004a4cf8");
extern int __cdecl jump_pair_second_label(int) __asm__("FUN_004501e1");
extern void __cdecl clear_and_jump(int, int, char *Source) __asm__("FUN_00450063");
extern char str_empty_always_jump[4] __asm__("DAT_004a4cfc");
extern int __cdecl emit_label_symbol(int, int) __asm__("FUN_00450253");
extern char str_empty_selected_jump[4] __asm__("DAT_004a4cf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern char str_empty_inverted_jump_2[4] __asm__("DAT_004a4d00");
extern SdsRuleCandidate *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_004705b7");
extern int __cdecl store_arm_through_rule(SdsRuleCandidate *rule, SdsNodeCandidate *arm) __asm__("FUN_00424fef");
extern char str_empty_join_jump[4] __asm__("DAT_004a4d04");
extern int __cdecl float_constant_label(SdsTypeHeaderCandidate *snapshot_node, unsigned int *) __asm__("FUN_0044146f");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern char literal_fold_mode __asm__("DAT_004ae81c");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
int __cdecl ccm_normalize_and_lower_node(SdsNodeCandidate *node, SdsRuleCandidate *rule, int request_flags, int *jump_pair, int context_opcode, int *context_operand_slot) __asm__("FUN_00421eaf");

int __cdecl ccm_normalize_and_lower_node(
        SdsNodeCandidate *node,
        SdsRuleCandidate *rule,
        int request_flags,
        int *jump_pair,
        int context_opcode,
        int *context_operand_slot)
{
  SdsNodeCandidate *copied_operand; // eax
  int queried_type_class_1; // eax
  int queried_type_class_2; // eax
  int queried_type_class_3; // eax
  int queried_type_class_4; // eax
  SdsNodeCandidate *folded_operand; // eax
  int return_type_class; // eax
  ccm1q_node_candidate *inverted_condition_node; // eax
  void *inverted_condition_opaque1; // eax
  int first_jump_label; // eax
  int second_jump_label; // eax
  void *inverted_condition_opaque2; // eax
  int second_arm_type_class; // eax
  int third_arm_type_class; // eax
  SdsNodeCandidate *snapshot_copy_node; // eax
  SdsNodeCandidate *zero_value_node; // eax
  SdsNodeCandidate *one_value_node; // eax
  SdsNodeCandidate *typed_one_value_node; // eax
  int result; // eax
  int branch_label_argument1; // [esp-8h] [ebp-17Ch]
  int branch_label_argument2; // [esp-8h] [ebp-17Ch]
  SdsNodeCandidate *typed_zero_value_node; // [esp-8h] [ebp-17Ch]
  int selected_jump_label; // [esp+Ch] [ebp-168h]
  BOOL can_swap_operands; // [esp+38h] [ebp-13Ch]
  SdsDerivationEntryCandidate *literal_derivation_carrier; // [esp+48h] [ebp-12Ch]
  char condition_probe[4]; // [esp+4Ch] [ebp-128h] BYREF
  int third_arm_carrier; // [esp+50h] [ebp-124h]
  SdsDerivationEntryCandidate *second_arm_carrier; // [esp+54h] [ebp-120h]
  char stack_offset_text[12]; // [esp+58h] [ebp-11Ch] BYREF
  unsigned int function_descriptor_word; // [esp+64h] [ebp-110h]
  char needs_hidden_result; // [esp+68h] [ebp-10Ch]
  SdsRuleCandidate **preparation_rule_list; // [esp+6Ch] [ebp-108h]
  int *jump_work_pointer; // [esp+70h] [ebp-104h]
  int jump_pair_work[2]; /* Original contiguous words at EBP-100h/-FCh. */
  SdsRuleCandidate **records; // [esp+7Ch] [ebp-F8h]
  int auxiliary_output; // [esp+80h] [ebp-F4h] BYREF
  SdsDerivationEntryCandidate *condition_carrier; // [esp+84h] [ebp-F0h]
  char saved_parent_mode; // [esp+88h] [ebp-ECh]
  BOOL keep_assignment_node; // [esp+8Ch] [ebp-E8h]
  SdsRuleCandidate *rhs_wanted_rule; // [esp+90h] [ebp-E4h]
  SdsRuleCandidate *lhs_wanted_rule; // [esp+94h] [ebp-E0h]
  SdsRuleCandidate *prepared_child_rule; // [esp+98h] [ebp-DCh]
  ccm1q_node_candidate *temporary_assignment_node; // [esp+9Ch] [ebp-D8h]
  int constant_bit_mask; // [esp+A0h] [ebp-D4h]
  SdsDerivationEntryCandidate *nested_operand_carrier; // [esp+A4h] [ebp-D0h]
  SdsTypeHeaderCandidate *nested_right_type_view; // [esp+A8h] [ebp-CCh]
  ccm1q_u32 constant_operand_word; // [esp+ACh] [ebp-C8h]
  SdsTypeHeaderCandidate *swapped_type_view; // [esp+B0h] [ebp-C4h]
  ccm1q_u32 other_operand_word; // [esp+B4h] [ebp-C0h]
  SdsTypeHeaderCandidate *swapped_left_type_view; // [esp+B8h] [ebp-BCh]
  int children_prepared; // [esp+BCh] [ebp-B8h]
  int use_rhs_rule_list; // [esp+C0h] [ebp-B4h]
  SdsNodeCandidate *false_value_node; // [esp+C4h] [ebp-B0h]
  int right_type_class; // [esp+C8h] [ebp-ACh]
  int third_or_mode_word; // [esp+CCh] [ebp-A8h]
  int other_opcode; // [esp+D0h] [ebp-A4h]
  SdsNodeCandidate *operand_node; // [esp+D4h] [ebp-A0h] BYREF
  BOOL saved_operand_predicate; // [esp+D8h] [ebp-9Ch]
  SdsRuleCandidate **condition_rules; // [esp+DCh] [ebp-98h]
  BOOL constant_fold_candidate; // [esp+E0h] [ebp-94h]
  int first_type_class; // [esp+E4h] [ebp-90h]
  int selection_flags; // [esp+E8h] [ebp-8Ch]
  bool track_node_context; // [esp+ECh] [ebp-88h]
  SdsTypeHeaderCandidate conversion_type; // [esp+F0h] [ebp-84h] BYREF
  unsigned int class_size_or_flags; // [esp+F8h] [ebp-7Ch]
  backend_saved_words12 saved_context;
  char restore_policy_on_exit; // [esp+108h] [ebp-6Ch]
  SdsTypeHeaderCandidate *node_or_type_view; // [esp+10Ch] [ebp-68h]
  int requires_nonregister_path; // [esp+110h] [ebp-64h] BYREF
  SdsTypeHeaderCandidate source_type; // [esp+114h] [ebp-60h] BYREF
  int replacement_opcode; // [esp+11Ch] [ebp-58h]
  int allowed_register_mask; // [esp+120h] [ebp-54h]
  SdsTypeHeaderCandidate *third_arm_type_view; // [esp+124h] [ebp-50h]
  int join_label; // [esp+128h] [ebp-4Ch]
  SDSRuleCandidate *result_rule_view; // [esp+12Ch] [ebp-48h]
  int opcode; // [esp+130h] [ebp-44h]
  SdsNodeCandidate *rewritten_operand; // [esp+134h] [ebp-40h]
  SdsNodeCandidate *second_operand_node; // [esp+138h] [ebp-3Ch]
  int branch_label; // [esp+13Ch] [ebp-38h]
  int operand_register_id; // [esp+140h] [ebp-34h]
  ccm1q_node_candidate snapshot_node; // [esp+144h] [ebp-30h] BYREF

  if ( opt_37 )
  {
    lib_printf(str_crunch_en);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x_jump, rule, request_flags, jump_pair, context_opcode, context_operand_slot);
    dump_expression_node((int)codegen_expression_root);
  }
  if ( opt_78 )
  {
    if ( get_state() || !reads_volatile(&node->type_header) )
    {
      restore_policy_on_exit = 0;
    }
    else
    {
      restore_policy_on_exit = 1;
      set_rule_mode(1);
    }
  }
  track_node_context = context_opcode != 59 || !context_operand_slot || (SdsNodeCandidate *)*context_operand_slot != node;
  if ( track_node_context )
  {
    if ( context_operand_slot )
      find_reused_register((unsigned int)node, request_flags & 0x10, 0, context_opcode, *context_operand_slot == (_DWORD)node);
    else
      find_reused_register((unsigned int)node, request_flags & 0x10, 0, context_opcode, 0);
  }
  backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
  /* Iterate in-place opcode/operand rewrites; reload the48-byte snapshot
   * after each mutation. Only the+ / comparison paths have named semantics
   * in the handoff; other numeric opcode cases stay explicit. */
  while ( 1 )
  {
    while ( 1 )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      opcode = (char)snapshot_node.opcode_0a;
      if ( (backend_opcode_class_flags[(char)snapshot_node.opcode_0a] & 0x10) != 0 || opcode == 19 )
        break;
      children_prepared = 0;
      use_rhs_rule_list = 0;
      if ( opcode == 72
        && *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 16
        && *(_BYTE *)(snapshot_node.high_or_right_20 + 10) != 16 )
      {
        node_or_type_view = &node->type_header;
        node->value_or_left_1c = snapshot_node.high_or_right_20;
        BACKEND_RIGHT_WORD(node_or_type_view) = snapshot_node.value_or_left_1c;
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      if ( (request_flags & 1) != 0 && opcode == 83 )
      {
        while ( 1 )
        {
          node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c;
          other_operand_word = snapshot_node.high_or_right_20;
          if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) != 8
            || (BACKEND_NODE_FLAGS(node_or_type_view) & 8) != 0 )
          {
            if ( *(_BYTE *)(other_operand_word + 10) != 8 || (*(_WORD *)(other_operand_word + 8) & 8) != 0 )
              break;
            swapped_left_type_view = node_or_type_view;
            node_or_type_view = (SdsTypeHeaderCandidate *)other_operand_word;
            other_operand_word = (ccm1q_u32)swapped_left_type_view;
          }
          class_size_or_flags = backend_type_size_bytes((SdsTypeHeaderCandidate *)&snapshot_node);
          if ( (int)class_size_or_flags < 2
            || ((-1 << (4 * class_size_or_flags)) & (int)BACKEND_LEFT_CARRIER(node_or_type_view)) != 0
            || get_state()
            && *(_BYTE *)(other_operand_word + 10) != 10
            && (*(_BYTE *)(other_operand_word + 10) != 25 || *(_BYTE *)(*(_DWORD *)(other_operand_word + 28) + 10) != 10) )
          {
            break;
          }
          conversion_type.derivation_count = 0;
          conversion_type.kind_qualifiers = integer_class_of_size((int)class_size_or_flags >> 1);
          if ( !conversion_type.kind_qualifiers )
            break;
          if ( (snapshot_node.type_00.kind_qualifiers_00 & 0x20) != 0 )
            conversion_type.kind_qualifiers |= 0x20u;
          rewritten_operand = backend_copy_expression_node(&snapshot_node);
          rewritten_operand = backend_convert_expression_type(rewritten_operand, &conversion_type);
          node_or_type_view = &node->type_header;
          backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          if ( (char)snapshot_node.opcode_0a != opcode )
          {
            opcode = (char)snapshot_node.opcode_0a;
            break;
          }
        }
      }
      if ( (request_flags & 1) != 0 && (backend_opcode_class_flags[opcode] & 8) != 0 )
      {
        while ( 1 )
        {
          node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c;
          constant_operand_word = snapshot_node.high_or_right_20;
          if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) != 83 )
          {
            swapped_type_view = node_or_type_view;
            node_or_type_view = (SdsTypeHeaderCandidate *)constant_operand_word;
            constant_operand_word = (ccm1q_u32)swapped_type_view;
          }
          if ( BACKEND_NODE_OPCODE(node_or_type_view) != 83
            || *(_BYTE *)(constant_operand_word + 10) != 8
            || (*(_WORD *)(constant_operand_word + 8) & 8) != 0 )
          {
            break;
          }
          nested_operand_carrier = BACKEND_LEFT_CARRIER(node_or_type_view);
          nested_right_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
          if ( BYTE2(nested_operand_carrier[1].kind_or_flags) != 8 || (nested_operand_carrier[1].kind_or_flags & 8) != 0 )
          {
            if ( BACKEND_NODE_OPCODE(nested_right_type_view) != 8 || (BACKEND_NODE_FLAGS(nested_right_type_view) & 8) != 0 )
              break;
            swapped_type_view = (SdsTypeHeaderCandidate *)nested_operand_carrier;
            nested_operand_carrier = (SdsDerivationEntryCandidate *)nested_right_type_view;
            nested_right_type_view = swapped_type_view;
          }
          class_size_or_flags = backend_type_size_bytes((SdsTypeHeaderCandidate *)&snapshot_node);
          if ( (int)class_size_or_flags < 2 )
            break;
          constant_bit_mask = -1 << (4 * class_size_or_flags);
          if ( (*(_DWORD *)(constant_operand_word + 28) & constant_bit_mask) != 0
            || (BACKEND_LEFT_WORD((SdsTypeHeaderCandidate *)nested_operand_carrier) & constant_bit_mask) != 0
            || get_state()
            && BACKEND_NODE_OPCODE(nested_right_type_view) != 10
            && (BACKEND_NODE_OPCODE(nested_right_type_view) != 25 || BYTE2(BACKEND_LEFT_CARRIER(nested_right_type_view)[1].kind_or_flags) != 10) )
          {
            break;
          }
          conversion_type.derivation_count = 0;
          conversion_type.kind_qualifiers = integer_class_of_size((int)class_size_or_flags >> 1);
          if ( !conversion_type.kind_qualifiers )
            break;
          conversion_type.kind_qualifiers |= 0x20u;
          snapshot_node.value_or_left_1c = (ccm1q_u32)backend_convert_expression_type(
                                                      (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
                                                      &conversion_type);
          snapshot_node.high_or_right_20 = (ccm1q_u32)backend_convert_expression_type(
                                                      (SdsNodeCandidate *)snapshot_node.high_or_right_20,
                                                      &conversion_type);
          backend_copy_header8(&snapshot_node, &conversion_type);
          backend_copy_node48((ccm1q_node_candidate *)node, &snapshot_node);
        }
      }
      if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 || opcode == 19 )
        break;
      if ( (request_flags & 1) != 0 && (request_flags & 8) == 0 )
      {
        if ( opcode == 83 && parent_rules_for_opcode_66 )
        {
          node_or_type_view = &node->type_header;
          opcode = 66;
          node->opcode = 66;
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
        }
        else if ( opcode == 72 )
        {
          node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
          if ( *(_BYTE *)(snapshot_node.high_or_right_20 + 10) == 16 )
          {
            backend_copy_header8(&conversion_type, node_or_type_view);
            backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)BACKEND_LEFT_CARRIER(node_or_type_view));
            backend_copy_header8(node_or_type_view, &conversion_type);
            node_or_type_view = &node->type_header;
            opcode = 87;
            node->opcode = 87;
            backend_copy_header8(node_or_type_view, int_type_header);
            backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          }
        }
      }
      class_size_or_flags = backend_type_class((SdsTypeHeaderCandidate *)&snapshot_node);
      node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c;
      first_type_class = backend_type_class((SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c);
      if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
        operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
      else
        operand_register_id = -1;
      if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
        right_type_class = backend_type_class((SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20);
      if ( backend_normalized_opcodes[opcode]
        && (opcode == 25 && register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
         || (backend_opcode_class_flags[opcode] & 0x40) != 0 && binary_float_conversion(opcode, first_type_class, right_type_class)
         || (backend_opcode_class_flags[opcode] & 0x20) != 0 && unary_conversion_none(opcode, first_type_class)) )
      {
        crunch_node_operands(node);
        use_rhs_rule_list = 1;
        children_prepared = 1;
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = ccm_make_register_load(rewritten_operand, 0xFFFFFFFF);
        node_or_type_view = &node->type_header;
        backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
        opcode = 51;
      }
      if ( rule && rule->node_opcode == 10 && ccm_is_address_register_id(rule->opcode_dependent_aux) && simple_address_operand(node) )
      {
        backend_prepare_register_rule(rule, 0);
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = ccm_make_register_load(rewritten_operand, rule->opcode_dependent_aux);
        backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
        ccm_normalize_and_lower_node(node, rule, request_flags, nullptr, context_opcode, context_operand_slot);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
        break;
      }
      if ( backend_normalized_opcodes[opcode] || opcode == 64 && (snapshot_node.third_or_mode_24 & 2) != 0 )
      {
        if ( ccm_is_address_register_id(-1) )
        {
          if ( simple_address_operand(node) )
          {
            if ( context_opcode == 51 )
            {
              if ( context_operand_slot )
              {
                node_or_type_view = (SdsTypeHeaderCandidate *)*context_operand_slot;
                if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
                {
                  if ( ccm_is_address_register_id((int)BACKEND_LEFT_CARRIER(node_or_type_view)) )
                  {
                    backend_copy_header8(&conversion_type, node_or_type_view);
                    copied_operand = backend_copy_expression_node(node_or_type_view);
                    temporary_assignment_node = (ccm1q_node_candidate *)make_node(0x33u, (unsigned int)copied_operand, (unsigned int)node, &conversion_type);
                    ccm_normalize_and_lower_node((SdsNodeCandidate *)temporary_assignment_node, nullptr, request_flags, nullptr, 51, context_operand_slot);
                    backend_copy_node48((ccm1q_node_candidate *)node, temporary_assignment_node);
                    backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
                    opcode = (char)snapshot_node.opcode_0a;
                    children_prepared = 1;
                    if ( (backend_opcode_class_flags[(char)snapshot_node.opcode_0a] & 0x10) != 0 )
                      break;
                  }
                }
              }
            }
          }
        }
        if ( backend_normalized_opcodes[opcode] || opcode == 64 && (snapshot_node.third_or_mode_24 & 2) != 0 )
        {
          if ( opcode == 72 || opcode == 74 || opcode == 83 || opcode == 84 || opcode == 85 )
          {
            other_opcode = *(char *)(snapshot_node.high_or_right_20 + 10);
            if ( other_opcode != 10 && other_opcode != 16 && other_opcode != 8 )
            {
              if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 10
                || (!track_node_context
                  ? (can_swap_operands = 0)
                  : (can_swap_operands = find_reused_register(snapshot_node.value_or_left_1c, request_flags & 0x10, 1, (char)snapshot_node.opcode_0a, 1) != -1),
                    can_swap_operands) )
              {
                node_or_type_view = &node->type_header;
                node->value_or_left_1c = snapshot_node.high_or_right_20;
                BACKEND_RIGHT_WORD(node_or_type_view) = snapshot_node.value_or_left_1c;
                backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
              }
            }
          }
          if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
          {
            class_size_or_flags = *(char *)(snapshot_node.value_or_left_1c + 10);
            if ( class_size_or_flags == 8 || class_size_or_flags == 12 )
            {
              ccm_normalize_and_lower_node(
                (SdsNodeCandidate *)snapshot_node.high_or_right_20,
                nullptr,
                0,
                nullptr,
                (char)snapshot_node.opcode_0a,
                (int *)&snapshot_node.value_or_left_1c);
              if ( track_node_context )
                find_reused_register(snapshot_node.value_or_left_1c, request_flags & 0x10, 0, (char)snapshot_node.opcode_0a, 1);
              children_prepared = 1;
            }
          }
          if ( ccm_is_temporary_register_node(snapshot_node.value_or_left_1c) )
          {
            rewritten_operand = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
          }
          else if ( (opcode == 72 || opcode == 83 || opcode == 85 || opcode == 84)
                 && ccm_is_temporary_register_node(snapshot_node.high_or_right_20) )
          {
            rewritten_operand = (SdsNodeCandidate *)snapshot_node.high_or_right_20;
            node->value_hi_or_right_20 = snapshot_node.value_or_left_1c;
          }
          else
          {
            rewritten_operand = ccm_make_register_load((_DWORD *)snapshot_node.value_or_left_1c, 0xFFFFFFFF);
          }
          if ( opcode == 64 )
            opcode = 65;
          else
            opcode = backend_normalized_opcodes[opcode];
          node_or_type_view = &node->type_header;
          node->opcode = opcode;
          BACKEND_NODE_FLAGS(node_or_type_view) = 0;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)rewritten_operand;
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          if ( children_prepared )
          {
            prepared_child_rule = rule;
            if ( !rule
              || (LOWORD(allowed_register_mask) = backend_opcode_register_classes[opcode], !(_WORD)allowed_register_mask)
              || ((unsigned __int16)register_type_class_masks[rule->opcode_dependent_aux] & (unsigned __int16)allowed_register_mask) == 0 )
            {
              prepared_child_rule = nullptr;
            }
            ccm_normalize_and_lower_node(
              (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
              prepared_child_rule,
              16,
              nullptr,
              (char)snapshot_node.opcode_0a,
              nullptr);
          }
        }
      }
      if ( split_constant_compound_assignments )
      {
        if ( opcode != 51 && (backend_opcode_class_flags[opcode] & 4) != 0 )
        {
          other_opcode = *(char *)(snapshot_node.high_or_right_20 + 10);
          if ( (backend_opcode_class_flags[other_opcode] & 0x10) != 0
            && *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 19
            && track_node_context
            && find_reused_register(snapshot_node.value_or_left_1c, request_flags & 0x10, 2, (char)snapshot_node.opcode_0a, 1) != -1 )
          {
            rewritten_operand = backend_copy_expression_node(&snapshot_node);
            snapshot_node.high_or_right_20 = (ccm1q_u32)rewritten_operand;
            snapshot_node.opcode_0a = 51;
            snapshot_node.flags_08 = 0;
            snapshot_node.value_or_left_1c = (ccm1q_u32)backend_clone_expression_form(
                                                        (ccm1q_node_candidate *)snapshot_node.value_or_left_1c,
                                                        0);
            backend_copy_node48((ccm1q_node_candidate *)node, &snapshot_node);
            opcode = 51;
            if ( track_node_context )
              find_reused_register(rewritten_operand->value_or_left_1c, request_flags & 0x10, 0, (char)rewritten_operand->opcode, 1);
          }
        }
      }
      if ( opcode == 51 && !use_rhs_rule_list )
      {
        node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
        other_opcode = *(char *)(snapshot_node.high_or_right_20 + 10);
        if ( other_opcode == 16 || other_opcode == 17 )
        {
          if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 10
            || (queried_type_class_1 = backend_type_class(node_or_type_view), unary_float_conversion(other_opcode, queried_type_class_1)) )
          {
            if ( backend_normalized_opcodes[other_opcode] )
            {
              second_operand_node = (SdsNodeCandidate *)snapshot_node.high_or_right_20;
              node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
              *(_BYTE *)(snapshot_node.high_or_right_20 + 10) = 51;
              BACKEND_RIGHT_WORD(node_or_type_view) = BACKEND_LEFT_CARRIER(node_or_type_view);
              backend_copy_header8(node_or_type_view, &snapshot_node);
              BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)snapshot_node.value_or_left_1c;
              node_or_type_view = &node->type_header;
              node->opcode = backend_normalized_opcodes[other_opcode];
              opcode = BACKEND_NODE_OPCODE_SIGNED(node_or_type_view);
              BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)second_operand_node;
              backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
            }
          }
        }
      }
      if ( opcode == 51 && !use_rhs_rule_list )
      {
        second_operand_node = (SdsNodeCandidate *)snapshot_node.high_or_right_20;
        node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
        if ( backend_normalized_opcodes[*(char *)(snapshot_node.high_or_right_20 + 10)] )
        {
          saved_operand_predicate = header_is_bit_field(&snapshot_node);
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          opcode = (char)snapshot_node.opcode_0a;
          class_size_or_flags = backend_type_class((SdsTypeHeaderCandidate *)&snapshot_node);
          node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c;
          first_type_class = backend_type_class((SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c);
          if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
            operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
          else
            operand_register_id = -1;
          if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
            right_type_class = backend_type_class((SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20);
          if ( (opcode == 25 && !saved_operand_predicate && (class_size_or_flags = register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)) != 0
             || (backend_opcode_class_flags[opcode] & 0x40) != 0
             && (class_size_or_flags = binary_float_conversion(opcode, first_type_class, right_type_class)) != 0
             || (backend_opcode_class_flags[opcode] & 0x20) != 0 && (class_size_or_flags = unary_conversion_none(opcode, first_type_class)) != 0)
            && (class_size_or_flags == 1 || operand_reusable((int)node)) )
          {
            crunch_node_operands(second_operand_node);
            if ( track_node_context )
              find_reused_register(node->value_or_left_1c, 1, 0, (char)node->opcode, 1);
            use_rhs_rule_list = 1;
            children_prepared = 1;
          }
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
          opcode = (char)snapshot_node.opcode_0a;
        }
      }
      if ( opcode == 51 && !use_rhs_rule_list )
      {
        node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c;
        if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 10 )
        {
          operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
          other_opcode = *(char *)(snapshot_node.high_or_right_20 + 10);
          if ( operand_register_id != -1 && ((backend_opcode_class_flags[other_opcode] & 0x40) != 0 || other_opcode == 25) )
          {
            replacement_opcode = backend_normalized_opcodes[other_opcode];
            if ( replacement_opcode )
            {
              if ( ((unsigned __int16)backend_opcode_register_classes[replacement_opcode]
                  & (unsigned __int16)register_type_class_masks[operand_register_id]) != 0
                && operand_reusable((int)node)
                && (!ccm_is_address_register_id(operand_register_id) || !simple_address_operand((SdsNodeCandidate *)snapshot_node.high_or_right_20)) )
              {
                node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
                second_operand_node = *(SdsNodeCandidate **)(snapshot_node.high_or_right_20 + 28);
                first_type_class = backend_type_class(&second_operand_node->type_header);
                if ( other_opcode != 25 )
                {
                  third_arm_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
                  right_type_class = backend_type_class(third_arm_type_view);
                }
                operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
                backend_copy_header8(&conversion_type, (_DWORD *)snapshot_node.value_or_left_1c);
                class_size_or_flags = backend_type_class(&conversion_type);
                if ( other_opcode == 25
                  && !register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
                  && (queried_type_class_2 = backend_type_class((SdsTypeHeaderCandidate *)&snapshot_node), queried_type_class_2 == class_size_or_flags)
                  && (queried_type_class_3 = backend_type_class((SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20), queried_type_class_3 == class_size_or_flags)
                  && rule_register_supports(operand_register_id, first_type_class)
                  || other_opcode != 25
                  && right_type_class == first_type_class
                  && (class_size_or_flags == first_type_class
                   || (conversion_type.kind_qualifiers ^= 0x20u,
                       queried_type_class_4 = backend_type_class(&conversion_type),
                       queried_type_class_4 == first_type_class))
                  && !binary_float_conversion(other_opcode, first_type_class, right_type_class) )
                {
                  backend_copy_header8(&conversion_type, second_operand_node);
                  backend_copy_header8(operand_node, &conversion_type);
                  operand_node = make_node(0x33u, (unsigned int)operand_node, (unsigned int)second_operand_node, &conversion_type);
                  node_or_type_view = &node->type_header;
                  opcode = replacement_opcode;
                  node->opcode = replacement_opcode;
                  BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)operand_node;
                  if ( other_opcode != 25 )
                    BACKEND_RIGHT_WORD(node_or_type_view) = third_arm_type_view;
                  backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
                }
              }
            }
          }
        }
      }
      /* Dispatch an existing rule list after preparing its operands. */
      if ( backend_parent_rules_by_opcode[opcode] && opcode != 31 && opcode != 59 )
      {
        if ( opcode == 52 )
        {
          if ( parent_rules_for_opcode_53 )
          {
            second_operand_node = (SdsNodeCandidate *)snapshot_node.high_or_right_20;
            if ( *(_BYTE *)(snapshot_node.high_or_right_20 + 10) == 16 )
            {
              node_or_type_view = &node->type_header;
              opcode = 53;
              node->opcode = 53;
              backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
              node_or_type_view = &second_operand_node->type_header;
              backend_copy_header8(&conversion_type, second_operand_node);
              third_arm_type_view = (SdsTypeHeaderCandidate *)BACKEND_LEFT_CARRIER(node_or_type_view);
              backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)third_arm_type_view);
              backend_copy_header8(node_or_type_view, &conversion_type);
            }
          }
        }
        class_size_or_flags = request_flags & 0x51;
        if ( use_rhs_rule_list )
        {
          class_size_or_flags |= 2u;
          backend_match_parent_rule_list(
            backend_parent_rules_by_opcode[*(char *)(snapshot_node.high_or_right_20 + 10)],
            node,
            rule,
            class_size_or_flags);
        }
        else
        {
          constant_fold_candidate = opcode == 34 || opcode == 64;
          selection_flags = 0;
          if ( children_prepared
            || (opcode == 33 || opcode == 51)
            && (opcode != 33 || (other_opcode = *(char *)(snapshot_node.value_or_left_1c + 10), (backend_opcode_class_flags[other_opcode] & 2) == 0))
            && (opcode != 33 || (snapshot_node.flags_08 & 0x40) == 0)
            && (opcode != 51 || ccm_is_address_register_id(-1) && simple_address_operand((SdsNodeCandidate *)snapshot_node.high_or_right_20)) )
          {
            if ( !children_prepared )
              selection_flags = 256;
          }
          else
          {
            if ( opcode == 51
              && (node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c,
                  *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 10)
              && BACKEND_LEFT_CARRIER(node_or_type_view) == (SdsDerivationEntryCandidate *)-1 )
            {
              rhs_wanted_rule = rule;
            }
            else
            {
              rhs_wanted_rule = nullptr;
            }
            if ( opcode == 51 )
            {
              keep_assignment_node = !ccm_qualifier_test((SdsTypeHeaderCandidate *)&snapshot_node, 0x80u, 2u)
                 || !ccm_same_expression(snapshot_node.high_or_right_20, snapshot_node.value_or_left_1c);
              ccm_normalize_and_lower_node(
                (SdsNodeCandidate *)snapshot_node.high_or_right_20,
                rhs_wanted_rule,
                0,
                nullptr,
                (char)snapshot_node.opcode_0a,
                (int *)&snapshot_node.value_or_left_1c);
              if ( keep_assignment_node )
              {
                if ( ccm_same_expression(snapshot_node.high_or_right_20, snapshot_node.value_or_left_1c) )
                {
                  backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)snapshot_node.value_or_left_1c);
                  backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
                  break;
                }
              }
            }
            lhs_wanted_rule = rule;
            if ( !rule
              || (LOWORD(allowed_register_mask) = backend_opcode_register_classes[opcode], !(_WORD)allowed_register_mask)
              || ((unsigned __int16)register_type_class_masks[rule->opcode_dependent_aux] & (unsigned __int16)allowed_register_mask) == 0 )
            {
              lhs_wanted_rule = nullptr;
            }
            if ( opcode == 33 )
            {
              saved_context.word00 = pending_stack_pop_bytes;
              saved_context.word04 = stack_pop_region_begin;
              saved_context.word08 = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            ccm_normalize_and_lower_node(
              (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
              lhs_wanted_rule,
              !constant_fold_candidate ? 0x10 : 0,
              nullptr,
              (char)snapshot_node.opcode_0a,
              nullptr);
            if ( opcode == 33 )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_context.word00;
              stack_pop_region_begin = saved_context.word04;
              stack_pop_region_end = saved_context.word08;
            }
            if ( opcode != 51 && (backend_opcode_class_flags[opcode] & 0x40) != 0 )
              ccm_normalize_and_lower_node(
                (SdsNodeCandidate *)snapshot_node.high_or_right_20,
                rhs_wanted_rule,
                0,
                nullptr,
                (char)snapshot_node.opcode_0a,
                (int *)&snapshot_node.value_or_left_1c);
            if ( opcode == 51 && (!ccm_is_address_register_id(-1) || !simple_address_operand((SdsNodeCandidate *)snapshot_node.high_or_right_20)) )
              selection_flags = 256;
          }
          if ( constant_fold_candidate
            && *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 8
            && (*(_WORD *)(snapshot_node.value_or_left_1c + 8) & 8) == 0
            && (opcode == 34
             || *(_BYTE *)(snapshot_node.high_or_right_20 + 10) == 8
             && (*(_WORD *)(snapshot_node.high_or_right_20 + 8) & 8) == 0) )
          {
            if ( opcode == 34 )
            {
              folded_operand = make_logical_not((SdsNodeCandidate *)snapshot_node.value_or_left_1c);
              rewritten_operand = make_logical_not(folded_operand);
            }
            else
            {
              rewritten_operand = ccm1q_construct_86_91(
                                   (int)snapshot_node.third_or_mode_24 >> 8,
                                   (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
                                   (SdsNodeCandidate *)snapshot_node.high_or_right_20);
            }
            node_or_type_view = &node->type_header;
            opcode = 8;
            node->opcode = 8;
            BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)rewritten_operand->value_or_left_1c;
          }
          if ( opcode == 30
            && types_compatible(
                 (SdsTypeHeaderCandidate *)&snapshot_node,
                 (SdsTypeHeaderCandidate *)snapshot_node.value_or_left_1c) )
          {
            node_or_type_view = &node->type_header;
            backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)snapshot_node.value_or_left_1c);
            backend_copy_header8(node_or_type_view, &snapshot_node);
          }
          else if ( opcode != 8 )
          {
            if ( (opcode == 52 || opcode == 54 || opcode == 69 || opcode == 71 || opcode == 70)
              && *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 19
              && (*(_WORD *)(snapshot_node.value_or_left_1c + 8) & 1) != 0
              && *(_BYTE *)(snapshot_node.high_or_right_20 + 10) == 10
              && (backend_register_masks[*(_DWORD *)(snapshot_node.high_or_right_20 + 28)]
                & backend_blocked_register_mask) == 0 )
            {
              node->value_or_left_1c = snapshot_node.high_or_right_20;
              node->value_hi_or_right_20 = snapshot_node.value_or_left_1c;
              backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
            }
            if ( opcode == 33 )
            {
              if ( track_node_context )
                find_reused_register(snapshot_node.value_or_left_1c, 0, 0, (char)snapshot_node.opcode_0a, 1);
              saved_context.word00 = pending_stack_pop_bytes;
              saved_context.word04 = stack_pop_region_begin;
              saved_context.word08 = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            else if ( selection_flags )
            {
              if ( opcode != 51 )
                ccm_template_error(str_crunch_notcrunched);
              if ( track_node_context )
                find_reused_register(snapshot_node.high_or_right_20, request_flags & 0x10, 0, (char)snapshot_node.opcode_0a, 0);
              if ( *(_BYTE *)(snapshot_node.value_or_left_1c + 10) == 19 && track_node_context )
                find_reused_register(snapshot_node.value_or_left_1c, 1, 0, (char)snapshot_node.opcode_0a, 1);
            }
            if ( opcode != 33 || (snapshot_node.flags_08 & 0x40) == 0 )
            {
              saved_parent_mode = ccm_drop_left_fragment;
              ccm_drop_left_fragment = context_opcode == 4;
              backend_match_parent_rule_list(backend_parent_rules_by_opcode[opcode], node, rule, selection_flags | class_size_or_flags);
              ccm_drop_left_fragment = saved_parent_mode;
            }
            if ( opcode == 33 )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_context.word00;
              stack_pop_region_begin = saved_context.word04;
              stack_pop_region_end = saved_context.word08;
            }
          }
        }
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
        break;
      }
      if ( (backend_opcode_class_flags[opcode] & 8) != 0 )
      {
        auxiliary_output = 0;
        node_or_type_view = &node->type_header;
        node->opcode = 64;
        BACKEND_THIRD_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)(opcode << 8);
        if ( opcode == 86 || opcode == 87 )
          BACKEND_THIRD_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)((int)BACKEND_THIRD_CARRIER(node_or_type_view) | 1);
        node_or_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
        class_size_or_flags = backend_type_class(node_or_type_view);
        if ( BACKEND_NODE_OPCODE(node_or_type_view) == 8 && (BACKEND_NODE_FLAGS(node_or_type_view) & 8) == 0 )
          ccm_header_is_integer(node_or_type_view);
        condition_carrier = (SdsDerivationEntryCandidate *)backend_lower_condition_selector(opcode, class_size_or_flags, &auxiliary_output);
        if ( auxiliary_output )
          node->flags_or_third_24 |= 2u;
        records = backend_condition_preparation_rules();
        if ( records )
        {
          if ( !ccm_any_register_rule_free(records) )
            spill_temporary_register((int)*records);
        }
        else
        {
          backend_prepare_codegen_state();
        }
        ccm_normalize_and_lower_node(node, nullptr, 1, nullptr, context_opcode, context_operand_slot);
        node_or_type_view = &node->type_header;
        if ( !node->value_or_left_1c )
          BACKEND_LEFT_CARRIER(node_or_type_view) = condition_carrier;
        goto refresh_node_snapshot;
      }
      if ( opcode == 18 )
      {
        if ( (request_flags & 1) == 0 )
        {
          preparation_rule_list = backend_alternate_preparation_rules();
          if ( preparation_rule_list )
          {
            if ( !ccm_any_register_rule_free(preparation_rule_list) )
              spill_temporary_register((int)*preparation_rule_list);
          }
          else
          {
            backend_prepare_codegen_state();
          }
        }
        if ( jump_pair )
        {
          if ( (snapshot_node.third_or_mode_24 & 1) != 0 )
          {
            jump_pair_work[0] = jump_pair[1];
            jump_pair_work[1] = *jump_pair;
          }
          else
          {
            jump_pair_work[0] = *jump_pair;
            jump_pair_work[1] = jump_pair[1];
          }
          jump_work_pointer = jump_pair_work;
        }
        else
        {
          jump_work_pointer = nullptr;
        }
        if ( (snapshot_node.third_or_mode_24 & 1) != 0 )
          class_size_or_flags = condition_code_map[(_DWORD)test_condition((ccm1q_node_candidate *)snapshot_node.value_or_left_1c, jump_work_pointer)];
        else
          class_size_or_flags = (unsigned int)test_condition((ccm1q_node_candidate *)snapshot_node.value_or_left_1c, jump_work_pointer);
        if ( jump_work_pointer )
        {
          if ( (snapshot_node.third_or_mode_24 & 1) != 0 )
          {
            jump_pair[1] = jump_pair_work[0];
            *jump_pair = jump_pair_work[1];
          }
          else
          {
            jump_pair[1] = jump_pair_work[1];
            *jump_pair = jump_pair_work[0];
          }
        }
        node_or_type_view = &node->type_header;
        node->opcode = 5;
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)class_size_or_flags;
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      else if ( opcode == 20 )
      {
        operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
        ccm_normalize_and_lower_node(
          (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
          nullptr,
          16,
          nullptr,
          20,
          nullptr);
        node_or_type_view = &operand_node->type_header;
        if ( operand_node->opcode != 19 )
        {
          backend_materialize_expression(operand_node, 0);
          node_or_type_view = &operand_node->type_header;
        }
        operand_node = (SdsNodeCandidate *)BACKEND_LEFT_CARRIER(node_or_type_view);
        node_or_type_view = &node->type_header;
        backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)operand_node);
        backend_copy_header8(node_or_type_view, &snapshot_node);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      else if ( (backend_opcode_class_flags[opcode] & 2) != 0 )
      {
        if ( last_statement_symbol )
          *(_DWORD *)(last_statement_symbol + 8) |= 0x10u;
        backend_prepare_codegen_state();
        if ( opcode == 48 )
        {
          operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
          ccm_normalize_and_lower_node(
            (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
            nullptr,
            0,
            nullptr,
            48,
            nullptr);
          ccm_release_tree_registers((int)operand_node);
          node_or_type_view = &node->type_header;
          opcode = 31;
          node->opcode = 31;
          BACKEND_LEFT_CARRIER(node_or_type_view) = *(SdsDerivationEntryCandidate **)&node_or_type_view[4].kind_qualifiers;
          backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
        }
        backend_copy_header8(&source_type, (_DWORD *)snapshot_node.value_or_left_1c);
        ccm_header_base_step(&source_type, &conversion_type);
        needs_hidden_result = 0;
        if ( !header_is_void(&conversion_type) )
        {
          return_type_class = backend_type_class(&conversion_type);
          result_rule_view = (SDSRuleCandidate *)backend_select_result_rule(return_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            if ( opcode != 59 )
            {
              if ( context_opcode == 51 && context_operand_slot && *(_BYTE *)(*context_operand_slot + 10) == 19 )
              {
                saved_context.word00 = pending_stack_pop_bytes;
                saved_context.word04 = stack_pop_region_begin;
                saved_context.word08 = stack_pop_region_end;
                backend_begin_saved_codegen_context();
                second_operand_node = backend_clone_expression_form(*(ccm1q_node_candidate **)(*context_operand_slot + 28), 0);
                backend_end_saved_codegen_context();
                pending_stack_pop_bytes = saved_context.word00;
                stack_pop_region_begin = saved_context.word04;
                stack_pop_region_end = saved_context.word08;
              }
              else
              {
                ccm_template_error(str_bad_non_register_return);
              }
              node_or_type_view = &node->type_header;
              opcode = 59;
              node->opcode = 59;
              needs_hidden_result = 1;
              BACKEND_RIGHT_WORD(node_or_type_view) = second_operand_node;
              backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
            }
          }
        }
        third_or_mode_word = snapshot_node.third_or_mode_24;
        operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
        saved_context.word00 = pending_stack_pop_bytes;
        saved_context.word04 = stack_pop_region_begin;
        saved_context.word08 = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        ccm_normalize_and_lower_node(
          operand_node,
          nullptr,
          0,
          nullptr,
          needs_hidden_result == 0 ? 0 : 0x3B,
          needs_hidden_result == 0 ? nullptr : (int *)&operand_node);
        backend_match_parent_rule_list(backend_parent_rules_by_opcode[opcode], node, nullptr, 0);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.word00;
        stack_pop_region_begin = saved_context.word04;
        stack_pop_region_end = saved_context.word08;
        ccm_release_tree_registers((int)operand_node);
        scratch_registers_used |= scratch_registers;
        ccm_note_call_clobbers();
        invalidate_memory_class(char_type_class);
        node_or_type_view = &node->type_header;
        if ( context_opcode == 4 || header_is_void(node_or_type_view) )
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 4;
        }
        else if ( requires_nonregister_path )
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 19;
          BACKEND_NODE_FLAGS(node_or_type_view) = 0;
          if ( context_opcode == 51 && context_operand_slot && *(_BYTE *)(*context_operand_slot + 10) == 19 )
            operand_node = backend_clone_expression_form(*(ccm1q_node_candidate **)(*context_operand_slot + 28), 0);
          else
            ccm_template_error(str_bad_non_register_return_value);
          node_or_type_view = &node->type_header;
          node->value_or_left_1c = (unsigned int)operand_node;
        }
        else
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 10;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)result_rule_view->opcode_dependent_aux;
          backend_prepare_register_rule((SdsRuleCandidate *)result_rule_view, 0);
        }
        function_descriptor_word = ccm_function_descriptor(&source_type);
        if ( !function_descriptor_word )
          ccm_template_error(str_crunch_no_barg);
        if ( (*(_BYTE *)(function_descriptor_word + 4) & 2) != 0 )
        {
          if ( ccm_internal_stack_adjustment )
          {
            format_number(stack_offset_text, third_or_mode_word, 0);
            lib_fprintf(asm_output, str_stk, stack_offset_text);
          }
        }
        else
        {
          emit_stack_pop(third_or_mode_word);
        }
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
      }
      else if ( opcode == 49 || opcode == 50 )
      {
        operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
        ccm_normalize_and_lower_node(
          (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
          nullptr,
          0,
          nullptr,
          context_opcode,
          context_operand_slot);
        ccm_release_tree_registers((int)operand_node);
        node_or_type_view = &node->type_header;
        if ( opcode != 50 )
          backend_copy_header8(&conversion_type, node_or_type_view);
        third_arm_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
        backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)third_arm_type_view);
        if ( opcode != 50 )
          backend_copy_header8(node_or_type_view, &conversion_type);
refresh_node_snapshot:
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      else
      {
        if ( opcode == 96 || opcode == 97 )
        {
          if ( opt_58 && ccm_header_is_integer(&node->type_header) )
            ccm_pragma_warning(str_eqmark_found_in_tree);
          goto lower_conditional_node;
        }
        ccm1q_table_failure(str_crunch_004a4d08, opcode);
      }
    }
    opcode = (char)snapshot_node.opcode_0a;
    if ( (request_flags & 1) != 0 && opcode != 5 )
    {
      if ( snapshot_node.opcode_0a != 8 || (snapshot_node.flags_08 & 8) != 0 )
      {
        node_or_type_view = &node->type_header;
        node->opcode = 34;
        snapshot_copy_node = backend_copy_expression_node(&snapshot_node);
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)snapshot_copy_node;
        backend_copy_header8(node_or_type_view, int_type_header);
        ccm_normalize_and_lower_node(node, nullptr, 1, nullptr, context_opcode, context_operand_slot);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node);
      }
      else
      {
        constant_condition((int)node, condition_probe);
        node_or_type_view = &node->type_header;
        node->opcode = 5;
        if ( condition_probe[0] )
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)branch_always_code;
        else
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)condition_never_code;
        backend_copy_header8(node_or_type_view, int_type_header);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      goto restore_policy_and_return;
    }
    if ( (request_flags & 1) != 0 || opcode != 5 )
      break;
    ccm_condition_text = (int)branch_condition_names[snapshot_node.value_or_left_1c];
    condition_rules = condition_rule_list(snapshot_node.value_or_left_1c);
    rewritten_operand = backend_copy_expression_node(&snapshot_node);
    rewritten_operand = ccm_make_register_load(rewritten_operand, 0xFFFFFFFF);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
    rewritten_operand = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
    backend_match_operand_rule_list(
      condition_rules,
      (SdsNodeCandidate *)snapshot_node.value_or_left_1c,
      ccm_busy_register_mask,
      -1,
      0);
    if ( backend_pending_node_bits && *(_BYTE *)(backend_pending_rule_bits + 5) == 10 )
    {
      result_rule_view = (SDSRuleCandidate *)backend_pending_rule_bits;
      load((SdsRuleCandidate *)backend_pending_rule_bits, (SdsNodeCandidate *)backend_pending_node_bits, 64);
      if ( !backend_match_operand_rule_list(condition_rules, rewritten_operand, 0, -1, 0) )
        ccm_template_error(str_crunch_004a4d14);
      backend_invalidate_register_mask(backend_register_masks[result_rule_view->opcode_dependent_aux]);
      rputs(backend_operand_text, asm_output);
      node_or_type_view = &node->type_header;
      backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
      backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      goto restore_policy_and_return;
    }
    node_or_type_view = (SdsTypeHeaderCandidate *)snapshot_node.high_or_right_20;
    rewritten_operand = backend_copy_expression_node((const void *)snapshot_node.high_or_right_20);
    opcode = 96;
    zero_value_node = make_int_constant(0);
    typed_zero_value_node = backend_convert_expression_type(zero_value_node, (SdsTypeHeaderCandidate *)&snapshot_node);
    one_value_node = make_int_constant(1u);
    typed_one_value_node = backend_convert_expression_type(one_value_node, (SdsTypeHeaderCandidate *)&snapshot_node);
    rewritten_operand = make_ternary_node(
                         opcode,
                         (unsigned int)rewritten_operand,
                         (unsigned int)typed_one_value_node,
                         (unsigned int)typed_zero_value_node,
                         &snapshot_node);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
lower_conditional_node:
    /* The original three operand slots drive this conditional route. */
    operand_node = (SdsNodeCandidate *)snapshot_node.value_or_left_1c;
    second_operand_node = (SdsNodeCandidate *)snapshot_node.high_or_right_20;
    third_arm_type_view = (SdsTypeHeaderCandidate *)snapshot_node.third_or_mode_24;
    if ( (request_flags & 1) != 0 )
    {
      third_arm_carrier = -1;
      second_arm_carrier = (SdsDerivationEntryCandidate *)-1;
      if ( second_operand_node->opcode == 8 && (second_operand_node->flags_candidate & 8) == 0 )
        second_arm_carrier = test_condition((ccm1q_node_candidate *)second_operand_node, nullptr);
      if ( BACKEND_NODE_OPCODE(third_arm_type_view) == 8 && (BACKEND_NODE_FLAGS(third_arm_type_view) & 8) == 0 )
        third_arm_carrier = (int)test_condition((ccm1q_node_candidate *)third_arm_type_view, nullptr);
      if ( second_arm_carrier == (SdsDerivationEntryCandidate *)-1 || third_arm_carrier == -1 )
      {
        if ( jump_pair )
        {
          if ( second_arm_carrier == (SdsDerivationEntryCandidate *)-1 )
          {
            branch_label = ccm_new_internal_name_id();
            branch_label_argument1 = branch_label;
            inverted_condition_opaque1 = negate_in_place(operand_node);
            jump_on_condition((int)inverted_condition_opaque1, branch_label_argument1, str_empty_inverted_jump);
            saved_context.word00 = pending_stack_pop_bytes;
            saved_context.word04 = stack_pop_region_begin;
            saved_context.word08 = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            first_jump_label = jump_pair_first_label((int)jump_pair);
            jump_on_condition((int)second_operand_node, first_jump_label, str_empty_second_operand_jump);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.word00;
            stack_pop_region_begin = saved_context.word04;
            stack_pop_region_end = saved_context.word08;
            second_jump_label = jump_pair_second_label((int)jump_pair);
            clear_and_jump(branch_always_code, second_jump_label, str_empty_always_jump);
            emit_label_symbol(branch_label, 8);
            saved_context.word00 = pending_stack_pop_bytes;
            saved_context.word04 = stack_pop_region_begin;
            saved_context.word08 = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_carrier = test_condition((ccm1q_node_candidate *)third_arm_type_view, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.word00;
            stack_pop_region_begin = saved_context.word04;
            stack_pop_region_end = saved_context.word08;
            node_or_type_view = &node->type_header;
            node->opcode = 5;
            BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
            backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          }
          else
          {
            if ( (SdsDerivationEntryCandidate *)branch_always_code == second_arm_carrier )
              selected_jump_label = jump_pair_first_label((int)jump_pair);
            else
              selected_jump_label = jump_pair_second_label((int)jump_pair);
            jump_on_condition((int)operand_node, selected_jump_label, str_empty_selected_jump);
            saved_context.word00 = pending_stack_pop_bytes;
            saved_context.word04 = stack_pop_region_begin;
            saved_context.word08 = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_carrier = test_condition((ccm1q_node_candidate *)third_arm_type_view, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.word00;
            stack_pop_region_begin = saved_context.word04;
            stack_pop_region_end = saved_context.word08;
            node_or_type_view = &node->type_header;
            node->opcode = 5;
            BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
            backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
          }
        }
      }
      else
      {
        if ( (SdsDerivationEntryCandidate *)third_arm_carrier == second_arm_carrier )
        {
          operand_node = effects_of((int)operand_node);
          if ( operand_node )
          {
            node_or_type_view = &node->type_header;
            node->value_or_left_1c = (unsigned int)operand_node;
            backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
            ccm_normalize_and_lower_node(operand_node, nullptr, 0, nullptr, 4, nullptr);
            ccm_release_tree_registers((int)operand_node);
          }
        }
        else if ( (SdsDerivationEntryCandidate *)branch_always_code == second_arm_carrier )
        {
          second_arm_carrier = test_condition((ccm1q_node_candidate *)operand_node, jump_pair);
        }
        else
        {
          inverted_condition_node = (ccm1q_node_candidate *)negate_in_place(operand_node);
          second_arm_carrier = test_condition(inverted_condition_node, jump_pair);
        }
        node_or_type_view = &node->type_header;
        node->opcode = 5;
        BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
    }
    if ( (char)snapshot_node.opcode_0a == opcode )
    {
      branch_label = ccm_new_internal_name_id();
      branch_label_argument2 = branch_label;
      inverted_condition_opaque2 = negate_in_place(operand_node);
      jump_on_condition((int)inverted_condition_opaque2, branch_label_argument2, str_empty_inverted_jump_2);
      if ( second_operand_node )
      {
        saved_context.word00 = pending_stack_pop_bytes;
        saved_context.word04 = stack_pop_region_begin;
        saved_context.word08 = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != 96 || header_is_void(second_operand_node) )
        {
          ccm_normalize_and_lower_node(second_operand_node, nullptr, 0, nullptr, 0, nullptr);
        }
        else
        {
          second_arm_type_class = backend_type_class(&second_operand_node->type_header);
          result_rule_view = (SDSRuleCandidate *)backend_select_arm_result_rule(second_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            ccm_normalize_and_lower_node(second_operand_node, nullptr, 0, nullptr, 0, nullptr);
            store_arm_through_rule((SdsRuleCandidate *)result_rule_view, (SdsNodeCandidate *)second_operand_node);
          }
          else
          {
            ccm_normalize_and_lower_node(second_operand_node, (SdsRuleCandidate *)result_rule_view, 0, nullptr, 0, nullptr);
            load((SdsRuleCandidate *)result_rule_view, second_operand_node, 0);
          }
        }
        if ( third_arm_type_view )
          ccm_release_tree_registers((int)second_operand_node);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.word00;
        stack_pop_region_begin = saved_context.word04;
        stack_pop_region_end = saved_context.word08;
      }
      false_value_node = make_int_constant(0);
      node_or_type_view = &node->type_header;
      node->value_hi_or_right_20 = (unsigned int)false_value_node;
      backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      join_label = ccm_new_internal_name_id();
      clear_and_jump(branch_always_code, join_label, str_empty_join_jump);
      emit_label_symbol(branch_label, 8);
      if ( third_arm_type_view )
      {
        saved_context.word00 = pending_stack_pop_bytes;
        saved_context.word04 = stack_pop_region_begin;
        saved_context.word08 = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != 96 || header_is_void(third_arm_type_view) )
        {
          ccm_normalize_and_lower_node((SdsNodeCandidate *)third_arm_type_view, nullptr, 0, nullptr, 0, nullptr);
        }
        else
        {
          third_arm_type_class = backend_type_class(third_arm_type_view);
          result_rule_view = (SDSRuleCandidate *)backend_select_arm_result_rule(third_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            ccm_normalize_and_lower_node((SdsNodeCandidate *)third_arm_type_view, nullptr, 0, nullptr, 0, nullptr);
            store_arm_through_rule((SdsRuleCandidate *)result_rule_view, (SdsNodeCandidate *)third_arm_type_view);
          }
          else
          {
            ccm_normalize_and_lower_node(
              (SdsNodeCandidate *)third_arm_type_view,
              (SdsRuleCandidate *)result_rule_view,
              0,
              nullptr,
              0,
              nullptr);
            load((SdsRuleCandidate *)result_rule_view, (SdsNodeCandidate *)third_arm_type_view, 0);
          }
        }
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.word00;
        stack_pop_region_begin = saved_context.word04;
        stack_pop_region_end = saved_context.word08;
      }
      if ( opcode == 96 )
      {
        node_or_type_view = &node->type_header;
        if ( !third_arm_type_view )
          third_arm_type_view = &second_operand_node->type_header;
        backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)third_arm_type_view);
        backend_copy_header8(node_or_type_view, &snapshot_node);
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      else
      {
        if ( third_arm_type_view || second_operand_node )
        {
          if ( third_arm_type_view )
            ccm_release_tree_registers((int)third_arm_type_view);
          else
            ccm_release_tree_registers((int)second_operand_node);
        }
        node_or_type_view = &node->type_header;
        node->opcode = 4;
        backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
      }
      emit_label_symbol(join_label, 8);
    }
  }
  if ( snapshot_node.opcode_0a == 8
    && (snapshot_node.flags_08 & 8) == 0
    && literal_fold_mode
    && (literal_fold_mode == 1 || context_opcode != 4 && context_opcode != 51)
    && ccm_header_is_floating(&snapshot_node) )
  {
    snapshot_node.type_00.kind_qualifiers_00 |= 0x40u;
    literal_derivation_carrier = (SdsDerivationEntryCandidate *)float_constant_label(
                                           (SdsTypeHeaderCandidate *)&snapshot_node,
                                           &snapshot_node.value_or_left_1c);
    rewritten_operand = make_symbol_value(literal_derivation_carrier, (SdsTypeHeaderCandidate *)&snapshot_node, 0);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_node_candidate *)node_or_type_view);
  }
restore_policy_and_return:
  result = opt_78;
  if ( opt_78 )
  {
    result = restore_policy_on_exit;
    if ( restore_policy_on_exit )
      return set_rule_mode(0);
  }
  return result;
}
