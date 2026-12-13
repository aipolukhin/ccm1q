#ifndef CCM_BACKEND_VIEWS_H
#define CCM_BACKEND_VIEWS_H
#include "compiler_abi.h"
/* All fields are physical Win32/x86 views. A TypeHeader pointer used below
 * can also address the embedded header at the start of a48-byte Node.
 * Pointer-valued carriers intentionally retain the accepted C representation:
 * they may contain a register id, constant bits, or another object address. */
typedef char backend_header8[(sizeof(SdsTypeHeader)==8)?1:-1];
typedef char backend_node48[(sizeof(ccm1q_expression_view)==48)?1:-1];
typedef char backend_opcode10[(__builtin_offsetof(ccm1q_expression_view,opcode)==10)?1:-1];
typedef char backend_flags8[(__builtin_offsetof(ccm1q_expression_view,flags)==8)?1:-1];
/* These expressions preserve the existing pointer/integer aliasing views.
 * Their byte positions are8+2,24+4,32,36: opcode, left/raw, right/raw, third/raw. */
#define BACKEND_NODE_OPCODE(header) CCM1Q_LOW_U8((header)[1].derivation_index)
#define BACKEND_NODE_OPCODE_SIGNED(header) CCM1Q_LOW_CHAR((header)[1].derivation_index)
#define BACKEND_NODE_FLAGS(header) (*(ccm_host_u16 *)&(header)[1].kind_qualifiers)
#define BACKEND_LEFT_CARRIER(header) ((header)[3].derivation_table)
#define BACKEND_LEFT_WORD(header) (*(ccm_host_u32 *)&(header)[3].derivation_table)
#define BACKEND_RIGHT_WORD(header) (*(ccm_host_u32 *)&(header)[4].kind_qualifiers)
#define BACKEND_RIGHT_TYPE_VIEW(header) (*(SdsTypeHeader **)&(header)[4].kind_qualifiers)
#define BACKEND_THIRD_CARRIER(header) ((header)[4].derivation_table)
/* Signed and unsigned8-bit opcode loads are kept distinct. */
#define BACKEND_OPCODE_U(address) (((ccm1q_expression_view *)(address))->opcode)
#define BACKEND_OPCODE_S(address) ((signed char)BACKEND_OPCODE_U(address))
#define BACKEND_FLAGS_AT(address) (((ccm1q_expression_view *)(address))->flags_08)
typedef struct backend_saved_words12 { int word00,word04,word08; } backend_saved_words12;
typedef char backend_saved12[(sizeof(backend_saved_words12)==12)?1:-1];
#endif
