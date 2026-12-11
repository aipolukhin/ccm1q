/* 00407e21 bb_aen_blk (BINARY_PREFIX: strings bb_aen_blk - ...) */
#include "ccm1q_raw.h"
extern int current_block __asm__("DAT_004bd66c");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_presented_to_bb_aen_blk[] __asm__("s_Presented_to_bb_aen_blk_004a17d0");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5e __asm__("DAT_004be69e");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_aen_blk[] __asm__("s_bb_aen_blk_004a17ec");
extern void __cdecl conditional_statement_value(int) __asm__("FUN_00408237");
extern BOOL __cdecl eval_en(ccm1q_node_candidate *destination) __asm__("FUN_0043dc2b");
extern int __cdecl remove_sides(SdsTypeHeaderCandidate *, SdsNodeCandidate **, int, int) __asm__("FUN_00457e30");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern int __cdecl hoist_comma_effects(int *, int, int) __asm__("FUN_004593cb");
extern int __cdecl ispvol(SdsTypeHeaderCandidate *source) __asm__("FUN_00485f64");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern int __cdecl count_expression_occurrences(SdsNodeCandidate *node, int) __asm__("FUN_00420b3b");
extern char str_bb_aen_blk2[] __asm__("s_bb_aen_blk2_004a17f8");
extern char str_bb_aen_blk_bad_side[] __asm__("s_bb_aen_blk_-_bad_side_004a1804");
extern char str_bb_aen_blk_2[] __asm__("s_bb_aen_blk-2_004a181c");
extern char str_bb_aen_blk_2_bad_side[] __asm__("s_bb_aen_blk-2_-_bad_side_004a182c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern int __cdecl bb_ebcc(int) __asm__("FUN_00408da0");
extern int bb_beg() __asm__("FUN_00407a5a");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8, unsigned int, _DWORD *) __asm__("FUN_0040b670");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern SdsCompilerActionCandidate *__cdecl bb_iexp(_DWORD *, int) __asm__("FUN_0040817c");
SdsCompilerActionCandidate *__cdecl bb_aen_blk(int target_block, SdsNodeCandidate *statement_tree, int split_effects) __asm__("FUN_00407e21");

SdsCompilerActionCandidate *__cdecl bb_aen_blk(int target_block, SdsNodeCandidate *statement_tree, int split_effects)
{
  SdsNodeCandidate *negated_test; // eax
  SdsNodeCandidate *then_statement; // eax
  SdsNodeCandidate *else_statement; // eax
  int false_jump; // [esp+Ch] [ebp-24h]
  _DWORD value_type[2]; // [esp+10h] [ebp-20h] BYREF
  int end_jump; // [esp+18h] [ebp-18h]
  unsigned int conditional_value; // [esp+1Ch] [ebp-14h]
  SdsNodeCandidate *split_off_effects; // [esp+20h] [ebp-10h] BYREF
  int opcode; // [esp+24h] [ebp-Ch]
  SdsCompilerActionCandidate *appended_action; // [esp+28h] [ebp-8h]
  int *block_slot; // [esp+2Ch] [ebp-4h]

  if ( target_block == current_block )
    block_slot = &current_block;
  else
    block_slot = &target_block;
  appended_action = nullptr;
  if ( !statement_tree )
    return appended_action;
  if ( opt_5e )
  {
    lib_printf(str_presented_to_bb_aen_blk);
    dump_expression_node((int)statement_tree);
  }
  opcode = (char)statement_tree->opcode;
  if ( opcode == 96 || opcode == 97 )
  {
    if ( target_block != current_block )
      ccm_template_error(str_bb_aen_blk);
    conditional_statement_value((int)statement_tree);
    return nullptr;
  }
  split_off_effects = nullptr;
  if ( split_effects && remove_sides(&statement_tree->type_header, &split_off_effects, 4, 0) )
    eval_en((ccm1q_node_candidate *)statement_tree);
  statement_tree = effects_of((int)statement_tree);
  if ( statement_tree )
    statement_tree = (SdsNodeCandidate *)hoist_comma_effects(block_slot, (int)statement_tree, 4);
  if ( statement_tree
    && split_off_effects
    && statement_tree->opcode == 19
    && ispvol((SdsTypeHeaderCandidate *)statement_tree->value_or_left_1c)
    && !has_side_effects(statement_tree->value_or_left_1c)
    && count_expression_occurrences(split_off_effects, (int)statement_tree) )
  {
    statement_tree = nullptr;
  }
  if ( statement_tree )
  {
    opcode = (char)statement_tree->opcode;
    if ( opcode == 96 || opcode == 97 )
    {
      if ( *block_slot != current_block )
        ccm_template_error(str_bb_aen_blk2);
      if ( split_off_effects )
        ccm_template_error(str_bb_aen_blk_bad_side);
      conditional_statement_value((int)statement_tree);
      return nullptr;
    }
    if ( opcode == 33 )
    {
      conditional_value = statement_tree->value_or_left_1c;
      opcode = *(char *)(conditional_value + 10);
      if ( opcode == 96 || opcode == 97 )
      {
        if ( target_block != current_block )
          ccm_template_error(str_bb_aen_blk_2);
        if ( split_off_effects )
          ccm_template_error(str_bb_aen_blk_2_bad_side);
        copy_words8(value_type, statement_tree);
        negated_test = make_logical_not(*(SdsNodeCandidate **)(conditional_value + 28));
        false_jump = bb_ebcc((int)negated_test);
        bb_beg();
        then_statement = make_unary_node(0x21u, *(_DWORD *)(conditional_value + 32), value_type);
        add_statement_expression((int)then_statement);
        end_jump = ccm1q_record_existing(current_block);
        bb_beg();
        set_jump_target(false_jump, current_block);
        else_statement = make_unary_node(0x21u, *(_DWORD *)(conditional_value + 36), value_type);
        add_statement_expression((int)else_statement);
        bb_beg();
        set_jump_target(end_jump, current_block);
        return nullptr;
      }
    }
    appended_action = bb_iexp((_DWORD *)*block_slot, (int)statement_tree);
  }
  if ( split_off_effects )
    return bb_aen_blk(*block_slot, (int)split_off_effects, 1);
  return appended_action;
}
