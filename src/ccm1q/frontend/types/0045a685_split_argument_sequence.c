/* 0045a685 split_argument_sequence (READ: the arguments into PUSH statements (add_svstk_push, bb_iexp_an), the sequence into CALL) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *__cdecl add_svstk_push(int, int) __asm__("FUN_00407d51");
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern int __cdecl bbl_split(int, int) __asm__("FUN_0040b2ca");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern int __cdecl bbl_ebcc(int a1, ccm1q_node_candidate *a2, _DWORD *a3) __asm__("FUN_0040b42d");
extern int __cdecl bbl_beg(int) __asm__("FUN_0040b50f");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8, unsigned int, _DWORD *) __asm__("FUN_0040b670");
extern int __cdecl bbl_aexp(int a1, SdsNodeCandidate *a2) __asm__("FUN_0040b58a");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern int __cdecl split_calls_in_tree(int *, int, int) __asm__("FUN_0045a397");
extern SdsCompilerActionCandidate *__cdecl bb_iexp_an(int, int, int) __asm__("FUN_00407b38");
extern SdsCompilerActionCandidate *__cdecl add_svstk_pop(int, int) __asm__("FUN_00407d96");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
int __cdecl split_argument_sequence(int block, int split_item, int argument, int in_sequence) __asm__("FUN_0045a685");

int __cdecl split_argument_sequence(int block, int split_item, int argument, int in_sequence)
{
  SdsNodeCandidate *negated_test; // eax
  _DWORD comma_type[2]; // [esp+Ch] [ebp-44h] BYREF
  _DWORD *comma_tail; // [esp+14h] [ebp-3Ch]
  int pushed_comma; // [esp+18h] [ebp-38h]
  int test_jump; // [esp+1Ch] [ebp-34h]
  int conditional; // [esp+20h] [ebp-30h]
  int then_block; // [esp+24h] [ebp-2Ch]
  int push_type[2]; // [esp+28h] [ebp-28h] BYREF
  int else_block; // [esp+30h] [ebp-20h]
  int false_block; // [esp+34h] [ebp-1Ch] BYREF
  SdsNodeCandidate *pushed_value; // [esp+38h] [ebp-18h]
  int continuation_block; // [esp+3Ch] [ebp-14h]
  int after_block; // [esp+40h] [ebp-10h]
  int then_end_jump; // [esp+44h] [ebp-Ch]
  int pushed_opcode; // [esp+48h] [ebp-8h]
  int argument_opcode; // [esp+4Ch] [ebp-4h]

  argument_opcode = *(char *)(argument + 10);
  switch ( argument_opcode )
  {
    case '2':
      block = split_argument_sequence(block, split_item, *(_DWORD *)(argument + 28), in_sequence);
      return split_argument_sequence(block, split_item, *(_DWORD *)(argument + 32), in_sequence);
    case '!':
      if ( !in_sequence )
        add_svstk_push(block, split_item);
      clear_tree_flag_80(argument);
      pushed_opcode = *(char *)(*(_DWORD *)(argument + 28) + 10);
      if ( pushed_opcode == 96 || pushed_opcode == 97 )
      {
        conditional = *(_DWORD *)(argument + 28);
        continuation_block = bbl_split(block, split_item);
        copy_words8(push_type, (_DWORD *)argument);
        negated_test = make_logical_not(*(SdsNodeCandidate **)(conditional + 28));
        test_jump = bbl_ebcc(block, (ccm1q_node_candidate *)negated_test, &false_block);
        then_block = bbl_beg(false_block);
        pushed_value = make_unary_node(0x21u, *(_DWORD *)(conditional + 32), push_type);
        then_block = bbl_aexp(then_block, pushed_value);
        then_end_jump = ccm1q_record_existing(then_block);
        else_block = bbl_beg(then_end_jump);
        set_jump_target(test_jump, else_block);
        pushed_value = make_unary_node(0x21u, *(_DWORD *)(conditional + 36), push_type);
        else_block = bbl_aexp(else_block, pushed_value);
        after_block = bbl_beg(else_block);
        set_jump_target(then_end_jump, after_block);
        block = continuation_block;
      }
      else if ( pushed_opcode == 49 )
      {
        pushed_comma = *(_DWORD *)(argument + 28);
        block = split_argument_sequence(block, split_item, *(_DWORD *)(pushed_comma + 28), 1);
        *(_DWORD *)(argument + 28) = *(_DWORD *)(pushed_comma + 32);
        block = split_argument_sequence(block, split_item, argument, 1);
      }
      else
      {
        split_calls_in_tree(&block, split_item, *(_DWORD *)(argument + 28));
        bb_iexp_an(block, split_item, argument);
      }
      if ( !in_sequence )
        add_svstk_pop(block, split_item);
      break;
    case '1':
      block = split_argument_sequence(block, split_item, *(_DWORD *)(argument + 28), in_sequence);
      copy_words8(comma_type, (_DWORD *)argument);
      comma_tail = *(_DWORD **)(argument + 32);
      if ( !header_is_void(comma_type) )
        copy_words8(comma_tail, comma_type);
      return split_argument_sequence(block, split_item, (int)comma_tail, in_sequence);
    default:
      if ( has_side_effects(argument) )
      {
        if ( !in_sequence )
          add_svstk_push(block, split_item);
        split_calls_in_tree(&block, split_item, argument);
        clear_tree_flag_80(argument);
        bb_iexp_an(block, split_item, argument);
        if ( !in_sequence )
          add_svstk_pop(block, split_item);
      }
      break;
  }
  return block;
}
