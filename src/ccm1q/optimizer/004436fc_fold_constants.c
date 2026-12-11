/* 004436fc fold_constants (BINARY_TAG: prints "folding constant ... into"; errors "fold_constants - bad aop": x = c; x op= y becomes x = c op y) */
#include "ccm1q_raw.h"
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern int __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fold_constants_bad_aop[] __asm__("s_fold_constants,_bad_AOP_004a69a0");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *a1) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8 a1, unsigned int a2, unsigned int a3, _DWORD *a4) __asm__("FUN_0040b6ba");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_folding_constant_0[] __asm__("s_Folding_constant_(0):_004a69b8");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_into_004a69d0[] __asm__("s_into_004a69d0");
extern char ccm1q_ref_004a69d8[] __asm__("DAT_004a69d8");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl push_diagnostic_position(int a1) __asm__("FUN_0041ba4c");
extern BOOL __cdecl eval_en(int a1) __asm__("FUN_0043dc2b");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern int __cdecl refind_item_objects(void *, SdsNodeCandidate *) __asm__("FUN_00461d9d");
extern void __cdecl lv_repair_action(int) __asm__("FUN_004571e9");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl is_foldable_leaf(int a1) __asm__("FUN_0043db40");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl find_first_same_expression(SdsNodeCandidate *node, int a2) __asm__("FUN_00420c18");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern char str_folding_constant[] __asm__("s_Folding_constant:_004a69dc");
extern char str_into_004a69f0[] __asm__("s_into_004a69f0");
extern char ccm1q_ref_004a69f8[] __asm__("DAT_004a69f8");
int __cdecl fold_constants(int block, int fold_item, int assignment, _DWORD *changed) __asm__("FUN_004436fc");

