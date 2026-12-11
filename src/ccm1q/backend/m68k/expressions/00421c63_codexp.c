/* 00421c63 codexp (BINARY_TAG: string "codexp" (error when busy registers remain); generates the code of one expression (crunch)) */
#include "ccm1q_raw.h"
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern int __cdecl crunch(SdsNodeCandidate *node, SdsRuleCandidate *rule, int, int *, int, int *) __asm__("FUN_00421eaf");
extern int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int) __asm__("FUN_0044d0f0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_frame_slot(SdsTypeHeaderCandidate *type_header, char *Source) __asm__("FUN_00434378");
extern ccm1q_node_candidate *__cdecl frame_off(unsigned int, SdsTypeHeaderCandidate *) __asm__("FUN_00455426");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern SdsDerivationEntryCandidate *__cdecl condition_code(SdsTypeHeaderCandidate *, int *) __asm__("FUN_00421dc1");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_codexp[] __asm__("s_codexp_004a48d8");
extern char opt_1c __asm__("DAT_004be65c");
void __cdecl codexp(SdsRuleCandidate *wanted_rule, SdsTypeHeaderCandidate *expression_tree) __asm__("FUN_00421c63");

void __cdecl codexp(SdsRuleCandidate *wanted_rule, SdsTypeHeaderCandidate *expression_tree)
{
  int result_type_class; // eax
  unsigned int temporary_frame_offset; // eax
  SdsNodeCandidate *temporary_object; // eax
  SdsNodeCandidate *temporary_address; // [esp+Ch] [ebp-10h]
  SdsTypeHeaderCandidate temporary_type; // [esp+10h] [ebp-Ch] BYREF
  int requires_nonregister_path; // [esp+18h] [ebp-4h] BYREF
  SdsNodeCandidate *store_node; // [esp+28h] [ebp+Ch]

  if ( opt_1c )
  {
    ccm_busy_register_mask = 0;
  }
  else
  {
    codegen_expression_root = expression_tree;
    if ( wanted_rule )
    {
      crunch(
        (SdsNodeCandidate *)codegen_expression_root,
        wanted_rule,
        0,
        nullptr,
        0,
        nullptr);
      load(wanted_rule, (SdsNodeCandidate *)codegen_expression_root, 0);
    }
    else if ( LOBYTE(codegen_expression_root[1].derivation_index) == 19 )
    {
      result_type_class = backend_type_class(codegen_expression_root);
      backend_select_result_rule(result_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        copy_words8(&temporary_type, expression_tree);
        temporary_frame_offset = allocate_frame_slot(&temporary_type, nullptr);
        temporary_address = (SdsNodeCandidate *)frame_off(temporary_frame_offset, &temporary_type);
        temporary_object = make_indirection(temporary_address);
        store_node = make_node(0x33u, (unsigned int)temporary_object, (unsigned int)expression_tree, &temporary_type);
        codexp(nullptr, &store_node->type_header);
      }
      else
      {
        condition_code(expression_tree, nullptr);
      }
    }
    else
    {
      crunch(
        (SdsNodeCandidate *)codegen_expression_root,
        nullptr,
        0,
        nullptr,
        4,
        nullptr);
    }
    ccm_release_tree_registers((int)codegen_expression_root);
    if ( ccm_busy_register_mask )
      ccm_template_error(str_codexp);
  }
}
