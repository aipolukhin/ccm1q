/* 0045e840. Match an operand against an ordered rule list and keep the selected rule's packed
 * score. */
/* Complete function0045e840 recovered from own typed Hex-Rays DB copy.
 * Rule order, short-circuit order, signed opcode reads, packed low/high scores,
 * unknown snapshot words and recursive operand swapping are preserved.
 */
#include "ccm_matcher_views.h"
extern int backend_context_register_mask __asm__("DAT_004a8468");
extern int backend_blocked_register_mask __asm__("DAT_004bdc24");
extern int backend_auxiliary_node_bits __asm__("DAT_004bdc94");
extern int backend_pending_node_bits __asm__("DAT_004bdc64");
extern int backend_pending_rule_bits __asm__("DAT_004bdc68");
extern int backend_operand_mask __asm__("DAT_004bdc58");
extern int backend_pending_score_bits __asm__("DAT_004bdc6c");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl backend_query_type_selector(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0046fea0");
extern char *__cdecl lib_strchr(const char *Str, int type_selector) __asm__("_strchr");
extern char *type_selector_sets __asm__("PTR_DAT_004acff0");
extern unsigned int backend_register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int __cdecl ccm_count_tree_nodes(SdsNodeCandidate *node) __asm__("FUN_00420930");
extern char backend_opcode_class_flags[] __asm__("DAT_004bd5a0");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern BOOL __cdecl ccm_frame_offset_fit_allowed(int) __asm__("FUN_00470ccd");
extern int __cdecl chkcon(int, int, SdsTypeHeaderCandidate *) __asm__("FUN_00470647");
extern unsigned int __cdecl backend_expand_rule_template(SdsRuleCandidate *record, SdsNodeCandidate *node, unsigned int excluded_mask, char *left_buffer, char *right_buffer) __asm__("FUN_0046ddc0");
extern char *backend_operand_text __asm__("DAT_004bdc50");
extern char ccm_output_storage __asm__("DAT_004bcd20");
extern _DWORD backend_operand_header_words[2] __asm__("DAT_004bdc5c");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
extern int __cdecl chkfcon(_DWORD *, int) __asm__("FUN_00470d49");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_modes[] __asm__("s_modes_%d_004a846c");
extern int backend_auxiliary_rule_bits __asm__("DAT_004bdc98");
extern int backend_auxiliary_operand_mask __asm__("DAT_004bdc88");
extern int backend_auxiliary_score_bits __asm__("DAT_004bdc9c");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern void __cdecl backend_release_operand_text(int) __asm__("FUN_0041a6ee");
extern SdsTypeHeaderCandidate ccm_left_header __asm__("DAT_004bcd08");
extern SdsTypeHeaderCandidate ccm_right_header __asm__("DAT_004bccf8");
int __cdecl backend_match_operand_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, unsigned int operand_mask, int wanted_register, unsigned int flags) __asm__("FUN_0045e840");

