/* 00469946 check_post_pre (BINARY_PREFIX: strings check_post_pre - ...) */
#include "ccm1q_raw.h"
#include "address_increments.h"
extern char opt_67 __asm__("DAT_004be6a7");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_check_post_pre_begin[] __asm__("s_check_post_pre:_begin_004ac87c");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *a1) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int a1, _DWORD *a2) __asm__("FUN_004553a0");
extern _DWORD long_type_header[2] __asm__("DAT_004b4b78");
extern char str_match_en[] __asm__("s_match,_en:_004ac8a8");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004ac8b4[] __asm__("DAT_004ac8b4");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern char str_no_match_en[] __asm__("s_no_match,_en:_004ac894");
extern char ccm1q_ref_004ac8a4[] __asm__("DAT_004ac8a4");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int a1) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_assignment(int a1, _BYTE *a2, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl backend_match_operand_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, unsigned int operand_mask, int wanted_register, unsigned int flags) __asm__("FUN_0045e840");
extern SdsRuleCandidate *ccm1q_ref_004aa0b0 __asm__("PTR_DAT_004aa0b0");
extern char str_check_post_pre_done[] __asm__("s_check_post_pre:_done_004ac8b8");
int check_post_pre() __asm__("FUN_00469946");

int check_post_pre()
{
  int result; // eax
  SdsNodeCandidate *read_copy; // eax
  SdsNodeCandidate *step_back_constant; // eax
  SdsNodeCandidate *stepped_back; // eax
  SdsNodeCandidate *step_constant; // [esp-4h] [ebp-60h]
  ccm1q_node_candidate swap_buffer; // [esp+Ch] [ebp-50h] BYREF
  ccm1q_node_candidate *increment_view; // [esp+3Ch] [ebp-20h]
  ccm1q_node_candidate *read_view; // [esp+40h] [ebp-1Ch]
  SdsTypeHeaderCandidate target_type; // [esp+44h] [ebp-18h] BYREF
  SdsNodeCandidate *step_node; // [esp+4Ch] [ebp-10h]
  ccm1q_node_candidate *read_node; // [esp+50h] [ebp-Ch]
  SdsNodeCandidate *node; // [esp+54h] [ebp-8h]
  SdsPendingAddressIncrement *pending_increment; // [esp+58h] [ebp-4h]

  result = opt_67;
  if ( opt_67 )
  {
    if ( opt_5b_function_dump )
      lib_printf(str_check_post_pre_begin);
    for ( pending_increment = reset_counter_once(0); pending_increment; pending_increment = pending_increment->next )
    {
      read_node = (ccm1q_node_candidate *)pending_increment->indirection->value_or_left_1c;
      node = backend_copy_expression_node(read_node);
      if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
        node->opcode = 92;
      else
        node->opcode = 93;
      node->value_or_left_1c = (unsigned int)read_node;
      step_node = make_typed_constant(pending_increment->step, long_type_header);
      node->value_hi_or_right_20 = (unsigned int)step_node;
      if ( backend_match_operand_rule_list(&ccm1q_ref_004aa0b0, node, 0, -1, 0) )
      {
        if ( opt_5b_function_dump )
        {
          lib_printf(str_match_en);
          print_hex_word(&debug_output_file, (int)pending_increment->indirection);
          lib_printf(ccm1q_ref_004ac8b4);
        }
        increment_view = (ccm1q_node_candidate *)node;
        read_view = read_node;
        node->value_or_left_1c = (unsigned int)node;
        copy_words48(&swap_buffer, increment_view);
        copy_words48(increment_view, read_view);
        copy_words48(read_view, &swap_buffer);
        pending_increment->flags |= SDS_INCREMENT_MATCHED;
      }
      else
      {
        if ( opt_5b_function_dump )
        {
          lib_printf(str_no_match_en);
          print_hex_word(&debug_output_file, (int)pending_increment->indirection);
          lib_printf(ccm1q_ref_004ac8a4);
        }
        pending_increment->indirection->flags_candidate &= 0xFFCFu;
        step_constant = make_int_constant(pending_increment->step <= 0 ? -1 : 1);
        read_copy = backend_copy_expression_node(read_node);
        node = make_assignment(52, read_copy, step_constant);
        if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
        {
          copy_words8(&target_type, node);
          step_back_constant = make_int_constant(pending_increment->step <= 0 ? 1 : -1);
          stepped_back = ccm1q_construct_72(node, step_back_constant);
          node = backend_convert_expression_type(stepped_back, &target_type);
        }
        copy_words48(read_node, (const ccm1q_node_candidate *)node);
        pending_increment->flags |= SDS_INCREMENT_EXPANDED;
      }
    }
    result = opt_5b_function_dump;
    if ( opt_5b_function_dump )
      return lib_printf(str_check_post_pre_done);
  }
  return result;
}
