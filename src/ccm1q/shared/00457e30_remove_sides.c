/* 00457e30 remove_sides (BINARY_PREFIX: strings remove_sides - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_remove_sides[] __asm__("s_remove_sides_004a7f50");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5e __asm__("DAT_004be69e");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int a1, _BYTE *a2, _BYTE *a3) __asm__("FUN_0040d010");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern BOOL __cdecl eval_en(int a1) __asm__("FUN_0043dc2b");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *a1) __asm__("FUN_00455323");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl has_side_effects(int a1) __asm__("FUN_0040b7cf");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *a1) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int a1, _BYTE *a2, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485cd7");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_remove_sides_ecalli_agg[] __asm__("s_remove_sides:_ECALLI_agg_004a7f60");
extern char str_remove_sides_ecalli_other[] __asm__("s_remove_sides:_ECALLI_other_004a7f7c");
extern BOOL __cdecl type_base_code_scalar(_BYTE *) __asm__("FUN_00485d71");
extern char str_remove_sides_unknown_op[] __asm__("s_remove_sides_-_unknown_op_004a7fb8");
extern char str_remove_sides_unexpected_side[] __asm__("s_remove_sides_unexpected_side_004a7f98");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern BOOL __cdecl type_fits_register(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00407c27");
extern int __cdecl is_simple_address(int a1) __asm__("FUN_00407c69");
extern int __cdecl same_type_class(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00484806");
extern char opt_62 __asm__("DAT_004be6a2");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int __cdecl is_foldable_leaf(int a1) __asm__("FUN_0043db40");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8 a1, unsigned int a2, unsigned int a3, _DWORD *a4) __asm__("FUN_0040b6ba");
int __cdecl remove_sides(SdsTypeHeaderCandidate *tree_node, SdsNodeCandidate **side_effects, int parent_opcode, int assigned_slot) __asm__("FUN_00457e30");

int __cdecl remove_sides(SdsTypeHeaderCandidate *tree_node, SdsNodeCandidate **side_effects, int parent_opcode, int assigned_slot)
{
  int result_type_class; // eax
  SdsNodeCandidate *memory_temporary_copy; // eax
  SdsNodeCandidate *comma_left_copy; // eax
  SdsNodeCandidate *operand_temporary_copy; // eax
  SdsNodeCandidate *operand_saved; // eax
  SdsNodeCandidate *operand_with_effects; // eax
  SdsNodeCandidate *result_temporary_copy; // eax
  SdsNodeCandidate *result_saved; // eax
  SdsNodeCandidate *void_call_copy; // eax
  SdsNodeCandidate *scalar_temporary_copy; // eax
  SdsNodeCandidate *left_copy; // eax
  SdsNodeCandidate *else_converted; // eax
  SdsNodeCandidate *right_copy; // eax
  SdsNodeCandidate *right_tail_copy; // eax
  SdsNodeCandidate *left_copy_for_address; // eax
  SdsNodeCandidate *left_copy_converted; // eax
  SdsNodeCandidate *address_temporary_copy; // eax
  SdsNodeCandidate *assignment_node_copy; // eax
  SdsNodeCandidate *node_copy_for_effects; // eax
  SdsNodeCandidate *node_copy_for_result; // eax
  SdsNodeCandidate *comma_head_copy; // eax
  SdsNodeCandidate *test_temporary_copy; // eax
  SdsNodeCandidate *test_saved; // eax
  SdsNodeCandidate *not_temporary_copy; // eax
  SdsNodeCandidate *not_saved; // eax
  SdsNodeCandidate *then_temporary_copy; // eax
  SdsNodeCandidate *then_saved; // eax
  SdsNodeCandidate *then_result_copy; // eax
  SdsNodeCandidate *else_temporary_copy; // eax
  SdsNodeCandidate *else_saved; // eax
  SdsNodeCandidate *else_result_copy; // eax
  _DWORD *comma_left_effects; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *result_value_copy; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *test_value; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *not_value; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *then_value; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *else_value; // [esp-8h] [ebp-144h]
  SdsNodeCandidate *memory_call_copy; // [esp-4h] [ebp-140h]
  _BYTE *operand_effects; // [esp-4h] [ebp-140h]
  _BYTE *result_temporary_value; // [esp-4h] [ebp-140h]
  _BYTE *void_call_effects; // [esp-4h] [ebp-140h]
  SdsNodeCandidate *scalar_call_copy; // [esp-4h] [ebp-140h]
  SdsNodeCandidate *then_converted; // [esp-4h] [ebp-140h]
  SdsTypeHeaderCandidate *right_conversion_type; // [esp-4h] [ebp-140h]
  SdsTypeHeaderCandidate *tail_conversion_type; // [esp-4h] [ebp-140h]
  SdsNodeCandidate *address_value; // [esp-4h] [ebp-140h]
  SdsNodeCandidate *pending_effects; // [esp-4h] [ebp-140h]
  SdsTypeHeaderCandidate *result_value_operand; // [esp-4h] [ebp-140h]
  _BYTE *comma_head_effects_value; // [esp-4h] [ebp-140h]
  _BYTE *test_effects; // [esp-4h] [ebp-140h]
  _BYTE *not_effects; // [esp-4h] [ebp-140h]
  _BYTE *then_effects; // [esp-4h] [ebp-140h]
  _BYTE *else_effects; // [esp-4h] [ebp-140h]
  SdsTypeHeaderCandidate else_type; // [esp+14h] [ebp-128h] BYREF
  SdsTypeHeaderCandidate then_type; // [esp+1Ch] [ebp-120h] BYREF
  SdsTypeHeaderCandidate not_test_type; // [esp+24h] [ebp-118h] BYREF
  unsigned int test_sense; // [esp+2Ch] [ebp-110h]
  SdsTypeHeaderCandidate test_type; // [esp+30h] [ebp-10Ch] BYREF
  SdsDerivationEntryCandidate *branch_operand; // [esp+38h] [ebp-104h]
  _BYTE *branch_side_effects; // [esp+3Ch] [ebp-100h] BYREF
  _BYTE *branch_temporary; // [esp+40h] [ebp-FCh]
  int right_changed; // [esp+44h] [ebp-F8h]
  ccm1q_node_candidate *comma_head; // [esp+48h] [ebp-F4h]
  int comma_head_changed; // [esp+4Ch] [ebp-F0h]
  _BYTE *comma_head_effects; // [esp+50h] [ebp-ECh] BYREF
  SdsNodeCandidate *comma_head_rebuilt; // [esp+54h] [ebp-E8h]
  int address_symbol; // [esp+58h] [ebp-E4h]
  SdsTypeHeaderCandidate address_type; // [esp+5Ch] [ebp-E0h] BYREF
  _BYTE *address_operand; // [esp+64h] [ebp-D8h]
  SdsNodeCandidate *temporary_store_copy; // [esp+68h] [ebp-D4h]
  SdsTypeHeaderCandidate temporary_type; // [esp+6Ch] [ebp-D0h] BYREF
  SdsNodeCandidate *temporary_load_copy; // [esp+74h] [ebp-C8h]
  SdsTypeHeaderCandidate assignment_result_type; // [esp+78h] [ebp-C4h] BYREF
  SdsTypeHeaderCandidate *right_comma_tail; // [esp+80h] [ebp-BCh]
  SdsTypeHeaderCandidate target_type; // [esp+84h] [ebp-B8h] BYREF
  SdsTypeHeaderCandidate left_type; // [esp+8Ch] [ebp-B0h] BYREF
  SdsNodeCandidate *rebuilt_assignment; // [esp+94h] [ebp-A8h]
  _DWORD assignment_type[2]; // [esp+98h] [ebp-A4h] BYREF
  SdsTypeHeaderCandidate *comma_tail; // [esp+A0h] [ebp-9Ch]
  SdsNodeCandidate *assignment_copy; // [esp+A4h] [ebp-98h]
  _DWORD right_type[2]; // [esp+A8h] [ebp-94h] BYREF
  int assignment_changed; // [esp+B0h] [ebp-8Ch]
  SdsNodeCandidate *assignment_side_effects; // [esp+B4h] [ebp-88h] BYREF
  SdsTypeHeaderCandidate *first; // [esp+B8h] [ebp-84h] BYREF
  int right_opcode; // [esp+BCh] [ebp-80h]
  SdsTypeHeaderCandidate *result_value; // [esp+C0h] [ebp-7Ch]
  SdsTypeHeaderCandidate assignment_value_type; // [esp+C4h] [ebp-78h] BYREF
  SdsTypeHeaderCandidate *second; // [esp+CCh] [ebp-70h]
  _BYTE *scalar_side_effects; // [esp+D0h] [ebp-6Ch] BYREF
  int scalar_changed; // [esp+D4h] [ebp-68h]
  _BYTE *scalar_temporary; // [esp+D8h] [ebp-64h]
  _BYTE *void_call_side_effects; // [esp+DCh] [ebp-60h] BYREF
  SdsTypeHeaderCandidate type_header; // [esp+E0h] [ebp-5Ch] BYREF
  _BYTE *operand_node; // [esp+E8h] [ebp-54h]
  SdsNodeCandidate *operand_value; // [esp+ECh] [ebp-50h]
  SdsTypeHeaderCandidate operand_type; // [esp+F0h] [ebp-4Ch] BYREF
  _DWORD comma_left_type[2]; // [esp+F8h] [ebp-44h] BYREF
  SdsTypeHeaderCandidate *comma_left; // [esp+100h] [ebp-3Ch]
  _DWORD *memory_temporary; // [esp+104h] [ebp-38h]
  SdsDerivationEntryCandidate *call_target; // [esp+108h] [ebp-34h]
  SdsTypeHeaderCandidate destination; // [esp+10Ch] [ebp-30h] BYREF
  SdsTypeHeaderCandidate source; // [esp+114h] [ebp-28h] BYREF
  int requires_nonregister_path; // [esp+11Ch] [ebp-20h] BYREF
  _DWORD *left_side_effects; // [esp+120h] [ebp-1Ch] BYREF
  _BYTE *operand_side_effects; // [esp+124h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *operand; // [esp+128h] [ebp-14h]
  SdsNodeCandidate *rebuilt_node; // [esp+12Ch] [ebp-10h]
  _BYTE *value_temporary; // [esp+130h] [ebp-Ch]
  SdsTypeHeaderCandidate *node_view; // [esp+134h] [ebp-8h]
  int tree_opcode; // [esp+138h] [ebp-4h]

  if ( opt_5e )
  {
    lib_printf(str_remove_sides);
    dump_expression_node((int)tree_node);
  }
  node_view = tree_node;
  if ( *(_DWORD *)&tree_node[2].kind_qualifiers )
  {
    if ( *side_effects )
      *side_effects = ccm1q_construct_49_50(49, *side_effects, *(_BYTE **)&node_view[2].kind_qualifiers);
    else
      *side_effects = *(SdsNodeCandidate **)&node_view[2].kind_qualifiers;
    node_view = tree_node;
    *(_DWORD *)&tree_node[2].kind_qualifiers = 0;
  }
  tree_opcode = SLOBYTE(node_view[1].derivation_index);
  if ( (backend_opcode_class_flags[tree_opcode] & 0x10) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[tree_opcode] & 2) == 0 )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & 0x20) != 0 )
    {
      if ( tree_opcode != 32 )
        return remove_sides((SdsTypeHeaderCandidate *)tree_node[3].derivation_table, side_effects, 4, 0) && eval_en((int)tree_node);
      operand_node = tree_node[3].derivation_table;
      eval_en((int)operand_node);
      copy_words8(&type_header, tree_node);
      if ( (*(_WORD *)&tree_node[1].kind_qualifiers & 4) != 0 )
      {
        *((_WORD *)operand_node + 4) |= 4u;
        *((_DWORD *)operand_node + 11) = tree_node[5].derivation_table;
      }
      copy_words8(operand_node, &type_header);
      copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)operand_node);
      if ( header_is_void(&type_header) || !has_side_effects((int)tree_node) )
      {
        void_call_side_effects = nullptr;
        remove_sides(tree_node, &void_call_side_effects, 4, 0);
        if ( void_call_side_effects )
        {
          void_call_effects = void_call_side_effects;
          void_call_copy = backend_copy_expression_node(tree_node);
          operand_node = ccm1q_construct_49_50(49, void_call_copy, void_call_effects);
          copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)operand_node);
        }
        return 1;
      }
      if ( header_is_scalar(&type_header) || opt_50_dialect && derivation_has_kind8(&type_header) )
      {
        scalar_side_effects = nullptr;
        scalar_changed = remove_sides(tree_node, &scalar_side_effects, 4, 0);
        scalar_temporary = (_BYTE *)make_temporary(&type_header);
        scalar_call_copy = backend_copy_expression_node(tree_node);
        scalar_temporary_copy = copy_expression_tree(scalar_temporary);
        operand_node = make_assignment(51, scalar_temporary_copy, scalar_call_copy);
        if ( scalar_side_effects )
          operand_node = ccm1q_construct_49_50(49, operand_node, scalar_side_effects);
        operand_node = ccm1q_construct_49_50(49, operand_node, scalar_temporary);
        copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)operand_node);
        return scalar_changed;
      }
      if ( type_base_code_scalar(&type_header) )
        ccm_template_error(str_remove_sides_ecalli_agg);
      else
        ccm_template_error(str_remove_sides_ecalli_other);
    }
    if ( (backend_opcode_class_flags[tree_opcode] & 0x40) == 0 )
    {
      if ( tree_opcode != 96 && tree_opcode != 97 )
        return ccm_template_error(str_remove_sides_unknown_op);
      branch_side_effects = nullptr;
      branch_operand = node_view[3].derivation_table;
      if ( BYTE2(branch_operand[1].kind_or_flags) == 18 )
      {
        test_sense = branch_operand[4].polymorphic_payload;
        if ( branch_operand[2].kind_or_flags )
          ccm_template_error(str_remove_sides_unexpected_side);
        branch_operand = (SdsDerivationEntryCandidate *)branch_operand[3].polymorphic_payload;
        remove_sides((SdsTypeHeaderCandidate *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&not_test_type, branch_operand);
          branch_temporary = (_BYTE *)make_temporary(&not_test_type);
          not_effects = branch_side_effects;
          not_value = (SdsNodeCandidate *)branch_operand;
          not_temporary_copy = copy_expression_tree(branch_temporary);
          not_saved = make_assignment(51, not_temporary_copy, not_value);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, not_saved, not_effects);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, branch_operand, branch_temporary);
        }
        branch_operand = (SdsDerivationEntryCandidate *)make_logical_not(branch_operand);
        if ( !test_sense )
          branch_operand = (SdsDerivationEntryCandidate *)make_logical_not(branch_operand);
      }
      else
      {
        remove_sides((SdsTypeHeaderCandidate *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&test_type, branch_operand);
          branch_temporary = (_BYTE *)make_temporary(&test_type);
          test_effects = branch_side_effects;
          test_value = (SdsNodeCandidate *)branch_operand;
          test_temporary_copy = copy_expression_tree(branch_temporary);
          test_saved = make_assignment(51, test_temporary_copy, test_value);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, test_saved, test_effects);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, branch_operand, branch_temporary);
        }
      }
      tree_node[3].derivation_table = branch_operand;
      branch_temporary = nullptr;
      branch_operand = *(SdsDerivationEntryCandidate **)&tree_node[4].kind_qualifiers;
      if ( branch_operand )
      {
        branch_side_effects = nullptr;
        remove_sides((SdsTypeHeaderCandidate *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&then_type, branch_operand);
          branch_temporary = (_BYTE *)make_temporary(&then_type);
          then_effects = branch_side_effects;
          then_value = (SdsNodeCandidate *)branch_operand;
          then_temporary_copy = copy_expression_tree(branch_temporary);
          then_saved = make_assignment(51, then_temporary_copy, then_value);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, then_saved, then_effects);
          then_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, branch_operand, then_result_copy);
        }
        *(_DWORD *)&tree_node[4].kind_qualifiers = branch_operand;
      }
      branch_operand = tree_node[4].derivation_table;
      if ( branch_operand )
      {
        branch_side_effects = nullptr;
        remove_sides((SdsTypeHeaderCandidate *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&else_type, branch_operand);
          if ( branch_temporary )
            copy_words8(branch_temporary, &else_type);
          else
            branch_temporary = (_BYTE *)make_temporary(&else_type);
          else_effects = branch_side_effects;
          else_value = (SdsNodeCandidate *)branch_operand;
          else_temporary_copy = copy_expression_tree(branch_temporary);
          else_saved = make_assignment(51, else_temporary_copy, else_value);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, else_saved, else_effects);
          else_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = (SdsDerivationEntryCandidate *)ccm1q_construct_49_50(49, branch_operand, else_result_copy);
        }
        tree_node[4].derivation_table = branch_operand;
      }
      return 0;
    }
    if ( (backend_opcode_class_flags[tree_opcode] & 4) == 0 )
    {
      if ( tree_opcode == 49 )
      {
        comma_head_effects = nullptr;
        comma_head_changed = remove_sides((SdsTypeHeaderCandidate *)tree_node[3].derivation_table, &comma_head_effects, 4, 0);
        if ( comma_head_effects )
        {
          comma_head = (ccm1q_node_candidate *)tree_node[3].derivation_table;
          comma_head_effects_value = comma_head_effects;
          comma_head_copy = backend_copy_expression_node(comma_head);
          comma_head_rebuilt = ccm1q_construct_49_50(49, comma_head_copy, comma_head_effects_value);
          copy_words48(comma_head, (const ccm1q_node_candidate *)comma_head_rebuilt);
          comma_head_changed = 1;
        }
        return remove_sides(*(SdsTypeHeaderCandidate **)&tree_node[4].kind_qualifiers, side_effects, 4, 0) | comma_head_changed && eval_en((int)tree_node);
      }
      else
      {
        right_changed = remove_sides(*(SdsTypeHeaderCandidate **)&tree_node[4].kind_qualifiers, side_effects, 4, 0);
        return remove_sides((SdsTypeHeaderCandidate *)tree_node[3].derivation_table, side_effects, 4, 0) | right_changed && eval_en((int)tree_node);
      }
    }
    assignment_side_effects = nullptr;
    second = *(SdsTypeHeaderCandidate **)&tree_node[4].kind_qualifiers;
    first = (SdsTypeHeaderCandidate *)tree_node[3].derivation_table;
    assignment_changed = remove_sides(second, &assignment_side_effects, tree_opcode, (int)&first);
    assignment_changed |= remove_sides(first, &assignment_side_effects, 4, 0);
    if ( assignment_changed )
    {
      assignment_changed = eval_en((int)tree_node);
      *(_DWORD *)&tree_node[2].kind_qualifiers = assignment_side_effects;
      return assignment_changed | remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
    }
    second = *(SdsTypeHeaderCandidate **)&tree_node[4].kind_qualifiers;
    right_opcode = SLOBYTE(second[1].derivation_index);
    first = (SdsTypeHeaderCandidate *)tree_node[3].derivation_table;
    if ( right_opcode == 49 )
    {
      copy_words8(assignment_type, tree_node);
      copy_words8(right_type, second);
      comma_tail = *(SdsTypeHeaderCandidate **)&second[4].kind_qualifiers;
      copy_words8(comma_tail, right_type);
      assignment_copy = backend_copy_expression_node(tree_node);
      assignment_copy->value_hi_or_right_20 = (unsigned int)comma_tail;
      if ( assignment_side_effects )
      {
        if ( *side_effects )
          *side_effects = ccm1q_construct_49_50(49, *side_effects, assignment_side_effects);
        else
          *side_effects = assignment_side_effects;
      }
      *(_DWORD *)&second[4].kind_qualifiers = assignment_copy;
      copy_words8(second, assignment_type);
      copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)second);
      return remove_sides(comma_tail, side_effects, parent_opcode, assigned_slot);
    }
    if ( (right_opcode == 96 || right_opcode == 97) && tree_opcode != 55 && tree_opcode != 56 )
    {
      if ( is_simple_address((int)first) )
      {
        copy_words8(&assignment_value_type, tree_node);
        if ( type_fits_register(&assignment_value_type) )
        {
          copy_words8(&left_type, first);
          copy_words8(&target_type, second);
          then_converted = backend_convert_expression_type(*(SdsNodeCandidate **)&second[4].kind_qualifiers, &target_type);
          left_copy = copy_expression_tree(first);
          rebuilt_assignment = make_assignment(tree_opcode, left_copy, then_converted);
          *(_DWORD *)&second[4].kind_qualifiers = rebuilt_assignment;
          else_converted = backend_convert_expression_type((SdsNodeCandidate *)second[4].derivation_table, &target_type);
          rebuilt_assignment = make_assignment(tree_opcode, first, else_converted);
          second[4].derivation_table = (SdsDerivationEntryCandidate *)rebuilt_assignment;
          rebuilt_assignment = backend_convert_expression_type((SdsNodeCandidate *)second, &left_type);
          if ( assignment_side_effects )
          {
            if ( *side_effects )
              *side_effects = ccm1q_construct_49_50(49, *side_effects, assignment_side_effects);
            else
              *side_effects = assignment_side_effects;
          }
          copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)rebuilt_assignment);
          return 0;
        }
      }
    }
    if ( tree_opcode == 51 && is_foldable_leaf((int)second) && !header_is_bit_field(tree_node) )
    {
      if ( same_type_class(first, second) )
      {
        result_value = (SdsTypeHeaderCandidate *)copy_expression_tree(second);
      }
      else
      {
        right_conversion_type = first;
        right_copy = copy_expression_tree(second);
        result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type(right_copy, right_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(result_value, tree_node) )
        goto LABEL_128;
      if ( (*(_WORD *)&tree_node[1].kind_qualifiers & 4) == 0 )
      {
        result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)result_value, tree_node);
        goto LABEL_128;
      }
    }
    else
    {
      if ( tree_opcode != 51
        || header_is_bit_field(tree_node)
        || LOBYTE(second[1].derivation_index) != 49
        || !is_foldable_leaf(*(_DWORD *)&second[4].kind_qualifiers) )
      {
        copy_words8(&assignment_result_type, tree_node);
        if ( is_simple_address((int)first) )
        {
          if ( same_type_class(first, &assignment_result_type) )
          {
            if ( assignment_side_effects || !opt_62 )
              result_value = (SdsTypeHeaderCandidate *)copy_expression_tree(first);
            else
              result_value = nullptr;
          }
          else if ( (*(_WORD *)&tree_node[1].kind_qualifiers & 4) != 0 )
          {
            left_copy_for_address = copy_expression_tree(first);
            result_value = (SdsTypeHeaderCandidate *)convert_for_address(left_copy_for_address, &assignment_result_type);
          }
          else
          {
            left_copy_converted = copy_expression_tree(first);
            result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type(left_copy_converted, &assignment_result_type);
          }
        }
        else if ( tree_opcode == 51 )
        {
          if ( parent_opcode == 4 )
          {
            if ( assignment_side_effects )
            {
              if ( *side_effects )
                *side_effects = ccm1q_construct_49_50(49, *side_effects, assignment_side_effects);
              else
                *side_effects = assignment_side_effects;
            }
            return 0;
          }
          copy_words8(&temporary_type, tree_node);
          result_value = (SdsTypeHeaderCandidate *)make_temporary(&temporary_type);
          temporary_store_copy = copy_expression_tree(result_value);
          copy_words8(temporary_store_copy, second);
          second = (SdsTypeHeaderCandidate *)make_assignment(51, temporary_store_copy, (SdsNodeCandidate *)second);
          copy_words8(&temporary_type, first);
          temporary_load_copy = copy_expression_tree(result_value);
          copy_words8(temporary_load_copy, first);
          first = (SdsTypeHeaderCandidate *)make_assignment(51, first, temporary_load_copy);
          first = (SdsTypeHeaderCandidate *)ccm1q_construct_49_50(49, second, first);
          copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)first);
        }
        else
        {
          if ( !assignment_side_effects )
            return assignment_changed;
          address_operand = first[3].derivation_table;
          if ( address_operand[10] == 9 )
          {
            address_symbol = *((_DWORD *)address_operand + 7);
            *(_DWORD *)(address_symbol + 8) &= ~0x800u;
            *(_DWORD *)(address_symbol + 8) |= 0x400u;
          }
          copy_words8(&address_type, address_operand);
          result_value = (SdsTypeHeaderCandidate *)make_temporary(&address_type);
          address_value = (SdsNodeCandidate *)address_operand;
          address_temporary_copy = copy_expression_tree(result_value);
          address_operand = make_assignment(51, address_temporary_copy, address_value);
          assignment_node_copy = backend_copy_expression_node(tree_node);
          address_operand = ccm1q_construct_49_50(49, address_operand, assignment_node_copy);
          copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)address_operand);
          first[3].derivation_table = (SdsDerivationEntryCandidate *)result_value;
          copy_words8(&address_type, tree_node);
          result_value = (SdsTypeHeaderCandidate *)copy_expression_tree(first);
          if ( !same_type_class(&address_type, result_value) )
          {
            if ( (*(_WORD *)&tree_node[1].kind_qualifiers & 4) != 0 )
              result_value = (SdsTypeHeaderCandidate *)convert_for_address((SdsNodeCandidate *)result_value, &address_type);
            else
              result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)result_value, &address_type);
          }
        }
LABEL_128:
        if ( tree_node )
        {
          if ( assignment_side_effects )
          {
            pending_effects = assignment_side_effects;
            node_copy_for_effects = backend_copy_expression_node(tree_node);
            assignment_side_effects = ccm1q_construct_49_50(49, node_copy_for_effects, pending_effects);
            copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)assignment_side_effects);
          }
        }
        else
        {
          copy_words48(nullptr, (const ccm1q_node_candidate *)assignment_side_effects);
        }
        if ( tree_node )
        {
          if ( result_value )
          {
            result_value_operand = result_value;
            node_copy_for_result = backend_copy_expression_node(tree_node);
            result_value = (SdsTypeHeaderCandidate *)ccm1q_construct_49_50(49, node_copy_for_result, result_value_operand);
            copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)result_value);
          }
        }
        else
        {
          copy_words48(nullptr, (const ccm1q_node_candidate *)result_value);
        }
        return assignment_changed;
      }
      right_comma_tail = *(SdsTypeHeaderCandidate **)&second[4].kind_qualifiers;
      if ( same_type_class(first, right_comma_tail) )
      {
        result_value = (SdsTypeHeaderCandidate *)copy_expression_tree(right_comma_tail);
      }
      else
      {
        tail_conversion_type = first;
        right_tail_copy = copy_expression_tree(right_comma_tail);
        result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type(right_tail_copy, tail_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(result_value, tree_node) )
        goto LABEL_128;
      if ( (*(_WORD *)&tree_node[1].kind_qualifiers & 4) == 0 )
      {
        result_value = (SdsTypeHeaderCandidate *)backend_convert_expression_type((SdsNodeCandidate *)result_value, tree_node);
        goto LABEL_128;
      }
    }
    result_value = (SdsTypeHeaderCandidate *)convert_for_address((SdsNodeCandidate *)result_value, tree_node);
    goto LABEL_128;
  }
  if ( parent_opcode != 51 || !assigned_slot || *(_BYTE *)(*(_DWORD *)assigned_slot + 10) != 19 )
  {
    call_target = tree_opcode == 31 ? tree_node[3].derivation_table : *(SdsDerivationEntryCandidate **)&tree_node[4].kind_qualifiers;
    copy_words8(&source, call_target);
    ccm_header_base_step(&source, &destination);
    if ( !header_is_void(&destination) )
    {
      result_type_class = backend_type_class(&destination);
      backend_select_result_rule(result_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        if ( tree_opcode != 59 )
        {
          memory_temporary = (_DWORD *)make_temporary(&destination);
          memory_call_copy = backend_copy_expression_node(tree_node);
          memory_temporary_copy = copy_expression_tree(memory_temporary);
          rebuilt_node = make_assignment(51, memory_temporary_copy, memory_call_copy);
          copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)rebuilt_node);
          return remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
        }
      }
    }
  }
  operand_side_effects = nullptr;
  left_side_effects = nullptr;
  if ( tree_opcode == 48 )
  {
    comma_left = (SdsTypeHeaderCandidate *)tree_node[3].derivation_table;
    remove_sides(comma_left, &left_side_effects, 4, 0);
    if ( left_side_effects )
    {
      copy_words8(comma_left_type, left_side_effects);
      comma_left_effects = left_side_effects;
      comma_left_copy = backend_copy_expression_node(comma_left);
      rebuilt_node = make_node(0x31u, (unsigned int)comma_left_copy, (unsigned int)comma_left_effects, comma_left_type);
      copy_words48((ccm1q_node_candidate *)comma_left, (const ccm1q_node_candidate *)rebuilt_node);
    }
    operand = *(SdsTypeHeaderCandidate **)&tree_node[4].kind_qualifiers;
    remove_sides(operand, &operand_side_effects, 4, 0);
    if ( !operand_side_effects && !left_side_effects )
      return 0;
  }
  else
  {
    operand = (SdsTypeHeaderCandidate *)tree_node[3].derivation_table;
    remove_sides(operand, &operand_side_effects, 4, 0);
    if ( !operand_side_effects )
      return 0;
  }
  if ( operand_side_effects )
  {
    operand_value = (SdsNodeCandidate *)operand[3].derivation_table;
    copy_words8(&operand_type, operand_value);
    value_temporary = (_BYTE *)make_temporary(&operand_type);
    operand_effects = operand_side_effects;
    operand_temporary_copy = copy_expression_tree(value_temporary);
    operand_saved = make_assignment(51, operand_temporary_copy, operand_value);
    operand_with_effects = ccm1q_construct_49_50(49, operand_saved, operand_effects);
    operand_value = ccm1q_construct_49_50(49, operand_with_effects, value_temporary);
    operand[3].derivation_table = (SdsDerivationEntryCandidate *)operand_value;
  }
  if ( tree_opcode == 48 )
    *(_DWORD *)&tree_node[4].kind_qualifiers = operand;
  else
    tree_node[3].derivation_table = (SdsDerivationEntryCandidate *)operand;
  if ( (backend_opcode_class_flags[parent_opcode] & 4) == 0 && !header_is_void(tree_node) )
  {
    value_temporary = (_BYTE *)make_temporary(tree_node);
    result_temporary_value = value_temporary;
    result_value_copy = backend_copy_expression_node(tree_node);
    result_temporary_copy = copy_expression_tree(value_temporary);
    result_saved = make_assignment(51, result_temporary_copy, result_value_copy);
    rebuilt_node = ccm1q_construct_49_50(49, result_saved, result_temporary_value);
    copy_words48((ccm1q_node_candidate *)tree_node, (const ccm1q_node_candidate *)rebuilt_node);
  }
  return 0;
}