int __cdecl backend_match_operand_rule_list(
        SdsRuleCandidate **records,
        SdsNodeCandidate *node,
        unsigned int operand_mask,
        int wanted_register,
        unsigned int flags)
{
  int operand_measure; // eax
  SdsDerivationEntryCandidate *left_derivation_word; // eax
  SdsDerivationEntryCandidate *right_derivation_word; // eax
  int left_matched; // [esp+10h] [ebp-D8h]
  int old_register_available; // [esp+14h] [ebp-D4h]
  int new_register_available; // [esp+18h] [ebp-D0h]
  char *left_buffer; // [esp+1Ch] [ebp-CCh]
  int operand_type_class; // [esp+20h] [ebp-C8h]
  int type_selector; // [esp+20h] [ebp-C8h]
  unsigned int excluded_register_mask; // [esp+24h] [ebp-C4h]
  unsigned int candidate_register_mask; // [esp+28h] [ebp-C0h]
  int left_operand_mask; // [esp+2Ch] [ebp-BCh]
  backend_match_state32 best_match; // [esp+30h] [ebp-B8h] BYREF
  int right_operand_mask; // [esp+50h] [ebp-98h]
  int operands_swapped; // [esp+54h] [ebp-94h]
  backend_match_state32 saved_match; // [esp+58h] [ebp-90h] BYREF
  unsigned int consider_auxiliary_operand; // [esp+78h] [ebp-70h]
  int candidate_high_score; // [esp+7Ch] [ebp-6Ch]
  SdsRuleCandidate **next_rule; // [esp+80h] [ebp-68h]
  SdsTypeHeaderCandidate right_type; // [esp+84h] [ebp-64h]
  int matched_result; // [esp+8Ch] [ebp-5Ch]
  char *right_buffer; // [esp+90h] [ebp-58h]
  SdsTypeHeaderCandidate left_type; // [esp+94h] [ebp-54h]
  SdsNodeCandidate *swapped_node; // [esp+9Ch] [ebp-4Ch]
  SdsDerivationEntryCandidate *register_carrier; // [esp+A0h] [ebp-48h]
  SdsRuleCandidate *record; // [esp+A4h] [ebp-44h]
  int candidate_opcode; // [esp+A8h] [ebp-40h]
  SdsDerivationEntryCandidate *left_carrier; // [esp+ACh] [ebp-3Ch]
  int operand_type_mask; // [esp+B0h] [ebp-38h]
  int candidate_score; // [esp+B4h] [ebp-34h]
  backend_node_snapshot48 node_snapshot; // [esp+B8h] [ebp-30h] BYREF

  matched_result = 1;
  excluded_register_mask = backend_context_register_mask | operand_mask & ~backend_blocked_register_mask;
  consider_auxiliary_operand = flags & 2;
  if ( (flags & 2) != 0 )
  {
    backend_auxiliary_node_bits = 0;
    flags &= ~2u;
  }
  qmemcpy(node_snapshot.headers, node, sizeof(node_snapshot.headers));
  /* Original clears only the three candidate words, not the full snapshot. */
  memset(&best_match.node_bits_14, 0, 12);
  best_match.operand_mask_08 = 0;
  if ( !records )
  {
publish_unmatched_candidate:
    backend_pending_node_bits = best_match.node_bits_14;
    backend_pending_rule_bits = best_match.rule_bits_18;
    backend_operand_mask = best_match.operand_mask_08;
    backend_pending_score_bits = best_match.packed_score_1c;
    return 0;
  }
  operand_type_class = backend_type_class(node_snapshot.headers);
  operand_type_mask = 1 << operand_type_class;
  if ( operand_type_class == 19 )
    type_selector = backend_query_type_selector(node_snapshot.headers);
  else
    type_selector = 0;
  next_rule = records;
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          do
          {
try_next_rule:
            record = *next_rule++;
            if ( !record )
              goto publish_unmatched_candidate;
            candidate_opcode = BACKEND_NODE_OPCODE_SIGNED(node_snapshot.headers);
          }
          while ( (record->type_class_mask & operand_type_mask) == 0 || type_selector && !lib_strchr((&type_selector_sets)[record->type_subselector], type_selector) );
          if ( consider_auxiliary_operand || record->node_opcode != 10 )
            break;
          register_carrier = (SdsDerivationEntryCandidate *)record->opcode_dependent_aux;
          candidate_register_mask = backend_register_masks[(_DWORD)register_carrier];
          left_carrier = BACKEND_LEFT_CARRIER(node_snapshot.headers);
          if ( (candidate_register_mask & excluded_register_mask) == 0
            && ((backend_blocked_register_mask & candidate_register_mask) == 0
             || candidate_opcode == 10 && left_carrier == register_carrier) )
          {
            if ( candidate_opcode == 10 && left_carrier == register_carrier )
              goto match_leaf_or_children;
            candidate_score = candidate_opcode == 10 && left_carrier == (SdsDerivationEntryCandidate *)-1;
            if ( (SdsDerivationEntryCandidate *)wanted_register == register_carrier )
              ++candidate_score;
            if ( !best_match.node_bits_14
              || (new_register_available = (backend_register_masks[(_DWORD)register_carrier] & ccm_busy_register_mask) == 0,
                  old_register_available = (backend_register_masks[*(unsigned __int8 *)(best_match.rule_bits_18 + 6)] & ccm_busy_register_mask) == 0,
                  new_register_available > old_register_available)
              || new_register_available == old_register_available && SLOWORD(best_match.packed_score_1c) < candidate_score )
            {
              best_match.node_bits_14 = node;
              best_match.rule_bits_18 = record;
              best_match.operand_mask_08 = candidate_register_mask;
              best_match.packed_score_1c = (unsigned __int16)candidate_score;
            }
          }
        }
        if ( consider_auxiliary_operand || record->node_opcode != 14 )
          break;
        if ( candidate_opcode == 14 )
          goto match_leaf_or_children;
        candidate_score = 1;
        if ( !best_match.node_bits_14 || SLOWORD(best_match.packed_score_1c) < candidate_score )
        {
          best_match.node_bits_14 = node;
          best_match.rule_bits_18 = record;
          best_match.operand_mask_08 = 0;
          best_match.packed_score_1c = (unsigned __int16)candidate_score;
        }
      }
      if ( record->node_opcode == 40 )
      {
        candidate_opcode = 40;
        break;
      }
      if ( (char)record->node_opcode == candidate_opcode )
      {
        if ( candidate_opcode != 19
          || !record->opcode_dependent_aux
          || (operand_measure = ccm_count_tree_nodes(node), operand_measure >= record->opcode_dependent_aux) )
        {
          if ( candidate_opcode != 64 && candidate_opcode != 65
            || ((int)BACKEND_THIRD_CARRIER(node_snapshot.headers) & 1) != 0
            || record->opcode_dependent_aux != 1 )
          {
            break;
          }
        }
      }
    }
