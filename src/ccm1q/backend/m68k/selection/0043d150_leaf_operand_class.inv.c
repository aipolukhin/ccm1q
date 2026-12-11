/* Inverse of leaf_operand_class (0043d150), from its code: the payload output 0 first;
   without opt_2b or for a node that is no leaf -2; a CONST: -2 with flag 8, -1 under
   opt_61, -1 for an integer whose value fits 16 bits (signed or unsigned by its type), -1
   for a null pointer, else 16; a VARIABLE (9): -2 when ccm_source_lookup(symbol, 1, 0)
   holds, else the symbol as payload, marked 0x800000 (+8), 19; a REG (10): -1 for the frame
   register (or DAT_004bc7fc under DAT_004a2798, DAT_004bc76c under DAT_004a2794), else -2;
   12/13: when the entry has no +0x0c word or is named (+8 flag 0x40 and a name byte at
   +0x30) the entry as payload and 17 for type classes 20..21 else 16, else -2; another
   opcode -2.  The node is not changed but the symbol's mark.  So the node, the payload and
   the value are read by those rules (inv_leaf_operand_class_holds: 1 when they are the
   call's; *mark_any: the symbol's 0x800000 before any, set after). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_2b_leaf __asm__("DAT_004be66b");
extern char opt_61_leaf __asm__("DAT_004be6a1");
extern char backend_opcode_class_flags_leaf[98] __asm__("DAT_004bd5a0");
extern int __cdecl header_is_pointer_leaf(const void *header) __asm__("FUN_00485bb3");
extern int __cdecl header_is_integer_leaf(const void *header) __asm__("FUN_00485a6d");
extern int __cdecl fits_unsigned_leaf(int number, int width) __asm__("FUN_0048f5b0");
extern int __cdecl fits_signed_leaf(int number, int width) __asm__("FUN_0048f5e1");
extern unsigned int frame_register_leaf __asm__("DAT_004bc7bc");
extern char second_frame_used_leaf __asm__("DAT_004a2798");
extern unsigned int second_frame_register_leaf __asm__("DAT_004bc7fc");
extern char third_frame_used_leaf __asm__("DAT_004a2794");
extern unsigned int third_frame_register_leaf __asm__("DAT_004bc76c");
extern int __cdecl backend_type_class_leaf(const void *header) __asm__("FUN_00486135");

static int leaf_class(const InvNode *node, unsigned int *payload_out, int *mark_any);

int inv_leaf_operand_class_holds(const InvNode *node, int has_payload, unsigned int payload, int value, int *mark_any)
{
  unsigned int expected_payload;
  int expected = leaf_class(node, &expected_payload, mark_any);
  if ( *mark_any && !(*(const unsigned int *)(node->left_1c + 8) & 0x800000) )
    return 0;
  return value == expected && (!has_payload || payload == expected_payload);
}

int inv_leaf_operand_class_value(const InvNode *node, int *mark_any)   /* the class the call gives the node */
{
  unsigned int payload;
  return leaf_class(node, &payload, mark_any);
}

static int leaf_class(const InvNode *node, unsigned int *payload_out, int *mark_any)
{
  int op = (signed char)node->opcode_0a, expected = -2;
  unsigned int expected_payload = 0, v = node->left_1c;
  *mark_any = 0;
  if ( opt_2b_leaf && (backend_opcode_class_flags_leaf[op] & 0x10) )
    switch ( op )
    {
      case 8:
        if ( node->flags_08 & 8 )
          expected = -2;
        else if ( opt_61_leaf )
          expected = -1;
        else if ( header_is_integer_leaf(node) && (node->type.kind_qualifiers & 0x20 ? fits_unsigned_leaf((int)v, 16) : fits_signed_leaf((int)v, 16)) )
          expected = -1;
        else
          expected = !header_is_pointer_leaf(node) || v ? 16 : -1;
        break;
      case 9:
        /* (the lookup reads flags 0x400, 0x1000, 0x400800 of the symbol, not the mark) */
        if ( inv_ccm_source_lookup_holds((unsigned char *)v, 1, 0, 1) )
          expected = -2;
        else
          expected = 19, expected_payload = v, *mark_any = 1;
        break;
      case 10:
        expected = frame_register_leaf == v || (second_frame_used_leaf && second_frame_register_leaf == v) || (third_frame_used_leaf && third_frame_register_leaf == v) ? -1 : -2;
        break;
      case 12:
      case 13:
        if ( !*(const unsigned int *)(v + 12) || ((*(const unsigned char *)(v + 8) & 0x40) && *(const unsigned char *)(v + 48)) )
        {
          int c = backend_type_class_leaf(node);
          expected = c >= 20 && c <= 21 ? 17 : 16, expected_payload = v;
        }
        break;
    }
  *payload_out = expected_payload;
  return expected;
}
