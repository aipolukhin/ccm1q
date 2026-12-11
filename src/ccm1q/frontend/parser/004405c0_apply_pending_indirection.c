/* 004405c0 apply_pending_indirection (READ: make_indirection of a node parse_unary left pending (its flag cleared)) */
#include "ccm1q_raw.h"
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
int __cdecl apply_pending_indirection(_BYTE *node, _BYTE *pending) __asm__("FUN_004405c0");

int __cdecl apply_pending_indirection(_BYTE *node, _BYTE *pending)
{
  if ( !*pending )
    return (int)node;
  *pending = 0;
  return make_indirection(node);
}