match_leaf_or_children:
    if ( (backend_opcode_class_flags[candidate_opcode] & 0x10) == 0 )
      break;
    switch ( candidate_opcode )
    {
      case 8:
        if ( !ccm_header_is_integer(node_snapshot.headers) && !header_is_pointer(node_snapshot.headers) )
          goto LABEL_61;
        if ( (node_snapshot.headers[1].kind_qualifiers & 8) != 0 )
        {
          if ( !ccm_frame_offset_fit_allowed(record->opcode_dependent_aux) )
            goto try_next_rule;
        }
        else if ( !chkcon(
                     (int)BACKEND_LEFT_CARRIER(node_snapshot.headers),
                     record->opcode_dependent_aux,
                     node_snapshot.headers) )
        {
          goto try_next_rule;
        }
LABEL_61:
        if ( !ccm_header_is_floating(node_snapshot.headers)
          || chkfcon(&BACKEND_LEFT_CARRIER(node_snapshot.headers), record->opcode_dependent_aux) )
        {
LABEL_63:
          backend_expand_rule_template(record, node, 0, nullptr, nullptr);
          backend_operand_text = &ccm_output_storage;
          backend_operand_mask = 0;
          *(SdsTypeHeaderCandidate *)backend_operand_header_words = node_snapshot.headers[0];
          return matched_result;
        }
        break;
      case 10:
        if ( (candidate_register_mask & backend_context_register_mask) != 0 )
          goto try_next_rule;
        backend_operand_mask = candidate_register_mask;
        backend_expand_rule_template(record, node, 0, nullptr, nullptr);
        backend_operand_text = &ccm_output_storage;
        *(SdsTypeHeaderCandidate *)backend_operand_header_words = node_snapshot.headers[0];
        return matched_result;
      case 12:
      case 13:
        goto LABEL_63;
      case 14:
        backend_operand_mask = 0;
        ccm_output_storage = 0;
        backend_operand_text = &ccm_output_storage;
        *(SdsTypeHeaderCandidate *)backend_operand_header_words = node_snapshot.headers[0];
        return matched_result;
      default:
        ccm1q_table_failure(str_modes, candidate_opcode);
        goto match_child_lists;
    }
  }
