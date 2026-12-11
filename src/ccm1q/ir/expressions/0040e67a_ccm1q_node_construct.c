/* 0040e67a. Dispatch a binary expression to its comma, arithmetic, shift, bitwise or comparison
 * constructor. */
#include "ccm1q_types.h"
/* Hex-Rays 0040e67a: numeric opcode dispatch to original binary constructors.
 * Header pointers are zero-offset views of the Node. Uninterpreted opcode
 * values and the original diagnostic string are retained without new semantics. */
extern ccm1q_node_candidate *__cdecl ccm1q_construct_49_50(ccm1q_i32, ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040d010");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_83_85(ccm1q_i32, ccm1q_type_header_candidate *, ccm1q_type_header_candidate *) __asm__("FUN_0040d0f4");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_81_82(ccm1q_i32, ccm1q_type_header_candidate *, ccm1q_type_header_candidate *) __asm__("FUN_0040d1b4");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_72(ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040d422");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_74(ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040d7ed");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_86_91(ccm1q_i32, ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040dc5e");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_75(ccm1q_node_candidate *, ccm1q_node_candidate *, ccm1q_i32) __asm__("FUN_0040e7e7");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_80(ccm1q_type_header_candidate *, ccm1q_type_header_candidate *) __asm__("FUN_0040eafb");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_73(ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040ed6a");
extern ccm1q_node_candidate *__cdecl ccm1q_constructor_diagnostic(char *) __asm__("FUN_0048e300");
extern char s_bother_004a1d38[] __asm__("s_bother_004a1d38");
ccm1q_node_candidate *__cdecl ccm1q_node_construct(ccm1q_i32, ccm1q_node_candidate *, ccm1q_node_candidate *) __asm__("FUN_0040e67a");
ccm1q_node_candidate *__cdecl ccm1q_node_construct(ccm1q_i32 opcode, ccm1q_node_candidate *first, ccm1q_node_candidate *second)
{
    switch (opcode) {
    case 49: case 50:
        return ccm1q_construct_49_50(opcode, first, second);
    case 72:
        return ccm1q_construct_72(first, second);
    case 73:
        return ccm1q_construct_73(first, second);
    case 74:
        return ccm1q_construct_74(first, second);
    case 75:
        return ccm1q_construct_75(first, second, 0);
    case 80:
        return ccm1q_construct_80((ccm1q_type_header_candidate *)first, (ccm1q_type_header_candidate *)second);
    case 81: case 82:
        return ccm1q_construct_81_82(opcode, (ccm1q_type_header_candidate *)first, (ccm1q_type_header_candidate *)second);
    case 83: case 84: case 85:
        return ccm1q_construct_83_85(opcode, (ccm1q_type_header_candidate *)first, (ccm1q_type_header_candidate *)second);
    case 86: case 87: case 88: case 89: case 90: case 91:
        return ccm1q_construct_86_91(opcode, first, second);
    default:
        return ccm1q_constructor_diagnostic(s_bother_004a1d38);
    }
}
