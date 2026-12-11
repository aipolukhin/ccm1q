/* 0043e392 make_symbol_reference (READ: a symbol node 12 or 13 (PC-relative by opt_1a/1b/66) or construct_72 of a base register copy and the symbol) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern _DWORD __cdecl make_symbol_node(int, SdsTypeHeaderCandidate *source) __asm__("FUN_004554f0");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern _UNKNOWN second_frame_base_node __asm__("DAT_004bc7e0");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern char opt_1a __asm__("DAT_004be65a");
extern char opt_1b __asm__("DAT_004be65b");
extern char opt_66 __asm__("DAT_004be6a6");
extern char second_frame_used __asm__("DAT_004a2798");
extern _UNKNOWN base_register_node __asm__("DAT_004bc750");
extern char third_frame_used __asm__("DAT_004a2794");
SdsNodeCandidate *__cdecl make_symbol_reference(int symbol, SdsTypeHeaderCandidate *type_header, int clear_const) __asm__("FUN_0043e392");

SdsNodeCandidate *__cdecl make_symbol_reference(int symbol, SdsTypeHeaderCandidate *type_header, int clear_const)
{
  SdsNodeCandidate *base_copy; // eax
  SdsNodeCandidate *frame_copy; // eax
  SdsNodeCandidate *base_symbol; // [esp-4h] [ebp-20h]
  SdsNodeCandidate *frame_symbol; // [esp-4h] [ebp-20h]
  int symbol_node; // [esp+Ch] [ebp-10h]
  int is_const; // [esp+10h] [ebp-Ch]
  int is_function; // [esp+14h] [ebp-8h]
  char symbol_opcode; // [esp+18h] [ebp-4h]

  is_function = header_is_function(type_header);
  is_const = ccm_qualifier_test(type_header, 0x40u, 1u);
  if ( clear_const )
    type_header->kind_qualifiers &= ~0x40u;
  if ( !third_frame_used || is_const || is_function )
  {
    if ( second_frame_used && is_const )
    {
      frame_symbol = (SdsNodeCandidate *)make_symbol_node(symbol, type_header);
      frame_copy = backend_copy_expression_node(&second_frame_base_node);
      return ccm1q_construct_72(frame_copy, frame_symbol);
    }
    else
    {
      if ( opt_1a && is_function || opt_1b && is_const || opt_66 && !is_const && !is_function )
        symbol_opcode = 13;
      else
        symbol_opcode = 12;
      symbol_node = make_symbol_node(symbol, type_header);
      *(_BYTE *)(symbol_node + 10) = symbol_opcode;
    }
  }
  else
  {
    base_symbol = (SdsNodeCandidate *)make_symbol_node(symbol, type_header);
    base_copy = backend_copy_expression_node(&base_register_node);
    return ccm1q_construct_72(base_copy, base_symbol);
  }
  return (SdsNodeCandidate *)symbol_node;
}
