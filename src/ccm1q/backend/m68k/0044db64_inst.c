/* 0044db64 inst (BINARY_PREFIX: strings inst: ..., inst - notcrunched) */
/* Complete function0044db64 recovered from own typed Hex-Rays DB copy.
 * Rule order, short-circuit order, signed opcode reads, packed low/high scores,
 * unknown snapshot words and recursive operand swapping are preserved.
 */
#include "ccm_matcher_views.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_inst_aplist_0x_en[] __asm__("s_inst(_aplist=0x%lX,_en=_004a7624");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_wantpl_0x_flags_0x[] __asm__("s_,_wantpl=0x%lX,_flags=0x%X_)_004a763c");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern char opt_37 __asm__("DAT_004be677");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_inst_0[] __asm__("s_inst_0_004a765c");
extern __int16 register_type_class_masks[] __asm__("DAT_004bc590");
extern __int16 backend_opcode_register_classes[] __asm__("DAT_004bd4d0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *node_or_type_view) __asm__("FUN_00486135");
extern int __cdecl backend_query_type_selector(SdsTypeHeaderCandidate *node_or_type_view) __asm__("FUN_0046fea0");
extern int __cdecl backend_copy_header8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl backend_copy_node48(ccm1q_node_candidate *destination, ccm1q_node_candidate *saved_assignment_source) __asm__("FUN_004291a0");
extern unsigned int backend_register_masks[24] __asm__("DAT_004bc490");
extern int backend_blocked_register_mask __asm__("DAT_004bdc24");
extern int backend_context_register_mask __asm__("DAT_004a8468");
extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
extern char opt_55 __asm__("DAT_004be695");
extern int __cdecl simple_address_operand(SdsNodeCandidate *node) __asm__("FUN_0043d7f1");
extern int __cdecl backend_match_operand_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, unsigned int operand_mask, int wanted_register, unsigned int flags) __asm__("FUN_0045e840");
extern SdsRuleCandidate *pea_push_rule_list __asm__("PTR_DAT_004b22a0");
extern char *__cdecl lib_strchr(const char *Str, int type_selector) __asm__("_strchr");
extern char *type_selector_sets __asm__("PTR_DAT_004acff0");
extern char backend_opcode_class_flags[] __asm__("DAT_004bd5a0");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char *backend_operand_text __asm__("DAT_004bdc50");
extern int backend_operand_mask __asm__("DAT_004bdc58");
extern _DWORD backend_operand_header_words[2] __asm__("DAT_004bdc5c");
extern int backend_pending_node_bits __asm__("DAT_004bdc64");
extern int backend_pending_rule_bits __asm__("DAT_004bdc68");
extern int backend_pending_score_bits __asm__("DAT_004bdc6c");
extern void __cdecl backend_release_operand_text(int) __asm__("FUN_0041a6ee");
extern int backend_auxiliary_operand_mask __asm__("DAT_004bdc88");
extern int backend_auxiliary_node_bits __asm__("DAT_004bdc94");
extern int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask) __asm__("FUN_0044da2c");
extern char str_inst_using_plate_0x_rbusy_0x[] __asm__("s_inst:_using_plate_0x%lX_rbusy=0x_004a7664");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern SdsTypeHeaderCandidate ccm_left_header __asm__("DAT_004bcd08");
extern SdsTypeHeaderCandidate ccm_right_header __asm__("DAT_004bccf8");
extern void __cdecl close_call_spills(int) __asm__("FUN_0048168b");
extern unsigned int __cdecl backend_expand_rule_template(SdsRuleCandidate *record, SdsNodeCandidate *node, unsigned int excluded_mask, char *left_buffer, char *right_buffer) __asm__("FUN_0046ddc0");
extern int __cdecl save_registers(int) __asm__("FUN_0041f21d");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl rputs(const char *, FILE *File) __asm__("FUN_0046f698");
extern char ccm_output_storage __asm__("DAT_004bcd20");
extern int __cdecl restore_registers(int) __asm__("FUN_0041f7ad");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern unsigned int __cdecl ccm_bind_special_temporary(int, SdsTypeHeaderCandidate *) __asm__("FUN_004842ba");
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");
extern int __cdecl invalidate_reuse_through(int) __asm__("FUN_00483a16");
extern int __cdecl invalidate_memory_class(int write_type_class) __asm__("FUN_00483dc7");
extern int __cdecl trkadd(unsigned int, SdsNodeCandidate *) __asm__("FUN_0048474a");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
extern char str_return_from_inst_en_0x[] __asm__("s_return_from_inst_(en=0x_004a7698");
extern char str_paren_colon_newline[] __asm__("DAT_004a76b0");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern SdsReuseEntryCandidate *__cdecl invalidate_flagged_expressions(unsigned __int16) __asm__("FUN_0048395c");
extern char str_inst_data[] __asm__("s_inst_data_004a768c");
extern void __cdecl strip_operators(ccm1q_node_candidate *) __asm__("FUN_00421a29");
extern int backend_auxiliary_operand_text __asm__("DAT_004bdc80");
extern int backend_auxiliary_rule_bits __asm__("DAT_004bdc98");
extern int backend_auxiliary_score_bits __asm__("DAT_004bdc9c");
extern int __cdecl report_message_0x29(char *Source) __asm__("FUN_00418e49");
extern char str_coding[] __asm__("s_coding_004a75e8");
extern FILE *__cdecl side_expression(int, int, FILE *Stream) __asm__("FUN_00471b9b");
extern FILE error_output_file __asm__("DAT_004b60c0");
extern char str_inst_no_match_and_not_crunched[] __asm__("s_inst:_no_match_and_not_crunched,_004a76b4");
extern SdsRuleCandidate *__cdecl select_push_operand_rule(void) __asm__("FUN_00470fea");
extern int __cdecl backend_normalize_and_lower_node(SdsNodeCandidate *node, SdsRuleCandidate *rule, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
extern char str_inst_notcrunched[] __asm__("s_inst_-_notcrunched_004a76e8");
extern int __cdecl tree_has_opcode19(SdsNodeCandidate *) __asm__("FUN_00420d9e");
extern char str_inst_no_match_or_almost_match_f[] __asm__("s_inst:_no_match_or_almost_match_f_004a76fc");
extern int __cdecl split_compound_assignment(SdsNodeCandidate *) __asm__("FUN_0044f8ea");
extern int __cdecl test_bit_field(SdsNodeCandidate *destination, int) __asm__("FUN_0044fabb");
extern int __cdecl assign_bit_field(SdsNodeCandidate *) __asm__("FUN_0044fc0f");
extern char str_inst_last_gasp_try_moving_to_me[] __asm__("s_inst:_last_gasp_try_moving_to_me_004a7724");
extern void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");
extern BOOL __cdecl is_direct_operand_opcode(int) __asm__("FUN_0044f8a6");
extern SdsNodeCandidate *__cdecl backend_clone_expression_form(ccm1q_node_candidate *, int) __asm__("FUN_004215d8");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern BOOL __cdecl ccm_is_temporary_register_node(int) __asm__("FUN_0042157d");
extern int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int) __asm__("FUN_0044d0f0");
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask) __asm__("FUN_00483d69");
extern SdsNodeCandidate *__cdecl ccm_make_register_store(_DWORD *, unsigned int) __asm__("FUN_004214e2");
extern int __cdecl find_register_node(SdsNodeCandidate *node, int) __asm__("FUN_00420a13");
extern SdsNodeCandidate *__cdecl prepend_register_store(SdsNodeCandidate *node, SdsNodeCandidate *destination, unsigned int register_id) __asm__("FUN_0042152e");
int __cdecl backend_match_parent_rule_list(SdsRuleCandidate **rule_list, SdsNodeCandidate *node, SdsRuleCandidate *wanted_rule, unsigned int flags) __asm__("FUN_0044db64");