int __cdecl fold_constants(int block, int fold_item, int assignment, _DWORD *changed)
{
  SdsNodeCandidate *constant_copy; // eax
  SdsNodeCandidate *constant_node_copy; // eax
  SdsNodeCandidate *right_copy; // [esp-8h] [ebp-78h]
  SdsTypeHeaderCandidate target_type; // [esp+10h] [ebp-60h] BYREF
  SdsNodeCandidate *converted_constant; // [esp+18h] [ebp-58h]
  int replaced; // [esp+1Ch] [ebp-54h]
  int occurrence; // [esp+20h] [ebp-50h]
  SdsNodeCandidate *use_tree; // [esp+24h] [ebp-4Ch]
  int normalized_opcode; // [esp+28h] [ebp-48h]
  _DWORD constant_type[2]; // [esp+2Ch] [ebp-44h] BYREF
  _DWORD assignment_type[2]; // [esp+34h] [ebp-3Ch] BYREF
  SdsNodeCandidate *rebuilt_node; // [esp+3Ch] [ebp-34h]
  void *read_identity; // [esp+40h] [ebp-30h]
  unsigned int read_node; // [esp+44h] [ebp-2Ch]
  int tree_node; // [esp+48h] [ebp-28h]
  int tree_opcode; // [esp+4Ch] [ebp-24h]
  SdsSourceRewriteUseCandidate *rewrite_use; // [esp+50h] [ebp-20h]
  SdsSourceRewriteUseCandidate *use_view; // [esp+54h] [ebp-1Ch]
  void *owner_identity; // [esp+58h] [ebp-18h]
  int assigned_variable; // [esp+5Ch] [ebp-14h]
  void *context_handle; // [esp+60h] [ebp-10h]
  int stop; // [esp+64h] [ebp-Ch]
  int folded; // [esp+68h] [ebp-8h]
  int assigned_constant; // [esp+6Ch] [ebp-4h]

  folded = 0;
  stop = 0;
  owner_identity = *(void **)(fold_item + 16);
  assigned_variable = *(_DWORD *)(assignment + 28);
  assigned_constant = *(_DWORD *)(assignment + 32);
  for ( context_handle = *(void **)(block + 4); !stop && context_handle; context_handle = *((void **)context_handle + 1) )
  {
    rewrite_use = find_rewrite_use(context_handle, owner_identity, 0);
    if ( rewrite_use )
    {
      use_view = rewrite_use;
      if ( rewrite_use->routing_flag_21 )
      {
        if ( use_view->routing_flag_20 )
        {
          tree_node = item_tree((int)context_handle);
          tree_opcode = *(char *)(tree_node + 10);
          if ( (backend_opcode_class_flags[tree_opcode] & 4) != 0 && tree_opcode != 51 )
          {
            if ( is_foldable_leaf(*(_DWORD *)(tree_node + 32)) )
            {
              if ( !header_is_pointer(*(SdsTypeHeaderCandidate **)(tree_node + 28)) && *(_BYTE *)(*(_DWORD *)(tree_node + 28) + 10) == 19 )
              {
                read_node = *(_DWORD *)(tree_node + 28);
                read_identity = *(void **)(*(_DWORD *)(read_node + 28) + 12);
                if ( read_identity )
                {
                  if ( owner_identity == read_identity )
                  {
                    copy_words8(assignment_type, (_DWORD *)tree_node);
                    for ( normalized_opcode = 0; normalized_opcode < 98 && (normalized_opcode == 76 || normalized_opcode == 77 || backend_normalized_opcodes[normalized_opcode] != tree_opcode); ++normalized_opcode )
                      ;
                    if ( normalized_opcode >= 98 )
                      ccm_template_error(str_fold_constants_bad_aop);
                    copy_words8(constant_type, (_DWORD *)assigned_constant);
                    right_copy = copy_expression_tree(*(_DWORD **)(tree_node + 32));
                    constant_copy = copy_expression_tree((_DWORD *)assigned_constant);
                    rebuilt_node = make_node(normalized_opcode, (unsigned int)constant_copy, (unsigned int)right_copy, constant_type);
                    rebuilt_node = make_node(0x33u, read_node, (unsigned int)rebuilt_node, assignment_type);
                    qmemcpy((void *)tree_node, rebuilt_node, 0x30u);
                    if ( opt_5b_function_dump )
                    {
                      lib_printf(str_folding_constant_0);
                      print_hex_word(&debug_output_file, assigned_constant);
                      lib_printf(str_into_004a69d0);
                      print_hex_word(&debug_output_file, tree_node);
                      lib_printf(ccm1q_ref_004a69d8);
                    }
                    push_diagnostic_position(*(_DWORD *)context_handle);
                    if ( eval_en(tree_node) )
                    {
                      if ( !*((_DWORD *)context_handle + 1) )
                        *changed = 1;
                    }
                    pop_diagnostic_position();
                    refind_item_objects(context_handle, (SdsNodeCandidate *)tree_node);
                    lv_repair_action((int)context_handle);
                    folded = 1;
                  }
                }
              }
            }
          }
        }
        stop = 1;
      }
      else if ( use_view->routing_flag_20 )
      {
        use_tree = (SdsNodeCandidate *)item_tree((int)context_handle);
        if ( use_tree )
        {
          for ( replaced = 0; ; replaced = 1 )
          {
            occurrence = find_first_same_expression(use_tree, assigned_variable);
            if ( !occurrence )
              break;
            copy_words8(&target_type, (_DWORD *)occurrence);
            constant_node_copy = backend_copy_expression_node((const void *)assigned_constant);
            converted_constant = backend_convert_expression_type(constant_node_copy, &target_type);
            copy_words48((ccm1q_node_candidate *)occurrence, (const ccm1q_node_candidate *)converted_constant);
            if ( opt_5b_function_dump )
            {
              lib_printf(str_folding_constant);
              print_hex_word(&debug_output_file, assigned_constant);
              lib_printf(str_into_004a69f0);
              print_hex_word(&debug_output_file, occurrence);
              lib_printf(ccm1q_ref_004a69f8);
            }
          }
          if ( replaced )
          {
            push_diagnostic_position(*(_DWORD *)context_handle);
            if ( eval_en((int)use_tree) && !*((_DWORD *)context_handle + 1) )
              *changed = 1;
            pop_diagnostic_position();
            refind_item_objects(context_handle, use_tree);
            lv_repair_action((int)context_handle);
            folded = 1;
          }
        }
      }
    }
  }
  return folded;
}
