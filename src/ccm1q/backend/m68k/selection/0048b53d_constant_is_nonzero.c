/* 0048b53d constant_is_nonzero (READ: a non-frame scalar constant whose value is nonzero (integers, floats by nonzero, pointers by their class)) */
#include "ccm1q_raw.h"
extern BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485cd7");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern BOOL __cdecl nonzero(_DWORD *) __asm__("FUN_0048f850");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern __int16 long_type_width __asm__("DAT_004bdb8a");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size) __asm__("FUN_0041fe83");
BOOL __cdecl constant_is_nonzero(int node_address) __asm__("FUN_0048b53d");

BOOL __cdecl constant_is_nonzero(int node_address)
{
  int pointer_class; // eax
  int long_bytes; // [esp-4h] [ebp-18h]
  unsigned int constant_word; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *node = (SdsNodeCandidate *)node_address;
  SdsTypeHeaderCandidate *type_header = &node->type_header;

  if ( node->opcode != 8 || (node->flags_candidate & 8) != 0 || !header_is_scalar(type_header) )
    return 0;
  if ( ccm_header_is_integer(type_header) )
    return node->value_or_left_1c != 0;
  if ( !header_is_pointer(type_header) )
  {
    unsigned int words[] = {node->value_or_left_1c, node->value_hi_or_right_20};
    return nonzero(words);
  }
  constant_word = node->value_or_left_1c;
  long_bytes = long_type_width;
  pointer_class = backend_type_class(type_header);
  fold_pointer_constant(&constant_word, pointer_class, long_bytes);
  return constant_word != 0;
}