int __cdecl backend_match_parent_rule_list(
        SdsRuleCandidate **rule_list,
        SdsNodeCandidate *node,
        SdsRuleCandidate *wanted_rule,
        unsigned int flags)
{
  int destination_type_class; // eax
  SdsRuleCandidate *push_operand_rule; // eax
  __int16 condition_operand_swap_score; // [esp+10h] [ebp-14Ch]
  __int16 right_auxiliary_swap_score; // [esp+14h] [ebp-148h]
  __int16 left_auxiliary_swap_score; // [esp+18h] [ebp-144h]
  __int16 left_right_swap_score; // [esp+1Ch] [ebp-140h]
  SdsNodeCandidate *saved_right_node; // [esp+20h] [ebp-13Ch]
  unsigned __int8 right_register; // [esp+24h] [ebp-138h]
  SdsNodeCandidate *saved_left_node; // [esp+28h] [ebp-134h]
  SdsNodeCandidate *saved_auxiliary_node; // [esp+2Ch] [ebp-130h]
  unsigned __int8 auxiliary_register; // [esp+30h] [ebp-12Ch]
  unsigned __int8 left_register; // [esp+34h] [ebp-128h]
  ccm1q_node_candidate *saved_destination_operand; // [esp+38h] [ebp-124h]
  unsigned int loaded_register_mask; // [esp+3Ch] [ebp-120h]
  int materialized_operand; // [esp+40h] [ebp-11Ch]
  unsigned int destination_operand_slot; // [esp+44h] [ebp-118h] BYREF
  int right_opcode_for_assignment; // [esp+48h] [ebp-114h]
  unsigned int preserved_register_mask; // [esp+4Ch] [ebp-110h]
  int right_opcode_for_rule; // [esp+50h] [ebp-10Ch]
  struct SdsRuleCandidate **next_right_rule; // [esp+54h] [ebp-108h]
  struct SdsRuleCandidate *right_rule_probe; // [esp+58h] [ebp-104h]
  char *left_operand_text; // [esp+5Ch] [ebp-100h]
  unsigned int left_operand_mask; // [esp+64h] [ebp-F8h]
  _DWORD left_header_words[2]; // [esp+68h] [ebp-F4h] BYREF
  SdsNodeCandidate *pending_left_node; // [esp+70h] [ebp-ECh]
  SdsRuleCandidate *pending_left_rule; // [esp+74h] [ebp-E8h]
  int left_score; // [esp+78h] [ebp-E4h]
  int type_selector; // [esp+7Ch] [ebp-E0h]
  int operand_opcode; // [esp+80h] [ebp-DCh]
  SdsNodeCandidate *left_node; // [esp+84h] [ebp-D8h]
  backend_match_state32 best_right_match; // [esp+88h] [ebp-D4h] BYREF
  unsigned int consider_auxiliary_operand; // [esp+A8h] [ebp-B4h]
  int required_temporary_count; // [esp+ACh] [ebp-B0h]
  SdsRuleCandidate **next_parent_rule; // [esp+B0h] [ebp-ACh]
  SdsRuleCandidate *best_parent_rule; // [esp+B4h] [ebp-A8h]
  backend_match_state32 best_auxiliary_match; // [esp+B8h] [ebp-A4h] BYREF
  BOOL restricted_condition_mode; // [esp+D8h] [ebp-84h]
  int wanted_register; // [esp+DCh] [ebp-80h]
  unsigned int allow_normalization_fallback; // [esp+E0h] [ebp-7Ch]
  char *right_operand_text; // [esp+E4h] [ebp-78h]
  int right_operand_mask; // [esp+ECh] [ebp-70h]
  _DWORD right_header_words[2]; // [esp+F0h] [ebp-6Ch] BYREF
  int pending_right_node; // [esp+F8h] [ebp-64h]
  int pending_right_rule; // [esp+FCh] [ebp-60h]
  int right_score; // [esp+100h] [ebp-5Ch]
  SdsTypeHeaderCandidate *node_or_type_view; // [esp+104h] [ebp-58h]
  backend_match_state32 best_left_match; // [esp+108h] [ebp-54h] BYREF
  SdsNodeCandidate *rewritten_operand; // [esp+128h] [ebp-34h]
  SdsRuleCandidate *candidate_rule; // [esp+12Ch] [ebp-30h]
  unsigned int operand_match_flags; // [esp+130h] [ebp-2Ch]
  char replace_assignment_with_register; // [esp+134h] [ebp-28h]
  int opcode; // [esp+138h] [ebp-24h]
  SdsNodeCandidate *right_node; // [esp+13Ch] [ebp-20h]
  SdsRuleCandidate *single_rule_list[2]; // [esp+140h] [ebp-1Ch] BYREF
  int node_replaced; // [esp+148h] [ebp-14h]
  int node_type_class_bit; // [esp+14Ch] [ebp-10h]
  unsigned int assignment_return_flag; // [esp+150h] [ebp-Ch]
  int best_temporary_count; // [esp+154h] [ebp-8h]
  unsigned int request_value_flag; // [esp+158h] [ebp-4h]
  unsigned int remaining_flags; // [esp+170h] [ebp+14h]

  if ( opt_37 )
  {
    lib_printf(str_inst_aplist_0x_en, rule_list);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x, wanted_rule, flags);
    dump_expression_node((int)codegen_expression_root);
  }
  replace_assignment_with_register = 0;
  consider_auxiliary_operand = flags & 2;
  request_value_flag = flags & 1;
  assignment_return_flag = flags & 0x10;
  allow_normalization_fallback = flags & 0x100;
  remaining_flags = flags & 0xFFFFFEFF;
  next_parent_rule = rule_list;
  if ( !rule_list )
    ccm_template_error(str_inst_0);
  node_or_type_view = &node->type_header;
  opcode = (char)node->opcode;
  if ( wanted_rule
    && (opcode == 51 && BYTE2(BACKEND_LEFT_CARRIER(node_or_type_view)[1].kind_or_flags) == 10
     || ((unsigned __int16)register_type_class_masks[wanted_rule->opcode_dependent_aux]
       & (unsigned __int16)backend_opcode_register_classes[opcode]) != 0) )
  {
    wanted_register = wanted_rule->opcode_dependent_aux;
  }
  else
  {
    wanted_register = -1;
  }
  if ( opcode == 34 || opcode == 64 || opcode == 65 || opcode == 66 )
    operand_match_flags = 0;
  else
    operand_match_flags = 32;
  restricted_condition_mode = (opcode == 64 || opcode == 65) && ((int)BACKEND_THIRD_CARRIER(node_or_type_view) & 1) == 0;
  left_node = (SdsNodeCandidate *)BACKEND_LEFT_CARRIER(node_or_type_view);
  right_node = (SdsNodeCandidate *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_or_type_view);
  type_selector = backend_type_class(node_or_type_view);
  node_type_class_bit = 1 << type_selector;
  if ( type_selector == 19 )
    type_selector = backend_query_type_selector(node_or_type_view);
  else
    type_selector = 0;
  if ( opcode == 51 )
  {
    node_or_type_view = &left_node->type_header;
    if ( left_node->opcode == 10 && BACKEND_LEFT_CARRIER(node_or_type_view) == (SdsDerivationEntryCandidate *)-1 )
    {
      node_or_type_view = &right_node->type_header;
      if ( right_node->opcode == 10
        && (backend_register_masks[(int)BACKEND_LEFT_CARRIER(node_or_type_view)] & backend_blocked_register_mask) == 0 )
      {
        node_or_type_view = &node->type_header;
        backend_copy_header8(left_header_words, node);
        backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)right_node);
        backend_copy_header8(node_or_type_view, left_header_words);
        return 1;
      }
    }
  }
  if ( opcode == 33 && ccm_internal_stack_adjustment )
  {
    if ( !opt_55
      && simple_address_operand((SdsNodeCandidate *)node->value_or_left_1c)
      && backend_match_operand_rule_list(&pea_push_rule_list, node, 0, -1, 0) )
    {
      backend_context_register_mask = 0;
    }
    else
    {
      backend_context_register_mask = ccm_internal_stack_adjustment;
    }
  }
  else
  {
    backend_context_register_mask = 0;
  }
  best_parent_rule = nullptr;
  /* Visit parent rules in original table order. Each recursive match updates
   * the shared eight-word operand state; snapshot it before trying the right. */
  while ( 1 )
  {
    candidate_rule = *next_parent_rule;
    if ( !candidate_rule )
      break;
    if ( (candidate_rule->type_class_mask & node_type_class_bit) == 0 || type_selector && !lib_strchr((&type_selector_sets)[candidate_rule->type_subselector], type_selector) )
      goto try_next_parent_rule;
    if ( restricted_condition_mode && candidate_rule->opcode_dependent_aux == 1 )
      goto try_next_parent_rule;
    if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
    {
      right_opcode_for_rule = (char)right_node->opcode;
      for ( next_right_rule = candidate_rule->right_rule_list; ; ++next_right_rule )
      {
        right_rule_probe = *next_right_rule;
        if ( !right_rule_probe
          || (char)right_rule_probe->node_opcode == right_opcode_for_rule
          || right_rule_probe->node_opcode == 40
          || right_rule_probe->node_opcode == 10
          || right_rule_probe->node_opcode == 14 )
        {
          break;
        }
      }
      if ( !right_rule_probe )
        goto try_next_parent_rule;
    }
    if ( backend_match_operand_rule_list(candidate_rule->left_rule_list, left_node, 0, wanted_register, operand_match_flags) )
    {
      left_operand_text = backend_save_operand_text(backend_operand_text);
      left_operand_mask = backend_operand_mask;
      backend_copy_header8(left_header_words, backend_operand_header_words);
      LOWORD(left_score) = 1;
    }
    else
    {
      if ( !backend_pending_node_bits
        || (SdsNodeCandidate *)backend_pending_node_bits == left_node
        && (backend_opcode_class_flags[opcode] & 0x84) != 0
        && *(_BYTE *)(backend_pending_node_bits + 10) == 14 )
      {
        goto try_next_parent_rule;
      }
      left_operand_text = nullptr;
      left_operand_mask = backend_operand_mask;
      pending_left_node = (SdsNodeCandidate *)backend_pending_node_bits;
      pending_left_rule = (SdsRuleCandidate *)backend_pending_rule_bits;
      left_score = backend_pending_score_bits;
      if ( (SdsNodeCandidate *)backend_pending_node_bits == left_node && operand_match_flags )
      {
        if ( !(_WORD)left_score )
          LOWORD(left_score) = -1;
        if ( pending_left_rule == wanted_rule )
          LOWORD(left_score) = left_score + 1;
      }
    }
    right_operand_mask = 0;
    if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
    {
      if ( backend_match_operand_rule_list(candidate_rule->right_rule_list, right_node, left_operand_mask, -1, consider_auxiliary_operand | operand_match_flags) )
      {
        right_operand_text = backend_save_operand_text(backend_operand_text);
        right_operand_mask = backend_operand_mask;
        backend_copy_header8(right_header_words, backend_operand_header_words);
        LOWORD(right_score) = 1;
      }
      else
      {
        if ( !backend_pending_node_bits )
        {
          if ( left_operand_text )
            backend_release_operand_text((int)left_operand_text);
          goto try_next_parent_rule;
        }
        right_operand_text = nullptr;
        right_operand_mask = backend_operand_mask;
        pending_right_node = backend_pending_node_bits;
        pending_right_rule = backend_pending_rule_bits;
        right_score = backend_pending_score_bits;
      }
    }
    if ( !consider_auxiliary_operand || !backend_auxiliary_node_bits )
      backend_auxiliary_operand_mask = 0;
    required_temporary_count = backend_count_required_temporaries(
            candidate_rule->temporary_selector_or_busy_preserve,
            right_operand_mask | left_operand_mask | backend_auxiliary_operand_mask);
    if ( required_temporary_count == -1 || required_temporary_count && (remaining_flags & 0x40) != 0 )
    {
      if ( left_operand_text )
        backend_release_operand_text((int)left_operand_text);
      if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
      {
        if ( right_operand_text )
          backend_release_operand_text((int)right_operand_text);
      }
    }
    else
    {
      if ( left_operand_text
        && ((backend_opcode_class_flags[opcode] & 0x40) == 0 || right_operand_text)
        && (!required_temporary_count || (remaining_flags & 4) != 0)
        && (candidate_rule->temporary_selector_or_busy_preserve != 255 || (remaining_flags & 0x44) != 0) )
      {
        if ( opt_37 )
          lib_printf(str_inst_using_plate_0x_rbusy_0x, candidate_rule, ccm_busy_register_mask);
        node_replaced = 0;
        backend_copy_header8(&ccm_left_header, left_header_words);
        backend_copy_header8(&ccm_right_header, right_header_words);
        close_call_spills((int)node);
        preserved_register_mask = backend_expand_rule_template(
                                                       candidate_rule,
                                                       node,
                                                       right_operand_mask | left_operand_mask | backend_auxiliary_operand_mask,
                                                       left_operand_text,
                                                       right_operand_text);
        if ( preserved_register_mask )
        {
          save_registers(preserved_register_mask);
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(10, asm_output);
          else
            *asm_output->_ptr++ = 10;
        }
        rputs(&ccm_output_storage, asm_output);
        if ( preserved_register_mask )
        {
          restore_registers(preserved_register_mask);
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(10, asm_output);
          else
            *asm_output->_ptr++ = 10;
        }
        check_output_stream((int)asm_output);
        if ( (backend_opcode_class_flags[opcode] & 0x84) != 0 )
        {
          node_or_type_view = &left_node->type_header;
          if ( left_node->opcode == 10 )
          {
            if ( opcode == 51 )
              ccm_bind_special_temporary((int)BACKEND_LEFT_CARRIER(node_or_type_view), &right_node->type_header);
            else
              backend_invalidate_register_mask(backend_register_masks[(int)BACKEND_LEFT_CARRIER(node_or_type_view)]);
          }
          else
          {
            if ( BACKEND_NODE_OPCODE(node_or_type_view) == 19 && (BACKEND_NODE_FLAGS(node_or_type_view) & 3) != 0 )
            {
              invalidate_reuse_through((int)left_node);
            }
            else if ( (BACKEND_NODE_FLAGS(node_or_type_view) & 4) != 0 )
            {
              invalidate_memory_class((int)node_or_type_view[5].derivation_table);
            }
            else
            {
              destination_type_class = backend_type_class(node_or_type_view);
              invalidate_memory_class(destination_type_class);
            }
            if ( opcode == 51 && right_node->opcode == 10 )
              trkadd(right_node->value_or_left_1c, left_node);
          }
        }
        if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
        {
          backend_release_operand_text((int)right_operand_text);
          if ( opcode == 51 && !assignment_return_flag && (!request_value_flag || !candidate_rule->opcode_dependent_aux) )
          {
            right_opcode_for_assignment = (char)right_node->opcode;
            if ( right_opcode_for_assignment == 10 || right_opcode_for_assignment == 8 )
            {
              node_or_type_view = &left_node->type_header;
              if ( !header_is_bit_field(left_node)
                && BACKEND_NODE_OPCODE(node_or_type_view) != 10
                && (BACKEND_NODE_OPCODE(node_or_type_view) != 19 || (BACKEND_NODE_FLAGS(node_or_type_view) & 1) == 0) )
              {
                node_replaced = 1;
                backend_release_operand_text((int)left_operand_text);
                ccm_release_tree_registers((int)left_node);
                node_or_type_view = &node->type_header;
                backend_copy_header8(left_header_words, node);
                backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)right_node);
                backend_copy_header8(node_or_type_view, left_header_words);
return_after_node_replacement:
                backend_context_register_mask = 0;
                if ( opt_37 )
                {
                  lib_printf(str_return_from_inst_en_0x);
                  print_hex_word(&debug_output_file, (int)node);
                  lib_printf(str_paren_colon_newline);
                  dump_expression_node((int)codegen_expression_root);
                }
                return node_replaced;
              }
            }
          }
          ccm_release_tree_registers((int)right_node);
        }
        backend_release_operand_text((int)left_operand_text);
        if ( opcode == 33 )
        {
          if ( ccm_internal_stack_adjustment )
          {
            backend_invalidate_register_mask(ccm_internal_stack_adjustment);
            invalidate_flagged_expressions(8u);
          }
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = 14;
        }
        else if ( opcode == 64 || opcode == 65 )
        {
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = 5;
          BACKEND_LEFT_CARRIER(node_or_type_view) = nullptr;
        }
        else if ( opcode == 34 || opcode == 66 || request_value_flag && candidate_rule->opcode_dependent_aux )
        {
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = 5;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)candidate_rule->opcode_dependent_aux;
          if ( !BACKEND_LEFT_CARRIER(node_or_type_view) )
            ccm_template_error(str_inst_data);
        }
        else
        {
          strip_operators((ccm1q_node_candidate *)left_node);
          node_or_type_view = &node->type_header;
          backend_copy_header8(left_header_words, node);
          backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, (ccm1q_node_candidate *)left_node);
          backend_copy_header8(node_or_type_view, left_header_words);
        }
        goto return_after_node_replacement;
      }
      if ( left_operand_text )
        backend_release_operand_text((int)left_operand_text);
      if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 && right_operand_text )
        backend_release_operand_text((int)right_operand_text);
      if ( !best_parent_rule
        || required_temporary_count < best_temporary_count
        || required_temporary_count == best_temporary_count
        && (candidate_rule->temporary_selector_or_busy_preserve != 255 || (remaining_flags & 4) != 0)
        && (SLOWORD(best_left_match.packed_score_1c) < (__int16)left_score
         || SLOWORD(best_left_match.packed_score_1c) == (__int16)left_score
         && (backend_opcode_class_flags[opcode] & 0x40) != 0
         && (SLOWORD(best_right_match.packed_score_1c) < (__int16)right_score
          || SLOWORD(best_right_match.packed_score_1c) == (__int16)right_score && consider_auxiliary_operand && (__int16)backend_auxiliary_score_bits > SLOWORD(best_auxiliary_match.packed_score_1c))) )
      {
        best_parent_rule = candidate_rule;
        best_temporary_count = required_temporary_count;
        best_left_match.text_bits_00 = left_operand_text;
        best_right_match.text_bits_00 = right_operand_text;
        best_left_match.node_bits_14 = pending_left_node;
        best_right_match.node_bits_14 = pending_right_node;
        best_left_match.rule_bits_18 = pending_left_rule;
        best_right_match.rule_bits_18 = pending_right_rule;
        best_left_match.packed_score_1c = left_score;
        best_right_match.packed_score_1c = right_score;
        if ( consider_auxiliary_operand )
        {
          best_auxiliary_match.text_bits_00 = backend_auxiliary_operand_text;
          best_auxiliary_match.node_bits_14 = backend_auxiliary_node_bits;
          best_auxiliary_match.rule_bits_18 = backend_auxiliary_rule_bits;
          best_auxiliary_match.packed_score_1c = backend_auxiliary_score_bits;
        }
      }
    }