match_child_lists:
  /* Try children in original order, then only the enumerated commutative
   * opcodes may retry with swapped carriers. Nested calls share state. */
  for ( operands_swapped = 0; ; operands_swapped = 1 )
  {
    if ( candidate_opcode == 40 )
      left_matched = backend_match_operand_rule_list(record->left_rule_list, node, operand_mask, wanted_register, flags);
    else
      left_matched = backend_match_operand_rule_list(
             record->left_rule_list,
             (SdsNodeCandidate *)BACKEND_LEFT_CARRIER(node_snapshot.headers),
             operand_mask,
             -1,
             flags);
    if ( !left_matched )
    {
      if ( candidate_opcode != 92 && candidate_opcode != 93 && backend_pending_node_bits )
      {
        candidate_high_score = (SdsDerivationEntryCandidate *)backend_pending_node_bits == BACKEND_LEFT_CARRIER(node_snapshot.headers)
           && (backend_opcode_class_flags[candidate_opcode] & 0x84) != 0
            ? 1
            : SHIWORD(backend_pending_score_bits);
        if ( (!candidate_high_score || (flags & 0x20) != 0 && *(_BYTE *)(backend_pending_node_bits + 10) != 14) && !best_match.node_bits_14
          || SLOWORD(best_match.packed_score_1c) < (__int16)backend_pending_score_bits )
        {
          qmemcpy(&saved_match, &best_match, sizeof(saved_match));
          best_match.node_bits_14 = backend_pending_node_bits;
          best_match.rule_bits_18 = backend_pending_rule_bits;
          best_match.operand_mask_08 = backend_operand_mask;
          LOWORD(best_match.packed_score_1c) = backend_pending_score_bits;
          HIWORD(best_match.packed_score_1c) = candidate_high_score;
          if ( (backend_opcode_class_flags[candidate_opcode] & 0x40) != 0 )
          {
            if ( backend_match_operand_rule_list(
                   record->right_rule_list,
                   (SdsNodeCandidate *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_snapshot.headers),
                   operand_mask | best_match.operand_mask_08,
                   -1,
                   flags) )
            {
              backend_auxiliary_node_bits = 0;
              best_match.operand_mask_08 |= backend_operand_mask;
            }
            else if ( consider_auxiliary_operand && backend_pending_node_bits && (!backend_auxiliary_node_bits || (__int16)backend_auxiliary_score_bits < (__int16)backend_pending_score_bits) )
            {
              backend_auxiliary_node_bits = backend_pending_node_bits;
              backend_auxiliary_rule_bits = backend_pending_rule_bits;
              backend_auxiliary_operand_mask = backend_operand_mask;
              backend_auxiliary_score_bits = backend_pending_score_bits;
            }
            else
            {
              qmemcpy(&best_match, &saved_match, sizeof(best_match));
            }
          }
        }
      }
      goto retry_swapped_operands;
    }
    left_buffer = backend_save_operand_text(backend_operand_text);
    left_operand_mask = backend_operand_mask;
    left_derivation_word = (SdsDerivationEntryCandidate *)backend_operand_header_words[1];
    *(_DWORD *)&left_type.kind_qualifiers = backend_operand_header_words[0];
    left_type.derivation_table = left_derivation_word;
    if ( (backend_opcode_class_flags[candidate_opcode] & 0x40) == 0 )
      break;
    if ( backend_match_operand_rule_list(
           record->right_rule_list,
           (SdsNodeCandidate *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_snapshot.headers),
           operand_mask | backend_operand_mask,
           -1,
           flags) )
    {
      right_buffer = backend_save_operand_text(backend_operand_text);
      right_operand_mask = backend_operand_mask;
      right_derivation_word = (SdsDerivationEntryCandidate *)backend_operand_header_words[1];
      *(_DWORD *)&right_type.kind_qualifiers = backend_operand_header_words[0];
      right_type.derivation_table = right_derivation_word;
      goto publish_matched_operands;
    }
    if ( candidate_opcode != 92 && candidate_opcode != 93 )
    {
      backend_release_operand_text((int)left_buffer);
      if ( backend_pending_node_bits )
      {
        if ( !best_match.node_bits_14 || SLOWORD(best_match.packed_score_1c) < (__int16)backend_pending_score_bits )
        {
          backend_auxiliary_node_bits = 0;
          best_match.node_bits_14 = backend_pending_node_bits;
          best_match.rule_bits_18 = backend_pending_rule_bits;
          best_match.operand_mask_08 = left_operand_mask | backend_operand_mask;
          best_match.packed_score_1c = backend_pending_score_bits;
        }
      }
    }
retry_swapped_operands:
    if ( candidate_opcode == 72
      || candidate_opcode == 74
      || candidate_opcode == 76
      || candidate_opcode == 77
      || candidate_opcode == 83
      || candidate_opcode == 85
      || candidate_opcode == 84 )
    {
      swapped_node = node;
      node->value_or_left_1c = BACKEND_RIGHT_WORD(node_snapshot.headers);
      swapped_node->value_hi_or_right_20 = (unsigned int)BACKEND_LEFT_CARRIER(node_snapshot.headers);
      BACKEND_LEFT_CARRIER(node_snapshot.headers) = (SdsDerivationEntryCandidate *)swapped_node->value_or_left_1c;
      BACKEND_RIGHT_WORD(node_snapshot.headers) = swapped_node->value_hi_or_right_20;
      if ( !operands_swapped )
        continue;
    }
    goto try_next_rule;
  }
  right_buffer = nullptr;
  right_operand_mask = 0;
publish_matched_operands:
  /* Publish the exact captured headers/masks; no snapshot-wide zeroing. */
  ccm_left_header = left_type;
  ccm_right_header = right_type;
  backend_expand_rule_template(record, node, 0, left_buffer, right_buffer);
  backend_operand_text = &ccm_output_storage;
  backend_operand_mask = right_operand_mask | left_operand_mask;
  *(SdsTypeHeaderCandidate *)backend_operand_header_words = node_snapshot.headers[0];
  backend_release_operand_text((int)left_buffer);
  if ( right_buffer )
    backend_release_operand_text((int)right_buffer);
  if ( operands_swapped )
  {
    swapped_node = node;
    node->value_or_left_1c = BACKEND_RIGHT_WORD(node_snapshot.headers);
    swapped_node->value_hi_or_right_20 = (unsigned int)BACKEND_LEFT_CARRIER(node_snapshot.headers);
    BACKEND_LEFT_CARRIER(node_snapshot.headers) = (SdsDerivationEntryCandidate *)swapped_node->value_or_left_1c;
    BACKEND_RIGHT_WORD(node_snapshot.headers) = swapped_node->value_hi_or_right_20;
  }
  return matched_result;
}