try_next_parent_rule:
    ++next_parent_rule;
  }
  backend_context_register_mask = 0;
  if ( (remaining_flags & 0x40) == 0 )
    goto consider_normalization_fallback;
  while ( 1 )
  {
    report_message_0x29(str_coding);
    side_expression((int)node, 0, &error_output_file);
    ccm_template_error(str_coding);
consider_normalization_fallback:
    if ( allow_normalization_fallback && (!best_parent_rule || best_parent_rule->node_opcode == 10 || best_parent_rule->node_opcode == 33 && !tree_has_opcode19(node)) )
    {
      if ( opt_37 )
        lib_printf(str_inst_no_match_and_not_crunched);
      if ( opcode == 33 )
      {
        rewritten_operand = (SdsNodeCandidate *)node->value_or_left_1c;
        operand_opcode = (char)rewritten_operand->opcode;
        if ( (backend_opcode_class_flags[operand_opcode] & 0x10) == 0 && operand_opcode != 19 )
        {
          if ( ccm_internal_stack_adjustment && simple_address_operand(rewritten_operand) )
          {
            push_operand_rule = select_push_operand_rule();
            backend_normalize_and_lower_node(rewritten_operand, push_operand_rule, 0, nullptr, 33, nullptr);
          }
          else
          {
            backend_normalize_and_lower_node(rewritten_operand, nullptr, 0, nullptr, 33, nullptr);
          }
          return backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
        }
      }
      else if ( opcode == 51 )
      {
        rewritten_operand = (SdsNodeCandidate *)node->value_hi_or_right_20;
        operand_opcode = (char)rewritten_operand->opcode;
        if ( (backend_opcode_class_flags[operand_opcode] & 0x10) == 0 && operand_opcode != 19 )
        {
          destination_operand_slot = node->value_or_left_1c;
          backend_normalize_and_lower_node(rewritten_operand, nullptr, 0, nullptr, 51, (int *)&destination_operand_slot);
          backend_normalize_and_lower_node(
            (SdsNodeCandidate *)node->value_or_left_1c,
            nullptr,
            16,
            nullptr,
            51,
            nullptr);
          return backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
        }
      }
      else
      {
        ccm_template_error(str_inst_notcrunched);
      }
    }
    if ( best_parent_rule )
      break;
    materialized_operand = 0;
    if ( opt_37 )
      lib_printf(str_inst_no_match_or_almost_match_f);
    if ( opcode == 66 )
    {
      node->opcode = 83;
      backend_normalize_and_lower_node(node, nullptr, request_value_flag | 8, nullptr, 0, nullptr);
      return 0;
    }
    if ( split_compound_assignment(node) )
      return 0;
    if ( test_bit_field(node, request_value_flag) )
      return 0;
    if ( assign_bit_field(node) )
      return 0;
    if ( opt_37 )
      lib_printf(str_inst_last_gasp_try_moving_to_me);
    if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 )
    {
      if ( consider_auxiliary_operand )
      {
        operand_opcode = (char)right_node->opcode;
        if ( (backend_opcode_class_flags[operand_opcode] & 0x40) != 0 )
        {
          operand_opcode = *(char *)(right_node->value_hi_or_right_20 + 10);
          if ( is_direct_operand_opcode(operand_opcode) )
          {
            backend_materialize_expression((SdsNodeCandidate *)right_node->value_hi_or_right_20, 0);
            materialized_operand = 1;
          }
        }
        operand_opcode = *(char *)(right_node->value_or_left_1c + 10);
        if ( !materialized_operand && is_direct_operand_opcode(operand_opcode) )
        {
          backend_materialize_expression((SdsNodeCandidate *)right_node->value_or_left_1c, 0);
          materialized_operand = 1;
        }
      }
      else
      {
        operand_opcode = (char)right_node->opcode;
        if ( is_direct_operand_opcode(operand_opcode) )
        {
          backend_materialize_expression(right_node, 0);
          materialized_operand = 1;
        }
      }
    }
    operand_opcode = (char)left_node->opcode;
    if ( !materialized_operand && is_direct_operand_opcode(operand_opcode) )
    {
      if ( (backend_opcode_class_flags[opcode] & 0x84) != 0 && operand_opcode == 10 && left_node->value_or_left_1c != -1 )
      {
        pending_left_node = backend_clone_expression_form((ccm1q_node_candidate *)left_node, 0);
        if ( left_node->opcode == 10 )
          backend_materialize_expression(left_node, 0);
        backend_copy_header8(left_header_words, node);
        rewritten_operand = make_node(opcode, (unsigned int)left_node, (unsigned int)right_node, left_header_words);
        node_or_type_view = &node->type_header;
        node->opcode = 51;
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)pending_left_node;
        BACKEND_RIGHT_WORD(node_or_type_view) = rewritten_operand;
        backend_match_parent_rule_list(rule_list, rewritten_operand, nullptr, remaining_flags & 0xFFFFFFFE);
        backend_normalize_and_lower_node(node, wanted_rule, assignment_return_flag, nullptr, 0, nullptr);
        return 0;
      }
      backend_materialize_expression(left_node, 0);
      materialized_operand = 1;
    }
    if ( materialized_operand )
    {
      backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
      return 0;
    }
  }
  if ( (backend_opcode_class_flags[opcode] & 0x84) != 0
    && !best_left_match.text_bits_00
    && (SdsNodeCandidate *)best_left_match.node_bits_14 == left_node
    && !ccm_is_temporary_register_node((int)left_node) )
  {
    HIWORD(best_left_match.packed_score_1c) = 1;
    replace_assignment_with_register = 1;
  }
  if ( !best_left_match.text_bits_00 && *(_BYTE *)(best_left_match.rule_bits_18 + 5) == 14 && (backend_opcode_class_flags[opcode] & 0x84) != 0 )
    saved_destination_operand = (ccm1q_node_candidate *)backend_clone_expression_form((ccm1q_node_candidate *)node->value_or_left_1c, 0);
  else
    saved_destination_operand = nullptr;
  LOWORD(backend_auxiliary_score_bits) = 0;
  LOWORD(right_score) = 0;
  LOWORD(left_score) = 0;
  if ( !best_left_match.text_bits_00 )
  {
    if ( *(_BYTE *)(best_left_match.rule_bits_18 + 5) == 14 )
      LOWORD(left_score) = *(unsigned __int8 *)(best_left_match.rule_bits_18 + 6) + 1;
    else
      LOWORD(left_score) = -1;
  }
  if ( (backend_opcode_class_flags[opcode] & 0x40) != 0 && !best_right_match.text_bits_00 )
  {
    LOWORD(right_score) = *(_BYTE *)(best_right_match.rule_bits_18 + 5) == 14 ? *(unsigned __int8 *)(best_right_match.rule_bits_18 + 6) + 1 : -1;
    if ( consider_auxiliary_operand && best_auxiliary_match.node_bits_14 )
    {
      if ( *(_BYTE *)(best_auxiliary_match.rule_bits_18 + 5) == 14 )
        LOWORD(backend_auxiliary_score_bits) = *(unsigned __int8 *)(best_auxiliary_match.rule_bits_18 + 6) + 1;
      else
        LOWORD(backend_auxiliary_score_bits) = -1;
    }
  }
  saved_auxiliary_node = nullptr;
  saved_right_node = nullptr;
  saved_left_node = nullptr;
  loaded_register_mask = 0;
  if ( (_WORD)left_score )
  {
    if ( HIWORD(best_left_match.packed_score_1c) )
    {
      saved_left_node = backend_clone_expression_form((ccm1q_node_candidate *)best_left_match.node_bits_14, 0);
      left_register = *(_BYTE *)(best_left_match.rule_bits_18 + 6);
      loaded_register_mask = backend_register_masks[left_register];
      if ( replace_assignment_with_register )
      {
        if ( opcode == 51 )
        {
          ccm_release_tree_registers(best_left_match.node_bits_14);
          node_or_type_view = (SdsTypeHeaderCandidate *)best_left_match.node_bits_14;
          *(_BYTE *)(best_left_match.node_bits_14 + 10) = 10;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntryCandidate *)-1;
        }
      }
    }
  }
  if ( (_WORD)right_score && HIWORD(best_right_match.packed_score_1c) )
  {
    saved_right_node = backend_clone_expression_form((ccm1q_node_candidate *)best_right_match.node_bits_14, 0);
    right_register = *(_BYTE *)(best_right_match.rule_bits_18 + 6);
    loaded_register_mask |= backend_register_masks[right_register];
  }
  if ( (_WORD)backend_auxiliary_score_bits && HIWORD(best_auxiliary_match.packed_score_1c) )
  {
    saved_auxiliary_node = backend_clone_expression_form((ccm1q_node_candidate *)best_auxiliary_match.node_bits_14, 0);
    auxiliary_register = *(_BYTE *)(best_auxiliary_match.rule_bits_18 + 6);
    loaded_register_mask |= backend_register_masks[auxiliary_register];
  }
  /* Scores are two16-bit fields; keep signed ordering and whole32B swaps. */
  if ( (__int16)left_score > 0 && (__int16)right_score > 0 && (__int16)left_score < (__int16)right_score )
  {
    left_right_swap_score = left_score;
    LOWORD(left_score) = right_score;
    LOWORD(right_score) = left_right_swap_score;
    qmemcpy(&backend_operand_text, &best_left_match, 0x20u);
    qmemcpy(&best_left_match, &best_right_match, sizeof(best_left_match));
    qmemcpy(&best_right_match, &backend_operand_text, sizeof(best_right_match));
  }
  if ( (__int16)left_score > 0 && (__int16)backend_auxiliary_score_bits > 0 && (__int16)backend_auxiliary_score_bits > (__int16)left_score )
  {
    left_auxiliary_swap_score = left_score;
    LOWORD(left_score) = backend_auxiliary_score_bits;
    LOWORD(backend_auxiliary_score_bits) = left_auxiliary_swap_score;
    qmemcpy(&backend_operand_text, &best_left_match, 0x20u);
    qmemcpy(&best_left_match, &best_auxiliary_match, sizeof(best_left_match));
    qmemcpy(&best_auxiliary_match, &backend_operand_text, sizeof(best_auxiliary_match));
  }
  if ( (__int16)right_score > 0 && (__int16)backend_auxiliary_score_bits > 0 && (__int16)backend_auxiliary_score_bits > (__int16)right_score )
  {
    right_auxiliary_swap_score = right_score;
    LOWORD(right_score) = backend_auxiliary_score_bits;
    LOWORD(backend_auxiliary_score_bits) = right_auxiliary_swap_score;
    qmemcpy(&backend_operand_text, &best_right_match, 0x20u);
    qmemcpy(&best_right_match, &best_auxiliary_match, sizeof(best_right_match));
    qmemcpy(&best_auxiliary_match, &backend_operand_text, sizeof(best_auxiliary_match));
  }
  if ( (opcode == 64 || opcode == 65) && (right_score & 0x8000u) != 0 && (left_score & 0x8000u) != 0 )
  {
    condition_operand_swap_score = left_score;
    LOWORD(left_score) = right_score;
    LOWORD(right_score) = condition_operand_swap_score;
    qmemcpy(&backend_operand_text, &best_left_match, 0x20u);
    qmemcpy(&best_left_match, &best_right_match, sizeof(best_left_match));
    qmemcpy(&best_right_match, &backend_operand_text, sizeof(best_right_match));
  }
  type_selector = (__int16)backend_auxiliary_score_bits;
  if ( (_WORD)backend_auxiliary_score_bits )
    load((SdsRuleCandidate *)best_auxiliary_match.rule_bits_18, (SdsNodeCandidate *)best_auxiliary_match.node_bits_14, 0);
  if ( (_WORD)right_score )
    load((SdsRuleCandidate *)best_right_match.rule_bits_18, (SdsNodeCandidate *)best_right_match.node_bits_14, 0);
  if ( (_WORD)left_score )
    load((SdsRuleCandidate *)best_left_match.rule_bits_18, (SdsNodeCandidate *)best_left_match.node_bits_14, 0);
  if ( type_selector && *(_BYTE *)(best_auxiliary_match.rule_bits_18 + 5) == 10 )
    load((SdsRuleCandidate *)best_auxiliary_match.rule_bits_18, (SdsNodeCandidate *)best_auxiliary_match.node_bits_14, 0);
  if ( (_WORD)right_score && *(_BYTE *)(best_right_match.rule_bits_18 + 5) == 10 )
    load((SdsRuleCandidate *)best_right_match.rule_bits_18, (SdsNodeCandidate *)best_right_match.node_bits_14, 0);
  if ( (_WORD)left_score && *(_BYTE *)(best_left_match.rule_bits_18 + 5) == 10 )
    load((SdsRuleCandidate *)best_left_match.rule_bits_18, (SdsNodeCandidate *)best_left_match.node_bits_14, 0);
  ccm_busy_register_mask &= ~loaded_register_mask;
  backend_blocked_register_mask |= loaded_register_mask;
  single_rule_list[0] = best_parent_rule;
  single_rule_list[1] = nullptr;
  if ( loaded_register_mask )
    remaining_flags &= ~1u;
  node_replaced = backend_match_parent_rule_list(single_rule_list, node, wanted_rule, remaining_flags | 4);
  if ( !node_replaced && saved_destination_operand && opcode != 33 && node->opcode != 5 )
  {
    node_or_type_view = &node->type_header;
    backend_copy_header8(left_header_words, node);
    backend_copy_node48((ccm1q_node_candidate *)node_or_type_view, saved_destination_operand);
    backend_copy_header8(node_or_type_view, left_header_words);
  }
  backend_blocked_register_mask &= ~loaded_register_mask;
  invalidate_dependency_mask(loaded_register_mask);
  ccm_busy_register_mask |= loaded_register_mask;
  left_node = nullptr;
  if ( replace_assignment_with_register )
  {
    rewritten_operand = ccm_make_register_store(saved_left_node, left_register);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_node_candidate *)node, (ccm1q_node_candidate *)rewritten_operand);
  }
  else if ( saved_left_node )
  {
    rewritten_operand = (SdsNodeCandidate *)find_register_node(node, left_register);
    if ( rewritten_operand )
    {
      left_node = ccm_make_register_store(saved_left_node, left_register);
      node_or_type_view = &rewritten_operand->type_header;
      backend_copy_node48((ccm1q_node_candidate *)rewritten_operand, (ccm1q_node_candidate *)left_node);
      left_node = rewritten_operand;
    }
    else
    {
      prepend_register_store(node, saved_left_node, left_register);
    }
  }
  if ( saved_right_node )
    prepend_register_store(node, saved_right_node, right_register);
  if ( saved_auxiliary_node )
    prepend_register_store(node, saved_auxiliary_node, auxiliary_register);
  if ( loaded_register_mask )
  {
    if ( left_node )
      backend_normalize_and_lower_node(left_node, nullptr, 0, nullptr, 0, nullptr);
    backend_normalize_and_lower_node(node, wanted_rule, assignment_return_flag, nullptr, 0, nullptr);
  }
  return node_replaced;
}
